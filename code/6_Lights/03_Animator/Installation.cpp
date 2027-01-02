#include "_AnimatorLight.h"

#if defined(USE_MODULE_LIGHTS_ANIMATOR) && defined(ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION)
#include "InstallationTests.h"

namespace {
using namespace LightingInstallation;

struct Output {
  uint16_t length = 0;
  uint8_t pin = 255;
  bool supported = false;
};

struct Status {
  Output outputs[MAX_OUTPUTS];
  Config config;
  uint8_t count = 0;
  bool active = false;
  bool pending = false;
  uint8_t test = TEST_COUNT;
  uint8_t effectiveBrightness = 0;
  uint32_t elapsed = 0;
  uint32_t duration = 0;
  const char* message = "Ready";
};

enum Command : uint8_t { INSTALL_COMMAND_NONE, INSTALL_COMMAND_START, INSTALL_COMMAND_STOP, INSTALL_COMMAND_OUTPUTS };
portMUX_TYPE installationMux = portMUX_INITIALIZER_UNLOCKED;
Status shared;
Config queued;
Command command = INSTALL_COMMAND_NONE;

// Only the animator loop accesses the running state or physical buses.
Config running;
bool active = false;
uint8_t currentTest = TEST_COUNT;
uint32_t started = 0, stepStarted = 0, lastFrame = 0, lastInventory = 0;
uint8_t originalBrightness[MAX_OUTPUTS] = {};
uint8_t effectiveBrightness = 0;
const char* runningMessage = "Running";

bool supported(const Bus* bus) {
  return bus && bus->isOk() && !bus->isPlaceholder() &&
    !bus->isVirtual() && (bus->isDigital() || Bus::isHub75(bus->getType()));
}

void inventory() {
  Status snapshot;
  snapshot.count = uint8_t(std::min<size_t>(BusManager::getNumBusses(), MAX_OUTPUTS));
  for (uint8_t i = 0; i < snapshot.count; ++i) {
    Bus* bus = BusManager::getBus(i);
    snapshot.outputs[i].supported = supported(bus);
    if (bus) {
      snapshot.outputs[i].length = bus->getLength();
      uint8_t pins[BUSCONFIG_MAX_PINS] = {};
      if (supported(bus) && bus->getPins(pins)) snapshot.outputs[i].pin = pins[0];
    }
  }
  portENTER_CRITICAL(&installationMux);
  shared.count = snapshot.count;
  for (uint8_t i = 0; i < MAX_OUTPUTS; ++i) shared.outputs[i] = snapshot.outputs[i];
  portEXIT_CRITICAL(&installationMux);
}

void publish(bool runningNow, const char* message, uint32_t now) {
  portENTER_CRITICAL(&installationMux);
  shared.active = runningNow;
  if (runningNow) shared.config = running;
  shared.pending = command != INSTALL_COMMAND_NONE;
  shared.test = runningNow ? currentTest : TEST_COUNT;
  shared.elapsed = runningNow ? now - stepStarted : 0;
  shared.duration = runningNow ? uint32_t(running.seconds) * 1000UL : 0;
  shared.effectiveBrightness = runningNow ? effectiveBrightness : 0;
  shared.message = message;
  portEXIT_CRITICAL(&installationMux);
}

bool readNumber(AsyncWebServerRequest* request, const char* name, uint32_t maximum, uint32_t& value) {
  if (!request->hasParam(name, true)) return false;
  const String& str = request->getParam(name, true)->value();
  if (!str.length() || str.length() > 10) return false;
  uint32_t n = 0;
  for (size_t i = 0; i < str.length(); ++i) {
    if (str[i] < '0' || str[i] > '9') return false;
    const uint8_t digit = str[i] - '0';
    if (n > maximum / 10 || (n == maximum / 10 && digit > maximum % 10)) return false;
    n = n * 10 + digit;
  }
  value = n;
  return true;
}
} // namespace

bool mAnimatorLight::Installation_IsActive() {
  portENTER_CRITICAL(&installationMux);
  bool busy = shared.active || shared.pending;
  portEXIT_CRITICAL(&installationMux);
  return busy;
}

void mAnimatorLight::Installation_AddHandlers() {
  SPGM_CTR(PM_URL_INSTALLATION_CONTROL) "/lights/installation/control";
  SPGM_CTR(PM_URL_INSTALLATION_STATUS) "/lights/installation/status";
  SPGM_CTR(PM_URL_INSTALLATION) "/lights/installation";

  tkr_web->server->on(PM_URL_INSTALLATION_CONTROL, HTTP_POST, [this](AsyncWebServerRequest* request) {
    if (!request->hasParam("action", true)) { request->send(400, "text/plain", "Missing action"); return; }
    const String action = request->getParam("action", true)->value();
    if (action == "stop") {
      portENTER_CRITICAL(&installationMux);
      command = INSTALL_COMMAND_STOP;
      shared.pending = true;
      portEXIT_CRITICAL(&installationMux);
      request->send(202, "text/plain", "Stopping");
      return;
    }
    if (action != "start" && action != "outputs") { request->send(400, "text/plain", "Unknown action"); return; }
    #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
    if (!correctPIN) { request->send(403, "text/plain", "Unlock lighting settings first"); return; }
    #endif
    Config config;
    uint32_t n;
    if (action == "outputs") {
      if (!readNumber(request, "outputs", 65535, n)) { request->send(400, "text/plain", "Invalid outputs"); return; }
      config.outputs = n;
      for (uint8_t i = 0; i < MAX_OUTPUTS; ++i) {
        if (!(config.outputs & (1U << i))) continue;
        char key[12]; snprintf(key, sizeof(key), "opacity%u", i);
        if (!readNumber(request, key, 100, n)) { request->send(400, "text/plain", "Invalid opacity"); return; }
        config.opacity[i] = n;
      }
      portENTER_CRITICAL(&installationMux);
      const bool allowed = shared.active && !shared.pending;
      if (allowed) {
        queued = config;
        command = INSTALL_COMMAND_OUTPUTS;
        shared.pending = true;
      }
      portEXIT_CRITICAL(&installationMux);
      if (!allowed) request->send(409, "text/plain", "No active sequence or command pending");
      else request->send(202, "text/plain", "Updating outputs");
      return;
    }
    if (!readNumber(request, "tests", ALL_TESTS, n)) { request->send(400, "text/plain", "Invalid tests"); return; }
    config.tests = n;
    if (!readNumber(request, "outputs", 65535, n)) { request->send(400, "text/plain", "Invalid outputs"); return; }
    config.outputs = n;
    if (!readNumber(request, "length", 1000, n)) { request->send(400, "text/plain", "Invalid length"); return; }
    config.length = n;
    if (!readNumber(request, "seconds", 60, n)) { request->send(400, "text/plain", "Invalid timing"); return; }
    config.seconds = n;
    if (!readNumber(request, "brightness", MAX_BRIGHTNESS_PERCENT, n)) { request->send(400, "text/plain", "Invalid brightness"); return; }
    config.brightness = n;
    if (!readNumber(request, "repeat", 1, n)) { request->send(400, "text/plain", "Invalid repeat"); return; }
    config.repeat = n;
    for (uint8_t i = 0; i < MAX_OUTPUTS; ++i) {
      if (!(config.outputs & (1U << i))) continue;
      char key[12]; snprintf(key, sizeof(key), "opacity%u", i);
      if (!readNumber(request, key, 100, n)) { request->send(400, "text/plain", "Invalid opacity"); return; }
      config.opacity[i] = n;
    }
    if (!valid(config)) { request->send(400, "text/plain", "Invalid test configuration"); return; }
    portENTER_CRITICAL(&installationMux);
    const bool busy = shared.active || shared.pending;
    if (!busy) {
      queued = config;
      command = INSTALL_COMMAND_START;
      shared.pending = true;
      shared.message = "Starting";
    }
    portEXIT_CRITICAL(&installationMux);
    if (busy) request->send(409, "text/plain", "Stop the active sequence first");
    else request->send(202, "text/plain", "Starting");
  });
  AddURLtoList(PM_URL_INSTALLATION_CONTROL, HTTP_POST);

  tkr_web->server->on(PM_URL_INSTALLATION_STATUS, HTTP_GET, [](AsyncWebServerRequest* request) {
    Status status;
    portENTER_CRITICAL(&installationMux);
    status = shared;
    portEXIT_CRITICAL(&installationMux);
    String json;
    json.reserve(160 + status.count * 60);
    json = "{\"active\":";
    json += status.active ? "true" : "false";
    json += ",\"pending\":"; json += status.pending ? "true" : "false";
    json += ",\"test\":"; json += status.test;
    json += ",\"elapsed\":"; json += status.elapsed;
    json += ",\"duration\":"; json += status.duration;
    json += ",\"brightness\":"; json += status.effectiveBrightness;
    json += ",\"requestedBrightness\":"; json += status.config.brightness;
    json += ",\"selected\":"; json += status.config.outputs;
    json += ",\"tests\":"; json += status.config.tests;
    json += ",\"length\":"; json += status.config.length;
    json += ",\"seconds\":"; json += status.config.seconds;
    json += ",\"repeat\":"; json += status.config.repeat ? "true" : "false";
    json += ",\"message\":\""; json += status.message; json += "\",\"outputs\":[";
    for (uint8_t i = 0; i < status.count; ++i) {
      if (i) json += ',';
      json += "{\"id\":"; json += i;
      json += ",\"length\":"; json += status.outputs[i].length;
      json += ",\"pin\":"; json += status.outputs[i].pin;
      json += ",\"opacity\":"; json += status.config.opacity[i];
      json += ",\"supported\":"; json += status.outputs[i].supported ? "true" : "false";
      json += '}';
    }
    json += "]}";
    AsyncWebServerResponse* response = request->beginResponse(200, "application/json", json);
    response->addHeader("Cache-Control", "no-store");
    request->send(response);
  });
  AddURLtoList(PM_URL_INSTALLATION_STATUS, HTTP_GET);

  // Register the parent route last: the webserver also matches URL prefixes.
  tkr_web->server->on(PM_URL_INSTALLATION, HTTP_GET, [](AsyncWebServerRequest* request) {
    tkr_web->handleStaticContent(request, "", 200, FPSTR(CONTENT_TYPE_HTML), PAGE_installation, PAGE_installation_length);
  });
  AddURLtoList(PM_URL_INSTALLATION, HTTP_GET);

}

bool mAnimatorLight::Installation_Service() {
  const uint32_t now = millis();
  if (!active && (now - lastInventory >= 1000 || !lastInventory)) {
    lastInventory = now;
    inventory();
  }

  Command next = INSTALL_COMMAND_NONE;
  Config requested;
  if (BusManager::canAllShow()) {
    portENTER_CRITICAL(&installationMux);
    next = command;
    if (next == INSTALL_COMMAND_START || next == INSTALL_COMMAND_OUTPUTS) requested = queued;
    command = INSTALL_COMMAND_NONE;
    portEXIT_CRITICAL(&installationMux);
  }

  if (next == INSTALL_COMMAND_START && !active) {
    const char* error = nullptr;
    const size_t count = BusManager::getNumBusses();
    if (doInitBusses || isSuspended() || realtimeMode != REALTIME_MODE_INACTIVE) error = "Lighting engine busy";
    else if (!count || count > MAX_OUTPUTS || (uint32_t(requested.outputs) >> count)) error = "Invalid bus selection";
    else {
      bool any = false;
      for (uint8_t i = 0; i < count; ++i) {
        if (!(requested.outputs & (1U << i))) continue;
        const Bus* bus = BusManager::getBus(i);
        if (!supported(bus)) { error = "Selected bus cannot run addressable tests"; break; }
        if (requested.length > bus->getLength()) { error = "Requested length exceeds allocated bus length"; break; }
        any |= requested.opacity[i] != 0;
      }
      if (!any && !error) error = "Select a nonzero output opacity";
    }
    if (error) { publish(false, error, now); return false; }
    running = requested;
    currentTest = nextTest(running.tests, 0);
    started = stepStarted = now;
    lastFrame = now - 50;
    effectiveBrightness = uint8_t(uint16_t(running.brightness) * 255 / 100);
    #ifdef ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE
    effectiveBrightness = std::min<uint8_t>(effectiveBrightness, ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE);
    #endif
    #ifdef ENABLE_FEATURE_LIGHTS__RUNTIME_BRIGHTNESS_MAXIMUM
    if (tkr_iLight->brightness_maximum_override) effectiveBrightness = std::min(effectiveBrightness, tkr_iLight->brightness_maximum_override);
    #endif
    for (uint8_t i = 0; i < count; ++i) {
      Bus* bus = BusManager::getBus(i);
      if (supported(bus)) originalBrightness[i] = bus->getBrightness();
    }
    active = true;
    runningMessage = "Running";
    publish(true, runningMessage, now);
  }

  if (!active) {
    if (next == INSTALL_COMMAND_STOP) publish(false, "Stopped", now);
    return false;
  }

  if (!BusManager::canAllShow()) return true;

  if (next == INSTALL_COMMAND_OUTPUTS) {
    const size_t count = BusManager::getNumBusses();
    bool validOutputs = count <= MAX_OUTPUTS && !(uint32_t(requested.outputs) >> count);
    for (uint8_t i = 0; validOutputs && i < count; ++i) {
      if (!(requested.outputs & (1U << i))) continue;
      const Bus* bus = BusManager::getBus(i);
      validOutputs = supported(bus) && running.length <= bus->getLength();
    }
    if (validOutputs) {
      running.outputs = requested.outputs;
      for (uint8_t i = 0; i < MAX_OUTPUTS; ++i) running.opacity[i] = requested.opacity[i];
      runningMessage = "Running";
    } else runningMessage = "Output selection rejected";
    publish(true, runningMessage, now);
  }

  const char* finish = nullptr;
  const uint32_t duration = uint32_t(running.seconds) * 1000UL;
  if (next == INSTALL_COMMAND_STOP) finish = "Stopped";
  else if (now - started >= MAX_RUN_MS) finish = "Time limit reached";
  else if (doInitBusses || doReboot) finish = "Configuration changed";
  else if (now - stepStarted >= duration) {
    currentTest = nextTest(running.tests, currentTest + 1);
    if (currentTest == TEST_COUNT && running.repeat) currentTest = nextTest(running.tests, 0);
    if (currentTest == TEST_COUNT) finish = "Complete";
    else stepStarted = now;
  }

  if (finish) {
    const size_t count = std::min<size_t>(BusManager::getNumBusses(), MAX_OUTPUTS);
    for (uint8_t i = 0; i < count; ++i) {
      Bus* bus = BusManager::getBus(i);
      if (supported(bus)) {
        bus->setBrightness(originalBrightness[i]);
        // Clear every physical pixel first, including those outside a custom LED map.
        for (uint16_t j = 0; j < bus->getLength(); ++j) bus->setPixelColor(j, 0);
      }
    }
    if (currentPlaylist >= 0) playlistEntryStartedMs += now - started;
    if (transitionActive) transitionStartTime += now - started;
    active = false;
    if (!doInitBusses && _pixels) show(); // restore logical framebuffer before resuming effects
    else BusManager::show();
    force_update();
    publish(false, finish, now);
    return false;
  }

  if (now - lastFrame < 50) return true;
  lastFrame = now;
  const int16_t oldCCT = Bus::getCCT();
  Bus::setCCT(-1);
  const size_t count = std::min<size_t>(BusManager::getNumBusses(), MAX_OUTPUTS);
  for (uint8_t i = 0; i < count; ++i) {
    Bus* bus = BusManager::getBus(i);
    if (!supported(bus)) continue;
    const uint16_t actual = bus->getLength();
    const uint16_t len = running.length ? running.length : actual;
    const bool selected = running.outputs & (1U << i);
    bus->setBrightness(effectiveBrightness);
    for (uint16_t j = 0; j < actual; ++j) {
      const uint16_t index = bus->isReversed() ? actual - 1 - j : j;
      uint32_t c = selected ? colour(currentTest, i, uint8_t(count), j, len, now-stepStarted, duration) : 0;
      if (c && currentTest == INSTALL_TEST_WHITE && bus->hasWhite()) c = RGBW32(0,0,0,255);
      bus->setPixelColor(index, scale(c, running.opacity[i]));
    }
  }
  Bus::setCCT(oldCCT);
  BusManager::show(); // retain existing automatic bus current limiting
  publish(true, runningMessage, now);
  return true;
}
#endif
