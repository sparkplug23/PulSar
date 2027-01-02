#include "6_Lights/03_Animator/_AnimatorLight.h"

#ifdef USE_MODULE_LIGHTS_ANIMATOR

#if defined(ESP32) && defined(ENABLE_DEVFEATURE_LIGHTS__WEBUI_PALETTES_DETACHED_FREERTOS_TASK)
#include <atomic>
#include <memory>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#endif


#define Network WiFi


void mAnimatorLight::serializeSegment(JsonObject& root, mAnimatorLight::Segment& seg, byte id, bool forPreset, bool segmentBounds)
{
  root["id"] = id;
  if (segmentBounds) {
    root["start"] = seg.start;
    root["stop"] = seg.stop;
    if (isMatrix) {
      root[F("startY")] = seg.startY;
      root[F("stopY")]  = seg.stopY;
    }
  }
  if (!forPreset) root["len"] = seg.stop - seg.start;
  root["grp"]    = seg.grouping;
  root["dec"]    = seg.decimate;
  root[F("spc")] = seg.spacing;
  root[F("of")]  = seg.offset;
  root["on"]     = seg.on;
  root["frz"]    = seg.freeze;
  byte segbri    = seg.opacity;
  root["bri"]    = (segbri) ? segbri : 255;

  if (segmentBounds && seg.name != nullptr) root["n"] = reinterpret_cast<const char *>(seg.name); //not good practice, but decreases required JSON buffer

  root["cct"] = seg.palette_id < 5 ? seg.segcol[seg.palette_id].getCCT() : 255;
  
  root[F("set")] = 0;//seg.set;    // unknown, phase into newer WLED UI

  if (segmentBounds && seg.name != nullptr) root["n"] = reinterpret_cast<const char *>(seg.name); //not good practice, but decreases required JSON buffer

  /**
   * @brief Changing from WLED
   * 
   * My RGBW values, stored in RgbwwColor, are stored as 0-255 values with their maximum value. 
   * - Since white will always be 255 in single white mode, or changes when CCT is used, this value does not represent the actual white value and should be control the slider.
   * Instead, the white (brightness) needs to be controlled by the segment white brightness, and independant of the rgbcct value
   * 
   */
  char colstr[128]; colstr[0] = '['; colstr[1] = '\0';
  for (size_t i = 0; i < 5; i++)
  {
    byte segcol[5]; 
    segcol[0] = seg.segcol[i].getRed();
    segcol[1] = seg.segcol[i].getGreen();
    segcol[2] = seg.segcol[i].getBlue();
    segcol[3] = seg.segcol[i].getWhite(); // white channels inside RgbwwColor is always stored as max value, so slider should reflect the global CCT brightness
    segcol[4] = seg.segcol[i].getWhite(); // white channels inside RgbwwColor is always stored as max value, so slider should reflect the global CCT brightness
    char tmpcol[40];
    snprintf_P(tmpcol, sizeof(tmpcol), PSTR("[%u,%u,%u,%u,%u]"), segcol[0], segcol[1], segcol[2], segcol[3], segcol[4]);
    strcat(colstr, i<4 ? strcat(tmpcol, ",") : tmpcol);
  }
  strcat(colstr, "]");
  // ALOG_INF(PSTR("colstr OUT = %s"), colstr);
  root["col"] = serialized(colstr);

  // root["rgbbri"] = seg.getBrightnessRGB();
  // root["cctbri"] = seg.getBrightnessCCT();

  root["palix"] = seg.live_palette.intensity;

  root["fx"]  = seg.effect_id;
  root["sx"]  = seg.speed;
  root["ix"]  = seg.intensity;
  root["ep"]  = seg.cycle_time__rate_ms;
  root["pal"] = seg.palette_id;
  root["pal2"] = seg.palette2_id;
  root["c1"]  = seg.custom1;
  root["c2"]  = seg.custom2;
  root["c3"]  = seg.custom3;
  root["v0"]  = seg.params_user[0];
  root["v1"]  = seg.params_user[1];
  root["v2"]  = seg.params_user[2];
  root["v3"]  = seg.params_user[3];
  root["sel"] = seg.isSelected();
  root["rev"] = seg.reverse;
  root["mi"]  = seg.mirror;
  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  if (isMatrix) {
    root["rY"] = seg.reverse_y;
    root["mY"] = seg.mirror_y;
    root[F("tp")] = seg.transpose;
  }
  #endif
  root["o1"]  = seg.check1;
  root["o2"]  = seg.check2;
  root["o3"]  = seg.check3;
  root["si"]  = seg.soundSim;
  root["m12"] = seg.map1D2D;
}

void mAnimatorLight::serializeState(JsonObject root, bool forPreset, bool includeBri, bool segmentBounds, bool selectedSegmentsOnly)
{
  if (includeBri) {
    root["on"] = tkr_iLight->_briRGB_Global > 0;
    root["bri"] = tkr_iLight->_briRGB_Global;

    // NEW: write the separate channels your deserializer expects
    root["cBri"] = tkr_iLight->getBriRGB_Global(); // or _briRGB_Global if that's the accessor
    root["wBri"] = tkr_iLight->_briCT_Global;  // your CCT/white global brightness
  
  }

  if (!forPreset) {
    if (tkr_mfile->errorFlag) {root[F("error")] = tkr_mfile->errorFlag; tkr_mfile->errorFlag = ERR_NONE;} //prevent error message to persist on screen

    root["ps"] = (currentPreset > 0) ? currentPreset : -1;    
    
    #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
    root[F("pl")] = currentPlaylist;
    #endif

    root["bs"] = blendingStyle;

    JsonObject nl = root.createNestedObject("nl");
    nl["on"] = nightlightActive;
    nl["dur"] = nightlightDelayMins;
    nl["mode"] = nightlightMode;
    nl[F("tbri")] = nightlightTargetBri;
    if (nightlightActive) {
      nl[F("rem")] = (nightlightDelayMs - (millis() - nightlightStartTime)) / 1000; // seconds remaining
    } else {
      nl[F("rem")] = -1;
    }

    JsonObject udpn = root.createNestedObject("udpn");
    udpn["send"] = notifyDirect;
    udpn["recv"] = receiveNotifications;

    root[F("lor")] = realtimeOverride;
  }
  
  // in serializeState(...), after other globals
  root["tb"] = (int32_t)(millis() + timebase);  // matches: timebase = tb - millis();


  root[F("mainseg")] = getMainSegmentId();

  JsonArray seg = root.createNestedArray("seg");
  for (size_t s = 0; s < getMaxSegments(); s++) {
    if (s >= getSegmentsNum()) {
      if (forPreset && segmentBounds && !selectedSegmentsOnly) { //disable segments not part of preset
        JsonObject seg0 = seg.createNestedObject();
        seg0["stop"] = 0;
        continue;
      } else
        break;
    }
    mAnimatorLight::Segment &sg = getSegment(s);
    if (forPreset && selectedSegmentsOnly && !sg.isSelected()) continue;
    if (sg.isActive()) {
      JsonObject seg0 = seg.createNestedObject();
      serializeSegment(seg0, sg, s, forPreset, segmentBounds);
    } else if (forPreset && segmentBounds) { //disable segments not part of preset
      JsonObject seg0 = seg.createNestedObject();
      seg0["stop"] = 0;
    }
  }

  #ifdef ENABLE_FEATURE_LIGHTING__STANDBY_NEW

  
  if (!forPreset)
  {
    JsonObject standby_obj = root.createNestedObject("standby");

    standby_obj["Version"] = standby.version;
    standby_obj["TemplateID"] = standby.template_id;
    standby_obj["Arm"] = standby.armed;
    standby_obj["Enabled"] = standby.enabled;

    standby_obj["AwakeSecs"] = standby.awake_secs;
    standby_obj["StandbySecs"] = standby.standby_secs;

    standby_obj["WakeTransitionSecs"] = standby.wake_transition_secs;
    standby_obj["StandbyTransitionSecs"] = standby.standby_transition_secs;

    standby_obj["LeaveMode"] =
      standby.leave_mode == STANDBY_LEAVE_MODE_TARGET ? "Target" : "Snapshot";

    standby_obj["LeaveTargetID"] = standby.leave_target_id;

    standby_obj["ActiveTargetIndex"] = standby.active_target_index;
    standby_obj["ActiveTargetID"] = standby.active_target_id;

    standby_obj["AwakeTimerRunning"] = standby.tick__awake.IsRunning();
    standby_obj["StandbyTimerRunning"] = standby.tick__standby.IsRunning();

    standby_obj["AwakeRemainingSecs"] =
      standby.tick__awake.IsRunning() ? standby.tick__awake.Value() : 0;

    standby_obj["StandbyRemainingSecs"] =
      standby.tick__standby.IsRunning() ? standby.tick__standby.Value() : 0;

    JsonArray targets = standby_obj.createNestedArray("Targets");

    for (const STANDBY_TARGET& target : standby.targets)
    {
      JsonObject target_obj = targets.createNestedObject();

      target_obj["Enabled"] = target.enabled;
      target_obj["Start"] = target.start;
      target_obj["End"] = target.end;
      target_obj["TargetID"] = target.target_id;
    }
  }


  #endif


}

void mAnimatorLight::serializeInfo(JsonObject root)
{
  
  tkr_anim->force_update(); // New data in, so we should update

  // root[F("ver")] = "versionString";
  root[F("vid")] = PROJECT_VERSION;
  // root[F("cn")] = "WLED_CODENAME";

  JsonObject leds = root.createNestedObject("leds");
  leds[F("count")] = getLengthTotal();
  leds[F("pwr")] = currentMilliamps;
  leds["fps"] = getFps();
  leds[F("maxpwr")] = (currentMilliamps)? ablMilliampsMax : 0;
  leds[F("maxseg")] = getMaxSegments();
  leds[F("actseg")] = getActiveSegmentsNum();
  leds[F("seglock")] = false; //might be used in the future to prevent modifications to segment config

  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  if (isMatrix) {
    JsonObject matrix = leds.createNestedObject("matrix");
    matrix["w"] = Segment::maxWidth;
    matrix["h"] = Segment::maxHeight;
  }
  #endif

  uint8_t totalLC = 0;
  JsonArray lcarr = leds.createNestedArray(F("seglc"));
  size_t nSegs = getSegmentsNum();
  for (size_t s = 0; s < nSegs; s++) {
    if (!getSegment(s).isActive()) continue;
    uint8_t lc = getSegment(s).getLightCapabilities();
    totalLC |= lc;
    lcarr.add(lc);  // This is what enable colour picker!!!
  }

  leds["lc"] = totalLC;

  // leds[F("rgbw")] = hasRGBWBus(); // deprecated, use info.leds.lc
  leds[F("wv")]   = totalLC & 0x02;     // deprecated, true if white slider should be displayed for any segment
  leds["cct"]     = totalLC & 0x04;     // deprecated, use info.leds.lc

  root[F("str")] = syncToggleReceive;

  root[F("name")] = serverDescription;
  // root[F("udpport")] = 123;//udpPort;
  root["live"] = (bool)realtimeMode;
  root[F("liveseg")] = -1;//useMainSegmentOnly ? getMainSegmentId() : -1;  // if using main segment only for live

  switch (realtimeMode) {
    case REALTIME_MODE_INACTIVE: root["lm"] = ""; break;
    case REALTIME_MODE_GENERIC:  root["lm"] = ""; break;
    case REALTIME_MODE_UDP:      root["lm"] = F("UDP"); break;
    case REALTIME_MODE_HYPERION: root["lm"] = F("Hyperion"); break;
    case REALTIME_MODE_E131:     root["lm"] = F("E1.31"); break;
    case REALTIME_MODE_ADALIGHT: root["lm"] = F("USB Adalight/TPM2"); break;
    case REALTIME_MODE_ARTNET:   root["lm"] = F("Art-Net"); break;
    case REALTIME_MODE_TPM2NET:  root["lm"] = F("tpm2.net"); break;
    case REALTIME_MODE_DDP:      root["lm"] = F("DDP"); break;
  }

  if (realtimeIP[0] == 0)
  {
    root[F("lip")] = "";
  } else {
    root[F("lip")] = realtimeIP.toString();
  }

  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__CORE
  root[F("ws")] = websocket_lights->count();
  #endif

  root[F("fxcount")] = getEffectIdLimit();
  root[F("palcount")] = getPaletteCount();
  root[F("cpalcount")] = customPalettes.size(); //number of custom palettes

  JsonArray ledmaps = root.createNestedArray(F("maps"));
  // for (size_t i=0; i<WLED_MAX_LEDMAPS; i++) {
  //   if ((ledMaps>>i) & 0x00000001U) {
  //     JsonObject ledmaps0 = ledmaps.createNestedObject();
  //     ledmaps0["id"] = i;
  //     #ifndef ESP8266
  //     if (i && ledmapNames[i-1]) ledmaps0["n"] = ledmapNames[i-1];
  //     #endif
  //   }
  // }

  JsonObject wifi_info = root.createNestedObject("wifi");
  wifi_info[F("bssid")] = WiFi.BSSIDstr();

  int qrssi = WiFi.RSSI();

  wifi_info[F("rssi")] = qrssi;
  wifi_info[F("channel")] = WiFi.channel();

  JsonObject fs_info = root.createNestedObject("fs");
  fs_info["u"] = tkr_mfile->fsBytesUsed / 1024;
  fs_info["t"] = tkr_mfile->fsBytesTotal / 1024;
  fs_info[F("pmt")] = tkr_anim->presetsModifiedTime;

  // root[F("ndc")] =123;// nodeListEnabled ? (int)Nodes.size() : -1;

  #ifdef ARDUINO_ARCH_ESP32
    wifi_info[F("txPower")] = (int) WiFi.getTxPower();
    wifi_info[F("sleep")] = (bool) WiFi.getSleep();
  #if !defined(CONFIG_IDF_TARGET_ESP32C2) && !defined(CONFIG_IDF_TARGET_ESP32C3) && !defined(CONFIG_IDF_TARGET_ESP32S2) && !defined(CONFIG_IDF_TARGET_ESP32S3)
    root[F("arch")] = "esp32";
  #else
    root[F("arch")] = ESP.getChipModel();
  #endif
  root[F("core")] = ESP.getSdkVersion();
  //root[F("maxalloc")] = ESP.getMaxAllocHeap();
    root[F("resetReason0")] = (int)rtc_get_reset_reason(0);
    root[F("resetReason1")] = (int)rtc_get_reset_reason(1);
  root[F("lwip")] = 0; //deprecated
  #else
  root[F("arch")] = "esp8266";
  root[F("core")] = ESP.getCoreVersion();
  //root[F("maxalloc")] = ESP.getMaxFreeBlockSize();
    root[F("resetReason")] = (int)ESP.getResetInfoPtr()->reason;
  root[F("lwip")] = LWIP_VERSION_MAJOR;
  #endif

  root[F("freeheap")] = ESP.getFreeHeap();
  #if defined(ARDUINO_ARCH_ESP32) && defined(BOARD_HAS_PSRAM)
  if (psramFound()) root[F("psram")] = ESP.getFreePsram();
  #endif
  // root[F("uptime")] = millis()/1000 + rolloverMillis*4294967;

  uint16_t os = 0;
  os  = 0x80;
    #ifdef WLED_DEBUG_HOST
    os |= 0x0100;
    if (!netDebugEnabled) os &= ~0x0080;
    #endif
  #ifndef WLED_DISABLE_ALEXA
  os += 0x40;
  #endif

  //os += 0x20; // indicated now removed Blynk support, may be reused to indicate another build-time option

  #ifdef USERMOD_CRONIXIE
  os += 0x10;
  #endif
  #ifndef WLED_DISABLE_FILESYSTEM
  os += 0x08;
  #endif
  // #ifndef WLED_DISABLE_HUESYNC
  // os += 0x04;
  // #endif
  #ifdef WLED_ENABLE_ADALIGHT
  os += 0x02;
  #endif
  #ifndef WLED_DISABLE_OTA
  os += 0x01;
  #endif
  root[F("opt")] = os;

  root[F("brand")] = "WLED";
  root[F("product")] = F("FOSS");
  // root["mac"] = escapedMac;
  char s[16] = "";
  if (Network.isConnected())
  {
    IPAddress localIP = Network.localIP();
    sprintf(s, "%d.%d.%d.%d", localIP[0], localIP[1], localIP[2], localIP[3]);
  }
  root["ip"] = s;
}

// deserializes WLED state (gDoc points to doc object if called from web server)
// presetId is non-0 if called from handlePreset()
bool  mAnimatorLight::deserializeState(JsonObject root, byte callMode, uint16_t presetId)
{
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  if (Installation_IsActive()) return false;
  #endif
  ALOG_INF(PSTR("deserializeState"));

  bool stateResponse = root[F("v")] | false;

  // Manual WebUI state changes must not inherit a long playlist/preset transition.
  // Keep preset loads and effect-owned timing outside of this manual-control limit.
  constexpr uint16_t webui_transition_max_ms = 2000;
  const bool manual_state_change = presetId == PRESET_ID_NONE &&
    !root.containsKey("ps") && !root.containsKey("pd") && !root.containsKey("playlist") &&
    !root.containsKey("psave") && !root.containsKey("pdel") && !root.containsKey("win") &&
    (root.containsKey("seg") || root.containsKey("bri") || root.containsKey("on"));

  if (manual_state_change)
  {
    if (getTransition() > webui_transition_max_ms)
    {
      setTransition(webui_transition_max_ms);
      jsonTransitionOnce = true;
    }

    // Compress an in-flight transition without jumping its current blend progress.
    // Only touch segments addressed by this manual edit (or all for global on/bri).
    auto limitManualTransition = [&](Segment& seg)
    {
      if (!seg.isInTransition() || seg._t->_dur <= webui_transition_max_ms) return;
      const uint32_t now_ms = millis();
      const uint32_t elapsed_ms = now_ms - seg._t->_start;
      const uint16_t old_duration_ms = seg._t->_dur;
      if (elapsed_ms >= old_duration_ms)
      {
        seg.stopTransition();
        return;
      }
      seg._t->_start = now_ms - (elapsed_ms * webui_transition_max_ms / old_duration_ms);
      seg._t->_dur = webui_transition_max_ms;
      seg.oneshot_transition_time_ms = webui_transition_max_ms;
    };

    JsonVariant manual_segments = root["seg"];
    if (root.containsKey("bri") || root.containsKey("on"))
    {
      for (Segment& seg : segments) limitManualTransition(seg);
    }
    else if (manual_segments.is<JsonObject>())
    {
      const int id = manual_segments["id"] | -1;
      for (size_t s = 0; s < getSegmentsNum(); s++)
      {
        Segment& seg = getSegment(s);
        if (id < 0 ? seg.isSelected() : static_cast<size_t>(id) == s) limitManualTransition(seg);
      }
    }
    else if (manual_segments.is<JsonArray>())
    {
      size_t index = 0;
      for (JsonObject elem : manual_segments.as<JsonArray>())
      {
        const int id = elem["id"] | static_cast<int>(index++);
        if (id >= 0 && static_cast<size_t>(id) < getSegmentsNum()) limitManualTransition(getSegment(id));
      }
    }
  }


  #if defined(WLED_DEBUG_HOST)
  netDebugEnabled = root[F("debug")] | netDebugEnabled;
  #endif

  bool onBefore = tkr_iLight->_briRGB_Global;
  getVal(root["bri"], tkr_iLight->_briRGB_Global);
  if (tkr_iLight->_briRGB_Global != briOld) stateChanged = true;

  ALOG_INF(PSTR("web->>bri %d"),tkr_iLight->_briRGB_Global);

  // bool onBefore = tkr_iLight->_briRGB_Global ; //bri
  // if(getVal(root["bri"], &tkr_iLight->_briRGB_Global))
  // {
  //   //if it was updated, tmp update this bus
    // BusManager::setBrightness( tkr_iLight->getBriRGB_Global() ); // fix re-initialised bus' brightness
  // }


  // getVal(root["cBri"], &tkr_iLight->_briRGB_Global);
  // getVal(root["wBri"], &tkr_iLight->_briCT_Global);


  bool on = root["on"] | (tkr_iLight->_briRGB_Global > 0);
  if (!on != !tkr_iLight->_briRGB_Global) toggleOnOff();

  if (root["on"].is<const char*>() && root["on"].as<const char*>()[0] == 't') {
    if (onBefore || !tkr_iLight->_briRGB_Global) toggleOnOff(); // do not toggle off again if just turned on by bri (makes e.g. "{"on":"t","bri":32}" work)
  }

  if (tkr_iLight->_briRGB_Global && !onBefore) { // unfreeze all segments when turning on
    for (size_t s=0; s < getSegmentsNum(); s++) {
      getSegment(s).freeze = false;
    }
    if (realtimeMode && !realtimeOverride && useMainSegmentOnly) { // keep live segment frozen if live
      getMainSegment().freeze = true;
    }
  }

  if (root["bs"].is<int>())
  {
    const int style = root["bs"].as<int>();

    if ((style >= 0 && style <= 19) || style == TRANSITION_FADE_OVER)
    {
      if (blendingStyle != style)
      {
        blendingStyle = style;
        stateChanged = true;
      }
    }
  }

  int tr = -1;
  tr = root[F("tb")] | -1;
  if (tr >= 0) timebase = ((uint32_t)tr) - millis();

  JsonObject nl       = root["nl"];
  nightlightActive    = nl["on"]      | nightlightActive;
  nightlightDelayMins = nl["dur"]     | nightlightDelayMins;
  nightlightMode      = nl["mode"]    | nightlightMode;
  nightlightTargetBri = nl[F("tbri")] | nightlightTargetBri;

  JsonObject udpn      = root["udpn"];
  notifyDirect         = udpn["send"] | notifyDirect;
  receiveNotifications = udpn["recv"] | receiveNotifications;
  if ((bool)udpn[F("nn")]) callMode = CALL_MODE_NO_NOTIFY; //send no notification just for this request

  unsigned long timein = root["time"] | UINT32_MAX; //backup time source if NTP not synced
  if (timein != UINT32_MAX) {
    // setTimeFromAPI(timein);
    // if (presetsModifiedTime == 0) presetsModifiedTime = timein;
  }

  if (root[F("psave")].isNull()) doReboot = root[F("rb")] | doReboot;

  // do not allow changing main segment while in realtime mode (may get odd results else)
  if (!realtimeMode) setMainSegmentId(root[F("mainseg")] | getMainSegmentId()); // must be before realtimeLock() if "live"

  realtimeOverride = root[F("lor")] | realtimeOverride;
  if (realtimeOverride > 2) realtimeOverride = REALTIME_OVERRIDE_ALWAYS;
  if (realtimeMode && useMainSegmentOnly) {
    getMainSegment().freeze = !realtimeOverride;
  }

  if (root.containsKey("live")) {
    if (root["live"].as<bool>()) {
      jsonTransitionOnce = true;
      realtimeLock(65000);
    } else {
      exitRealtime();
    }
  }

  int it = 0;
  JsonVariant segVar = root["seg"];
  if (segVar.is<JsonObject>())
  {

    DEBUG_LINE_HERE;

    int id = segVar["id"] | -1;
    //if "seg" is not an array and ID not specified, apply to all selected/checked segments
    if (id < 0) {
      //apply all selected segments
      //bool didSet = false;
      for (size_t s = 0; s < getSegmentsNum(); s++) {
    DEBUG_LINE_HERE;
        mAnimatorLight::Segment &sg = getSegment(s);
        if (sg.isSelected()) {
    DEBUG_LINE_HERE;
          deserializeSegment(segVar, s, presetId);
          //didSet = true;
        }
      }
      //TODO: not sure if it is good idea to change first active but unselected segment
      //if (!didSet) deserializeSegment(segVar, getMainSegmentId(), presetId);
    } else {
    DEBUG_LINE_HERE;
      deserializeSegment(segVar, id, presetId); //apply only the segment with the specified ID
    }
  } else {
    size_t deleted = 0;
    JsonArray segs = segVar.as<JsonArray>();
    for (JsonObject elem : segs) {
      if (deserializeSegment(elem, it++, presetId) && !elem["stop"].isNull() && elem["stop"]==0) deleted++;
    }
    if (getSegmentsNum() > 3 && deleted >= getSegmentsNum()/2U)
    {
      ALOG_WRN(PSTR("Deleting segments"));
      purgeSegments(); // batch deleting more than half segments
    }
  }

  // usermods.readFromJsonState(root);

  // loadLedmap = root[F("ledmap")] | loadLedmap;


  #ifdef ENABLE_FEATURE_LIGHTING__CORE__PRESETS

  uint16_t ps = root[F("psave")];
  if(ps > PRESET_ID_NONE && ps != PRESET_ID_TEMP) savePreset(ps, nullptr, root);

  ps = root[F("pdel")]; //deletion
  if(ps > PRESET_ID_NONE && ps != PRESET_ID_TEMP) deletePreset(ps);

  // HTTP API commands (must be handled before "ps")
  const char* httpwin = root["win"];
  if (httpwin) {
    String apireq = "win"; apireq += '&'; // reduce flash string usage
    apireq += httpwin;
    ALOG_INF(PSTR("Did I enter here 1?"));
    #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__CORE
    handle__HTTP__GET_QueryAPI(nullptr, apireq, false);    // may set stateChanged
    #endif
  }

  // // applying preset (2 cases: a) API call includes all preset values ("pd"), b) API only specifies preset ID ("ps"))
  // byte presetToRestore = 0;
  // // a) already applied preset content (requires "seg" or "win" but will ignore the rest)
  // if (!root["pd"].isNull() && stateChanged) {
  //   currentPreset = root[F("pd")] | currentPreset;
  //   if (root["win"].isNull()) presetCycCurr = currentPreset; // otherwise it was set in handle__HTTP__GET_QueryAPI() [set.cpp]
  //   presetToRestore = currentPreset; // stateUpdated() will clear the preset, so we need to restore it after
    
  //     #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
  //     unloadPlaylist();// applying a preset unloads the playlist, may be needed here too?
  //     #endif
      
  // } else if (!root["ps"].isNull()) {
  //   ps = presetCycCurr;
  //   if (root["win"].isNull() && getVal(root["ps"], ps, 0, 0) && ps > 0 && ps < 251 && ps != currentPreset) {
  //     // b) preset ID only or preset that does not change state (use embedded cycling limits if they exist in getVal())
  //     presetCycCurr = ps;
  //     #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
  //     unloadPlaylist();          // applying a preset unloads the playlist
  //     #endif
  //     applyPreset(ps, callMode); // async load from file system (only preset ID was specified)
  //     return stateResponse;
  //   }
  // }
    // Applying preset:
  //
  //   pd:
  //     The request already contains, or has already applied, the preset state.
  //     Record the supplied preset ID as active and stop any running playlist.
  //
  //   ps:
  //     The request contains only a preset ID. Load that preset asynchronously
  //     from the preset file and stop any running playlist.
  uint16_t presetToRestore = 0;

  if (!root["pd"].isNull())
  {
    ALOG_INF(PSTR("Applying preset from 'pd' parameter"));
    const uint16_t appliedPreset = root[F("pd")] | 0;

    if (appliedPreset > PRESET_ID_NONE && appliedPreset < PRESET_ID_TEMP)
    {
      currentPreset = appliedPreset;

      if (root["win"].isNull())
      {
        presetCycCurr = currentPreset;
      }

      #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
      unloadPlaylist();
      #endif

      // stateUpdated() clears currentPreset when normal state values change.
      // Restore the explicitly selected preset after stateUpdated().
      presetToRestore = currentPreset;
    }
  }
  else if (!root["ps"].isNull())
  {
    ps = presetCycCurr;

    if (
      root["win"].isNull() &&
      getVal(root["ps"], ps, (uint16_t)0, (uint16_t)0) &&
      ps > PRESET_ID_NONE &&
      ps < PRESET_ID_TEMP
    )
    {
      presetCycCurr = ps;

      #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
      unloadPlaylist();
      #endif

      applyPreset(ps, callMode);
      return stateResponse;
    }
  }


  #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
  JsonObject playlist = root[F("playlist")];
  if (!playlist.isNull() && loadPlaylist(playlist, presetId)) {
    //do not notify here, because the first playlist entry will do
    if (root["on"].isNull()) callMode = CALL_MODE_NO_NOTIFY;
    else callMode = CALL_MODE_DIRECT_CHANGE;  // possible bugfix for playlist only containing HTTP API preset FX=~
    ALOG_INF(PSTR("JsonObject playlist = root[F(\"playlist\")];"));
  }else{
    ALOG_DBM(PSTR("playlist.isNull()"));
  }
  DEBUG_PRINTLN("HERE");
  #endif

  if (root.containsKey(F("rmcpal")) && root[F("rmcpal")].as<bool>()) {
    if (customPalettes.size()) {
      char fileName[32];
      sprintf_P(fileName, PSTR("/palette%d.json"), customPalettes.size()-1);
      if (FILE_SYSTEM.exists(fileName)) FILE_SYSTEM.remove(fileName);
      loadCustomPalettes();
    }
  }

  // ALOG_INF(PSTR("deserializeState end =>> does my normal commandjson need done here?"));

  stateUpdated(callMode); // if stateChanged
  
  if (presetToRestore) currentPreset = presetToRestore;
  
  #endif // ENABLE_FEATURE_LIGHTING__CORE__PRESETS

  return stateResponse;
}


//helper to get int value with in/decrementing support via ~ syntax
void mAnimatorLight::parseNumber(const char* str, byte &val, byte minv, byte maxv)
{
  if (str == nullptr || str[0] == '\0') return;
  if (str[0] == 'r') {val = hw_random8(minv,maxv?maxv:255); return;} // maxv for random cannot be 0
  bool wrap = false;
  if (str[0] == 'w' && strlen(str) > 1) {str++; wrap = true;}
  if (str[0] == '~') {
    int out = atoi(str +1);
    if (out == 0) {
      if (str[1] == '0') return;
      if (str[1] == '-') {
        val = (int)(val -1) < (int)minv ? maxv : min((int)maxv,(val -1)); //-1, wrap around
      } else {
        val = (int)(val +1) > (int)maxv ? minv : max((int)minv,(val +1)); //+1, wrap around
      }
    } else {
      if (wrap && val == maxv && out > 0) out = minv;
      else if (wrap && val == minv && out < 0) out = maxv;
      else {
        out += val;
        if (out > maxv) out = maxv;
        if (out < minv) out = minv;
      }
      val = out;
    }
    return;
  } else if (minv == maxv && minv == 0) { // limits "unset" i.e. both 0
    byte p1 = atoi(str);
    const char* str2 = strchr(str,'~'); // min/max range (for preset cycle, e.g. "1~5~")
    if (str2) {
      byte p2 = atoi(++str2);           // skip ~
      if (p2 > 0) {
        while (isdigit(*(++str2)));     // skip digits
        parseNumber(str2, val, p1, p2);
        return;
      }
    }
  }
  val = atoi(str);
}

//helper to get uint16_t value with in/decrementing support via ~ syntax
void mAnimatorLight::parseNumber(const char* str, uint16_t &val, uint16_t minv, uint16_t maxv)
{
  if (str == nullptr || str[0] == '\0') return;

  if (str[0] == 'r')
  {
    uint32_t upper = maxv ? maxv : UINT16_MAX;
    if (upper <= minv) upper = (uint32_t)minv + 1;
    val = (uint16_t)random((uint32_t)minv, upper);
    return;
  }

  bool wrap = false;

  if (str[0] == 'w' && strlen(str) > 1)
  {
    str++;
    wrap = true;
  }

  if (str[0] == '~')
  {
    int32_t out = strtol(str + 1, nullptr, 10);

    if (out == 0)
    {
      if (str[1] == '0') return;

      if (str[1] == '-')
      {
        val = ((int32_t)val - 1 < (int32_t)minv) ? maxv : min((int32_t)maxv, (int32_t)val - 1);
      }
      else
      {
        val = ((int32_t)val + 1 > (int32_t)maxv) ? minv : max((int32_t)minv, (int32_t)val + 1);
      }
    }
    else
    {
      if (wrap && val == maxv && out > 0)
      {
        out = minv;
      }
      else if (wrap && val == minv && out < 0)
      {
        out = maxv;
      }
      else
      {
        out += val;

        if (out > maxv) out = maxv;
        if (out < minv) out = minv;
      }

      val = (uint16_t)out;
    }

    return;
  }
  else if (minv == maxv && minv == 0)
  {
    uint16_t p1 = (uint16_t)strtoul(str, nullptr, 10);

    const char* str2 = strchr(str, '~');

    if (str2)
    {
      uint16_t p2 = (uint16_t)strtoul(++str2, nullptr, 10);

      if (p2 > 0)
      {
        while (isdigit(*(++str2)));
        parseNumber(str2, val, p1, p2);
        return;
      }
    }
  }

  uint32_t parsed = strtoul(str, nullptr, 10);

  if (parsed > UINT16_MAX) parsed = UINT16_MAX;

  val = (uint16_t)parsed;
}
//getVal supports inc/decrementing and random ("X~Y(r|~[w][-][Z])" form)
bool mAnimatorLight::getVal(JsonVariant elem, uint16_t &val, uint16_t vmin, uint16_t vmax)
{
  if (elem.is<int>()) {
    int32_t value = elem.as<int32_t>();
    if (value < 0 || value > UINT16_MAX) return false; //ignore e.g. {"ps":-1}
    val = (uint16_t)value;
    return true;
  } else if (elem.is<const char*>()) {
    const char* str = elem;
    size_t len = strnlen(str, 14);
    if (len == 0 || len > 12) return false;
    // fix for #3605 & #4346
    // ignore vmin and vmax and use as specified in API
    if (len > 3 && (strchr(str,'r') || strchr(str,'~') != strrchr(str,'~'))) vmax = vmin = 0; // we have "X~Y(r|~[w][-][Z])" form
    // end fix
    parseNumber(str, val, vmin, vmax);
    return true;
  }
  return false; //key does not exist
}

//helper to get int value at a position in string
int mAnimatorLight::getNumVal(const String* req, uint16_t pos)
{
  return req->substring(pos+3).toInt();
}


//getVal supports inc/decrementing and random ("X~Y(r|~[w][-][Z])" form)
bool  mAnimatorLight::getVal(JsonVariant elem, byte &val, byte vmin, byte vmax) {
  if (elem.is<int>()) {
		if (elem < 0) return false; //ignore e.g. {"ps":-1}
    val = elem;
    return true;
  } else if (elem.is<const char*>()) {
    const char* str = elem;
    size_t len = strnlen(str, 14);
    if (len == 0 || len > 12) return false;
    // fix for #3605 & #4346
    // ignore vmin and vmax and use as specified in API
    if (len > 3 && (strchr(str,'r') || strchr(str,'~') != strrchr(str,'~'))) vmax = vmin = 0; // we have "X~Y(r|~[w][-][Z])" form
    // end fix
    parseNumber(str, val, vmin, vmax);
    return true;
  }
  return false; //key does not exist
}


bool mAnimatorLight::getBoolVal(JsonVariant elem, bool dflt) {
  if (elem.is<const char*>() && elem.as<const char*>()[0] == 't') {
    return !dflt;
  } else {
    return elem | dflt;
  }
}



bool mAnimatorLight::updateVal(const char* req, const char* key, byte &val, byte minv, byte maxv)
{
  const char *v = strstr(req, key);
  if (v) v += strlen(key);
  else return false;
  parseNumber(v, val, minv, maxv);
  return true;
}
bool mAnimatorLight::updateVal(const char* req, const char* key, uint16_t &val, uint16_t minv, uint16_t maxv)
{
  const char *v = strstr(req, key);
  if (v) v += strlen(key);
  else return false;
  parseNumber(v, val, minv, maxv);
  return true;
}

size_t mAnimatorLight::printSetFormInput(Print& settingsScript, const char* key, const char* selector, int value) {
  return settingsScript.printf_P(PSTR("d.Sf.%s.%s=%d;"), key, selector, value);
}

size_t mAnimatorLight::printSetFormCheckbox(Print& settingsScript, const char* key, int val) {
  return printSetFormInput(settingsScript, key, PSTR("checked"), val);
}
size_t mAnimatorLight::printSetFormValue(Print& settingsScript, const char* key, int val) {
  return printSetFormInput(settingsScript, key, PSTR("value"), val);
}
size_t mAnimatorLight::printSetFormIndex(Print& settingsScript, const char* key, int index) {
  return printSetFormInput(settingsScript, key, PSTR("selectedIndex"), index);
}

size_t mAnimatorLight::printSetFormValue(Print& settingsScript, const char* key, const char* val) {
  return settingsScript.printf_P(PSTR("d.Sf.%s.value=\"%s\";"),key,val);
}

size_t mAnimatorLight::printSetClassElementHTML(Print& settingsScript, const char* key, const int index, const char* val) {
  return settingsScript.printf_P(PSTR("d.getElementsByClassName(\"%s\")[%d].innerHTML=\"%s\";"), key, index, val);
}








//contrary to the colorFromDecOrHexString() function, this uses the more standard RRGGBB / RRGGBBWW order
bool mAnimatorLight::colorFromHexString(byte* rgb, const char* in) {
  if (in == nullptr) return false;
  size_t inputSize = strnlen(in, 9);
  if (inputSize != 6 && inputSize != 8) return false;

  uint32_t c = strtoul(in, NULL, 16);

  if (inputSize == 6) {
    rgb[0] = (c >> 16);
    rgb[1] = (c >>  8);
    rgb[2] =  c       ;
  } else {
    rgb[0] = (c >> 24);
    rgb[1] = (c >> 16);
    rgb[2] = (c >>  8);
    rgb[3] =  c       ;
  }
  return true;
}




void mAnimatorLight::toggleOnOff()
{
  if (tkr_iLight->_briRGB_Global == 0)
  {
    tkr_iLight->_briRGB_Global = briLast;
  } else
  {
    briLast = tkr_iLight->_briRGB_Global;
    tkr_iLight->_briRGB_Global = 0;
  }
  stateChanged = true;
}



void mAnimatorLight::realtimeLock(uint32_t timeoutMs, byte md)
{
  if (!realtimeMode && !realtimeOverride) {
    uint16_t stop, start;
    if (useMainSegmentOnly) {
      mAnimatorLight::Segment& mainseg = getMainSegment();
      start = mainseg.start;
      stop  = mainseg.stop;
      mainseg.freeze = true;
    } else {
      start = 0;
      stop  = getLengthTotal();
    }
    // clear strip/segment
    for (size_t i = start; i < stop; i++) setPixelColor(i,BLACK);
    // if WLED was off and using main segment only, freeze non-main segments so they stay off
    if (useMainSegmentOnly && tkr_iLight->_briRGB_Global == 0) {
      for (size_t s=0; s < getSegmentsNum(); s++) {
        getSegment(s).freeze = true;
      }
    }
  }
  // if strip is off (bri==0) and not already in RTM
  if (briT == 0 && !realtimeMode && !realtimeOverride) {
    setBrightness(scaledBri(briLast), true);
  }

  if (realtimeTimeout != UINT32_MAX) {
    realtimeTimeout = (timeoutMs == 255001 || timeoutMs == 65000) ? UINT32_MAX : millis() + timeoutMs;
  }
  realtimeMode = md;

  if (realtimeOverride) return;
  if (arlsForceMaxBri) setBrightness(scaledBri(255), true);
  if (briT > 0 && md == REALTIME_MODE_GENERIC) show();
}

void mAnimatorLight::exitRealtime() {
  if (!realtimeMode) return;
  if (realtimeOverride == REALTIME_OVERRIDE_ONCE) realtimeOverride = REALTIME_OVERRIDE_NONE;
  setBrightness(scaledBri(tkr_iLight->_briRGB_Global), true);
  realtimeTimeout = 0; // cancel realtime mode immediately
  realtimeMode = REALTIME_MODE_INACTIVE; // inform UI immediately
  realtimeIP[0] = 0;
  if (useMainSegmentOnly) { // unfreeze live segment again
    getMainSegment().freeze = false;
  }
  // updateInterfaces(CALL_MODE_WS_SEND);
}


//simple macro for ArduinoJSON's or syntax
#define CJSON(a,b) a = b | a

void mAnimatorLight::getStringFromJson(char* dest, const char* src, size_t len) {
  if (src != nullptr) strlcpy(dest, src, len);
}

bool mAnimatorLight::deserializeConfig(JsonObject doc, bool fromFS) {
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  if (Installation_IsActive()) return false;
  #endif
  bool needsSave = false;

  #ifdef WLED_USE_ETHERNET
  JsonObject ethernet = doc[F("eth")];
  CJSON(ethernetType, ethernet["type"]);
  // NOTE: Ethernet configuration takes priority over other use of pins
  WLED::instance().initEthernet();
  #endif

  JsonObject id = doc["id"];
  getStringFromJson(serverDescription, id[F("name")], 33);
  #ifdef WLED_ENABLE_SIMPLE_UI
    CJSON(simplifiedUI, id[F("sui")]);
  #endif

#ifndef ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING

            JsonObject nw_ins_0 = doc["nw"]["ins"][0];
            getStringFromJson(clientSSID, nw_ins_0[F("ssid")], 33);
            //int nw_ins_0_pskl = nw_ins_0[F("pskl")];
            //The WiFi PSK is normally not contained in the regular file for security reasons.
            //If it is present however, we will use it
            getStringFromJson(clientPass, nw_ins_0["psk"], 65);

            JsonArray nw_ins_0_ip = nw_ins_0["ip"];
            JsonArray nw_ins_0_gw = nw_ins_0["gw"];
            JsonArray nw_ins_0_sn = nw_ins_0["sn"];

            for (byte i = 0; i < 4; i++) {
              CJSON(staticIP[i], nw_ins_0_ip[i]);
              CJSON(staticGateway[i], nw_ins_0_gw[i]);
              CJSON(staticSubnet[i], nw_ins_0_sn[i]);
            }

            JsonObject ap = doc["ap"];
            getStringFromJson(apSSID, ap[F("ssid")], 33);
            getStringFromJson(apPass, ap["psk"] , 65); //normally not present due to security
            //int ap_pskl = ap[F("pskl")];

            CJSON(apChannel, ap[F("chan")]);
            if (apChannel > 13 || apChannel < 1) apChannel = 1;

            CJSON(apHide, ap[F("hide")]);
            if (apHide > 1) apHide = 1;

            CJSON(apBehavior, ap[F("behav")]);

            noWifiSleep = doc[F("wifi")][F("sleep")] | !noWifiSleep; // inverted
            noWifiSleep = !noWifiSleep;
            //int wifi_phy = doc[F("wifi")][F("phy")]; //force phy mode n?
#endif 


  JsonObject hw = doc[F("hw")];

  // initialize LED pins and lengths prior to other HW (except for ethernet)
  JsonObject hw_led = hw["led"];

  uint8_t autoWhiteMode = RGBW_MODE_MANUAL_ONLY;
  CJSON(ablMilliampsMax, hw_led[F("maxpwr")]);
  CJSON(milliampsPerLed, hw_led[F("ledma")]);

  #ifdef ENABLE_DEVFEATURE_LIGHT__BUS_AUTO_WHITE_MODES
  Bus::setGlobalAWMode(hw_led[F("rgbwm")] | 255);
  #endif // ENABLE_DEVFEATURE_LIGHT__BUS_AUTO_WHITE_MODES

  CJSON(correctWB, hw_led["cct"]);
  CJSON(cctFromRgb, hw_led[F("cr")]);
  CJSON(cctBlending, hw_led[F("cb")]);

  // Bus::setCCTBlend(cctBlending);

  setTargetFps(hw_led["fps"]); //NOP if 0, default 42 FPS
  CJSON(useLedsArray, hw_led[F("ld")]);

  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  // 2D Matrix Settings
  JsonObject matrix = hw_led[F("matrix")];
  if (!matrix.isNull()) {
    isMatrix = true;
    CJSON(panels, matrix[F("mpc")]);
    panel.clear();
    ALOG_INF(PSTR("panel.clear() HERE H?????????????????????????????????????????????????????"));
    JsonArray panels_j = matrix[F("panels")];
    uint8_t s = 0;
    if (!panels_j.isNull()) {
      panel.reserve(max(1U,min((size_t)panels,(size_t)WLED_MAX_PANELS)));  // pre-allocate memory for panels
      for (JsonObject pnl : panels_j) {
        Panel p;
        CJSON(p.bottomStart, pnl["b"]);
        CJSON(p.rightStart,  pnl["r"]);
        CJSON(p.vertical,    pnl["v"]);
        CJSON(p.serpentine,  pnl["s"]);
        CJSON(p.xOffset,     pnl["x"]);
        CJSON(p.yOffset,     pnl["y"]);
        CJSON(p.height,      pnl["h"]);
        CJSON(p.width,       pnl["w"]);
        panel.push_back(p);
        if (++s >= WLED_MAX_PANELS || s >= panels) break; // max panels reached
      }
    } else {
      // fallback
      Panel p;
      panels = 1;
      p.height = p.width = 8;
      p.xOffset = p.yOffset = 0;
      p.options = 0;
      panel.push_back(p);
    }
    // cannot call setUpMatrix() here due to already locked JSON buffer
  }
  #endif

  JsonArray ins = hw_led["ins"];

  if (fromFS || !ins.isNull()) {
    uint8_t s = 0;  // bus iterator
    if (fromFS) BusManager::removeAll(); // can't safely manipulate busses directly in network callback
    uint32_t mem = 0;
    bool busesChanged = false;
    for (JsonObject elm : ins) {
      if (s >= WLED_MAX_BUSSES+WLED_MIN_VIRTUAL_BUSSES) break;
      uint8_t pins[BUSCONFIG_MAX_PINS];
      memset(pins, 255, sizeof(pins));
      JsonArray pinArr = elm["pin"];
      if (pinArr.size() == 0) continue;
      pins[0] = pinArr[0];
      uint8_t i = 0;
      for (int p : pinArr) {
        pins[i++] = p;
        if (i >= BUSCONFIG_MAX_PINS) break;
      }

      // uint16_t length = elm["len"] | 1;
      // uint8_t colorOrder = (int)elm[F("order")];
      // uint8_t skipFirst = elm[F("skip")];
      // uint16_t start = elm["start"] | 0;
      // if (length==0 || start + length > MAX_LEDS) continue; // zero length or we reached max. number of LEDs, just stop
      // uint8_t ledType = elm["type"] | TYPE_WS2812_RGB;
      // bool reversed = elm["rev"];
      // bool refresh = elm["ref"] | false;
      // uint16_t freqkHz = elm[F("freq")] | 0;  // will be in kHz for DotStar and Hz for PWM (not yet implemented fully)
      // ledType |= refresh << 7; // hack bit 7 to indicate strip requires off refresh
      // uint8_t AWmode = elm[F("rgbwm")] | autoWhiteMode;
      // if (fromFS) {
      //   BusConfig bc = BusConfig(ledType, pins, start, length, colorOrder, reversed, skipFirst, AWmode, freqkHz);
      //   mem += BusManager::memUsage(bc);
      //   if (mem <= MAX_LED_MEMORY) if (busses.add(bc) == -1) break;  // finalization will be done in WLED::beginStrip()
      // } else {
      //   if (tkr_iLight->busConfigs[s] != nullptr) delete tkr_iLight->busConfigs[s];
      //   tkr_iLight->busConfigs[s] = new mInterfaceLight::BusConfig(ledType, pins, start, length, colorOrder, reversed, skipFirst, AWmode);
      //   busesChanged = true;
      // }
      s++;
    }
    doInitBusses = busesChanged;
    // finalization done in beginStrip()
  }
  if (hw_led["rev"]) BusManager::getBus(0)->setReversed(true); //set 0.11 global reversed setting for first bus

  // read color order map configuration
  JsonArray hw_com = hw[F("com")];
  if (!hw_com.isNull()) {
    BusManager::getColorOrderMap().reserve(std::min(hw_com.size(), (size_t)WLED_MAX_COLOR_ORDER_MAPPINGS));
    for (JsonObject entry : hw_com) {
      uint16_t start = entry["start"] | 0;
      uint16_t len = entry["len"] | 0;
      uint8_t colorOrder = (int)entry[F("order")];
      if (!BusManager::getColorOrderMap().add(start, len, colorOrder)) break;
    }
  }

  CJSON(irEnabled, hw["ir"]["type"]);
  CJSON(irApplyToAllSelected, hw["ir"]["sel"]);

  JsonObject light = doc[F("light")];
  CJSON(briMultiplier, light[F("scale-bri")]);
  CJSON(paletteBlend, light[F("pal-mode")]);
  CJSON(autoSegments, light[F("aseg")]);

  CJSON(gammaCorrectVal, light["gc"]["val"]); // default 2.8
  float light_gc_bri = light["gc"]["bri"];
  float light_gc_col = light["gc"]["col"];

  JsonObject light_tr = light["tr"];
  CJSON(fadeTransition, light_tr["mode"]);
  int tdd = light_tr["dur"] | -1;
  // if (tdd >= 0) transitionDelay = transitionDelayDefault = tdd * 100;
  CJSON(paletteFade, light_tr["pal"]);
  CJSON(randomPaletteChangeTime, light_tr[F("rpc")]);

  JsonObject light_nl = light["nl"];
  CJSON(nightlightMode, light_nl["mode"]);
  byte prev = nightlightDelayMinsDefault;
  CJSON(nightlightDelayMinsDefault, light_nl["dur"]);
  if (nightlightDelayMinsDefault != prev) nightlightDelayMins = nightlightDelayMinsDefault;

  CJSON(nightlightTargetBri, light_nl[F("tbri")]);
  // CJSON(macroNl, light_nl["macro"]);

  JsonObject def = doc["def"];
  CJSON(bootPreset, def["ps"]);
  CJSON(turnOnAtBoot, def["on"]); // true
  // CJSON(tkr_iLight->_briRGB_Global, def["bri"]); // 128
  CJSON(briS, def["bri"]); // 128

  JsonObject interfaces = doc["if"];

  JsonObject if_sync = interfaces["sync"];
  CJSON(udpPort, if_sync[F("port0")]); // 21324
  CJSON(udpPort2, if_sync[F("port1")]); // 65506

  JsonObject if_sync_recv = if_sync["recv"];
  CJSON(receiveNotificationBrightness, if_sync_recv["bri"]);
  CJSON(receiveNotificationColor, if_sync_recv["col"]);
  CJSON(receiveNotificationEffects, if_sync_recv["fx"]);
  CJSON(receiveGroups, if_sync_recv["grp"]);
  CJSON(receiveSegmentOptions, if_sync_recv["seg"]);
  CJSON(receiveSegmentBounds, if_sync_recv["sb"]);
  //! following line might be a problem if called after boot
  receiveNotifications = (receiveNotificationBrightness || receiveNotificationColor || receiveNotificationEffects || receiveSegmentOptions);

  JsonObject if_sync_send = if_sync["send"];
  prev = notifyDirectDefault;
  CJSON(notifyDirectDefault, if_sync_send[F("dir")]);
  if (notifyDirectDefault != prev) notifyDirect = notifyDirectDefault;
  CJSON(notifyButton, if_sync_send["btn"]);
  CJSON(notifyAlexa, if_sync_send["va"]);
  CJSON(notifyHue, if_sync_send["hue"]);
  CJSON(notifyMacro, if_sync_send["macro"]);
  CJSON(syncGroups, if_sync_send["grp"]);
  if (if_sync_send[F("twice")]) udpNumRetries = 1; // import setting from 0.13 and earlier
  CJSON(udpNumRetries, if_sync_send["ret"]);

  JsonObject if_nodes = interfaces["nodes"];
  CJSON(nodeListEnabled, if_nodes[F("list")]);
  CJSON(nodeBroadcastEnabled, if_nodes[F("bcast")]);

  JsonObject if_live = interfaces["live"];
  CJSON(receiveDirect, if_live["en"]);
  CJSON(useMainSegmentOnly, if_live[F("mso")]);
  CJSON(e131Port, if_live["port"]); // 5568
  // if (e131Port == DDP_DEFAULT_PORT) e131Port = E131_DEFAULT_PORT; // prevent double DDP port allocation
  CJSON(e131Multicast, if_live[F("mc")]);

  JsonObject if_live_dmx = if_live[F("dmx")];
  CJSON(e131Universe, if_live_dmx[F("uni")]);
  CJSON(e131SkipOutOfSequence, if_live_dmx[F("seqskip")]);
  CJSON(DMXAddress, if_live_dmx[F("addr")]);
  if (!DMXAddress || DMXAddress > 510) DMXAddress = 1;
  CJSON(DMXSegmentSpacing, if_live_dmx[F("dss")]);
  if (DMXSegmentSpacing > 150) DMXSegmentSpacing = 0;
  // CJSON(e131Priority, if_live_dmx[F("e131prio")]);
  // if (e131Priority > 200) e131Priority = 200;
  CJSON(DMXMode, if_live_dmx["mode"]);

  tdd = if_live[F("timeout")] | -1;
  if (tdd >= 0) realtimeTimeoutMs = tdd * 100;
  CJSON(arlsForceMaxBri, if_live[F("maxbri")]);
  CJSON(arlsDisableGammaCorrection, if_live[F("no-gc")]); // false
  CJSON(arlsOffset, if_live[F("offset")]); // 0

  #ifdef ENABLE_FEATURE_LIGHTING__DMX
  JsonObject dmx = doc["dmx"];
  CJSON(DMXChannels, dmx[F("chan")]);
  CJSON(DMXGap,dmx[F("gap")]);
  CJSON(DMXStart, dmx["start"]);
  CJSON(DMXStartLED,dmx[F("start-led")]);

  JsonArray dmx_fixmap = dmx[F("fixmap")];
  for (int i = 0; i < dmx_fixmap.size(); i++) {
    if (i > 14) break;
    CJSON(DMXFixtureMap[i],dmx_fixmap[i]);
  }

  CJSON(e131ProxyUniverse, dmx[F("e131proxy")]);
  #endif

  DEBUG_PRINTLN(F("Starting usermod config."));
  JsonObject usermods_settings = doc["um"];
  if (!usermods_settings.isNull()) {
    // needsSave = !usermods.readFromConfig(usermods_settings);
  }

  if (fromFS) return needsSave;
  // if from /json/cfg
  doReboot = doc[F("rb")] | doReboot;
  if (doInitBusses) return false; // no save needed, will do after bus init in wled.cpp loop
  return (doc["sv"] | true);
}



void mAnimatorLight::serializeConfig(JsonObject root) {
  JsonArray rev = root.createNestedArray("rev");
  rev.add(1); //major settings revision
  rev.add(0); //minor settings revision

  // root[F("vid")] = VERSION;

  JsonObject id = root.createNestedObject("id");
  // id[F("mdns")] = cmDNS;
  id[F("name")] = serverDescription;
// #ifndef WLED_DISABLE_ALEXA
//   id[F("inv")] = alexaInvocationName;
// #endif
  id[F("sui")] = simplifiedUI;

  JsonObject nw = root.createNestedObject("nw");
// #ifndef WLED_DISABLE_ESPNOW
//   nw[F("espnow")] = enableESPNow;
//   JsonArray lrem = nw.createNestedArray(F("linked_remote"));
//   for (size_t i = 0; i < linked_remotes.size(); i++) {
//     lrem.add(linked_remotes[i].data());
//   }
// #endif

  JsonArray nw_ins = nw.createNestedArray("ins");
//   for (size_t n = 0; n < multiWiFi.size(); n++) {
//     JsonObject wifi = nw_ins.createNestedObject();
//     wifi[F("ssid")] = multiWiFi[n].clientSSID;
//     wifi[F("pskl")] = strlen(multiWiFi[n].clientPass);
//     char bssid[13];
//     fillMAC2Str(bssid, multiWiFi[n].bssid);
//     wifi[F("bssid")] = bssid;
//     JsonArray wifi_ip = wifi.createNestedArray("ip");
//     JsonArray wifi_gw = wifi.createNestedArray("gw");
//     JsonArray wifi_sn = wifi.createNestedArray("sn");
//     for (size_t i = 0; i < 4; i++) {
//       wifi_ip.add(multiWiFi[n].staticIP[i]);
//       wifi_gw.add(multiWiFi[n].staticGW[i]);
//       wifi_sn.add(multiWiFi[n].staticSN[i]);
//     }
// #ifdef WLED_ENABLE_WPA_ENTERPRISE
//     wifi[F("enc_type")] = multiWiFi[n].encryptionType;
//     if (multiWiFi[n].encryptionType == WIFI_ENCRYPTION_TYPE_ENTERPRISE) {
//       wifi[F("e_anon_ident")] = multiWiFi[n].enterpriseAnonIdentity;
//       wifi[F("e_ident")] = multiWiFi[n].enterpriseIdentity;
//     }
// #endif
//   }

  JsonArray dns = nw.createNestedArray(F("dns"));
  // for (size_t i = 0; i < 4; i++) {
  //   dns.add(dnsAddress[i]);
  // }

#ifndef ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING
  JsonObject ap = root.createNestedObject("ap");
  ap[F("ssid")] = apSSID;
  ap[F("pskl")] = strlen(apPass);
  ap[F("chan")] = apChannel;
  ap[F("hide")] = apHide;
  ap[F("behav")] = apBehavior;

  JsonArray ap_ip = ap.createNestedArray("ip");
  ap_ip.add(4);
  ap_ip.add(3);
  ap_ip.add(2);
  ap_ip.add(1);

  JsonObject wifi = root.createNestedObject(F("wifi"));
  wifi[F("sleep")] = !noWifiSleep;
//   wifi[F("phy")] = force802_3g;
// #ifdef ARDUINO_ARCH_ESP32
//   wifi[F("txpwr")] = txPower;
// #endif
#endif

#if defined(ARDUINO_ARCH_ESP32) && defined(WLED_USE_ETHERNET)
  JsonObject ethernet = root.createNestedObject("eth");
  ethernet["type"] = ethernetType;
  if (ethernetType != WLED_ETH_NONE && ethernetType < WLED_NUM_ETH_TYPES) {
    JsonArray pins = ethernet.createNestedArray("pin");
    for (unsigned p=0; p<WLED_ETH_RSVD_PINS_COUNT; p++) pins.add(esp32_nonconfigurable_ethernet_pins[p].pin);
    if (ethernetBoards[ethernetType].eth_power>=0)     pins.add(ethernetBoards[ethernetType].eth_power);
    if (ethernetBoards[ethernetType].eth_mdc>=0)       pins.add(ethernetBoards[ethernetType].eth_mdc);
    if (ethernetBoards[ethernetType].eth_mdio>=0)      pins.add(ethernetBoards[ethernetType].eth_mdio);
    switch (ethernetBoards[ethernetType].eth_clk_mode) {
      case ETH_CLOCK_GPIO0_IN:
      case ETH_CLOCK_GPIO0_OUT:
        pins.add(0);
        break;
      case ETH_CLOCK_GPIO16_OUT:
        pins.add(16);
        break;
      case ETH_CLOCK_GPIO17_OUT:
        pins.add(17);
        break;
    }
  }
#endif

  JsonObject hw = root.createNestedObject(F("hw"));

  JsonObject hw_led = hw.createNestedObject("led");
  hw_led[F("total")] = getLengthTotal(); //provided for compatibility on downgrade and per-output ABL
  hw_led[F("maxpwr")] = BusManager::ablMilliampsMax();
//  hw_led[F("ledma")] = 0; // no longer used
  hw_led["cct"] = correctWB;
  hw_led[F("cr")] = cctFromRgb;
  hw_led[F("ic")] = cctICused;
  hw_led[F("cb")] = Bus::getCCTBlend();
  hw_led["fps"] = getTargetFps();
  hw_led[F("rgbwm")] = Bus::getGlobalAWMode(); // global auto white mode override

  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  // 2D Matrix Settings
  if (isMatrix) {
    JsonObject matrix = hw_led.createNestedObject(F("matrix"));
    matrix[F("mpc")] = panel.size();
    JsonArray panels = matrix.createNestedArray(F("panels"));
    for (size_t i = 0; i < panel.size(); i++) {
      JsonObject pnl = panels.createNestedObject();
      pnl["b"] = panel[i].bottomStart;
      pnl["r"] = panel[i].rightStart;
      pnl["v"] = panel[i].vertical;
      pnl["s"] = panel[i].serpentine;
      pnl["x"] = panel[i].xOffset;
      pnl["y"] = panel[i].yOffset;
      pnl["h"] = panel[i].height;
      pnl["w"] = panel[i].width;
    }
  }
  #endif

  JsonArray hw_led_ins = hw_led.createNestedArray("ins");

  for (size_t s = 0; s < BusManager::getNumBusses(); s++) {
    DEBUG_PRINTF_P(PSTR("Cfg: Saving bus #%u\n"), s);
    const Bus *bus = BusManager::getBus(s);
    if (!bus) break;  // Memory corruption, iterator invalid
    DEBUG_PRINTF_P(PSTR("  (%d-%d, type:%d, CO:%d, rev:%d, skip:%d, AW:%d kHz:%d, mA:%d/%d)\n"),
      (int)bus->getStart(), (int)(bus->getStart()+bus->getLength()),
      (int)(bus->getType() & 0x7F),
      (int)bus->getColorOrder(),
      (int)bus->isReversed(),
      (int)bus->skippedLeds(),
      (int)bus->getAutoWhiteMode(),
      (int)bus->getFrequency(),
      (int)bus->getLEDCurrent(), (int)bus->getMaxCurrent()
    );
    JsonObject ins = hw_led_ins.createNestedObject();
    ins["start"] = bus->getStart();
    ins["len"]   = bus->getLength();
    JsonArray ins_pin = ins.createNestedArray("pin");
    uint8_t pins[BUSCONFIG_MAX_PINS];
    uint8_t nPins = bus->getPins(pins);
    for (int i = 0; i < nPins; i++) ins_pin.add(pins[i]);
#ifdef USE_MODULE_LIGHTS_HUB75
    Hub75Geometry g;
    if (bus->getHub75Geometry(g)) {
      ins["PanelWidth"] = g.width;
      ins["PanelHeight"] = g.height;
      ins["ChainLength"] = g.chainLength;
      ins["Rows"] = g.rows;
      ins["Cols"] = g.cols;
    }
#endif
    ins[F("order")]  = bus->getColorOrder();
    ins["rev"]       = bus->isReversed();
    ins[F("skip")]   = bus->skippedLeds();
    ins["type"]      = bus->getType() & 0x7F;
    ins["ref"]       = bus->isOffRefreshRequired();
    ins[F("rgbwm")]  = bus->getAutoWhiteMode();
    ins[F("freq")]   = bus->getFrequency();
    ins[F("maxpwr")] = bus->getMaxCurrent();
    ins[F("ledma")]  = bus->getLEDCurrent();
    ins[F("drv")]    = bus->getDriverType();
    ins[F("text")]   = bus->getCustomText();
  }

  JsonArray hw_com = hw.createNestedArray(F("com"));
  const ColorOrderMap& com = BusManager::getColorOrderMap();
  for (size_t s = 0; s < com.count(); s++) {
    const ColorOrderMapEntry *entry = com.get(s);
    if (!entry || !entry->len) break;
    JsonObject co = hw_com.createNestedObject();
    co["start"] = entry->start;
    co["len"] = entry->len;
    co[F("order")] = entry->colorOrder;
  }

  // button(s)
  JsonObject hw_btn = hw.createNestedObject("btn");
  hw_btn["max"] = WLED_MAX_BUTTONS; // just information about max number of buttons (not actually used)
  hw_btn[F("pull")] = !disablePullUp;
  JsonArray hw_btn_ins = hw_btn.createNestedArray("ins");

  // // configuration for all buttons
  // for (const auto &button : buttons) {
  //   JsonObject hw_btn_ins_0 = hw_btn_ins.createNestedObject();
  //   hw_btn_ins_0["type"] = button.type;
  //   JsonArray hw_btn_ins_0_pin = hw_btn_ins_0.createNestedArray("pin");
  //   hw_btn_ins_0_pin.add(button.pin);
  //   JsonArray hw_btn_ins_0_macros = hw_btn_ins_0.createNestedArray("macros");
  //   hw_btn_ins_0_macros.add(button.macroButton);
  //   hw_btn_ins_0_macros.add(button.macroLongPress);
  //   hw_btn_ins_0_macros.add(button.macroDoublePress);
  // }

  hw_btn[F("tt")] = touchThreshold;
  hw_btn["mqtt"] = buttonPublishMqtt;

  JsonObject hw_ir = hw.createNestedObject("ir");
  #ifndef WLED_DISABLE_INFRARED
  // hw_ir["pin"] = irPin;
  hw_ir["type"] = irEnabled;  // the byte 'irEnabled' does contain the IR-Remote Type ( 0=disabled )
  #endif
  hw_ir["sel"] = irApplyToAllSelected;

  JsonObject hw_relay = hw.createNestedObject(F("relay"));
  // hw_relay["pin"] = rlyPin;
  // hw_relay["rev"] = !rlyMde;
  // hw_relay[F("odrain")] = rlyOpenDrain;

  // hw[F("baud")] = serialBaud;

  JsonObject hw_if = hw.createNestedObject(F("if"));
  JsonArray hw_if_i2c = hw_if.createNestedArray("i2c-pin");
  // hw_if_i2c.add(i2c_sda);
  // hw_if_i2c.add(i2c_scl);
  JsonArray hw_if_spi = hw_if.createNestedArray("spi-pin");
  // hw_if_spi.add(spi_mosi);
  // hw_if_spi.add(spi_sclk);
  // hw_if_spi.add(spi_miso);

  //JsonObject hw_status = hw.createNestedObject("status");
  //hw_status["pin"] = -1;

  JsonObject light = root.createNestedObject(F("light"));
  light[F("scale-bri")] = briMultiplier;
  light[F("pal-mode")] = paletteBlend;
  light[F("aseg")] = autoSegments;

  JsonObject light_gc = light.createNestedObject("gc");
  light_gc["bri"] = (gammaCorrectBri) ? gammaCorrectVal : 1.0f;  // keep compatibility
  light_gc["col"] = (gammaCorrectCol) ? gammaCorrectVal : 1.0f;  // keep compatibility
  light_gc["val"] = gammaCorrectVal;

  JsonObject light_tr = light.createNestedObject("tr");
  light_tr["dur"] = transitionDelayDefault / 100;
  light_tr[F("rpc")] = randomPaletteChangeTime;
  // light_tr[F("hrp")] = useHarmonicRandomPalette;

  JsonObject light_nl = light.createNestedObject("nl");
  light_nl["mode"] = nightlightMode;
  light_nl["dur"] = nightlightDelayMinsDefault;
  light_nl[F("tbri")] = nightlightTargetBri;
  // light_nl["macro"] = macroNl;

  JsonObject def = root.createNestedObject("def");
  def["ps"] = bootPreset;
  def["on"] = turnOnAtBoot;
  def["bri"] = briS;

  JsonObject interfaces = root.createNestedObject("if");

  JsonObject if_sync = interfaces.createNestedObject("sync");
  if_sync[F("port0")] = udpPort;
  if_sync[F("port1")] = udpPort2;

// #ifndef WLED_DISABLE_ESPNOW
//   if_sync[F("espnow")] = useESPNowSync;
// #endif

  JsonObject if_sync_recv = if_sync.createNestedObject(F("recv"));
  if_sync_recv["bri"] = receiveNotificationBrightness;
  if_sync_recv["col"] = receiveNotificationColor;
  if_sync_recv["fx"]  = receiveNotificationEffects;
  // if_sync_recv["pal"] = receiveNotificationPalette;
  if_sync_recv["grp"] = receiveGroups;
  if_sync_recv["seg"] = receiveSegmentOptions;
  if_sync_recv["sb"]  = receiveSegmentBounds;

  JsonObject if_sync_send = if_sync.createNestedObject(F("send"));
  // if_sync_send["en"] = sendNotifications;
  if_sync_send[F("dir")] = notifyDirect;
  if_sync_send["btn"] = notifyButton;
  if_sync_send["va"] = notifyAlexa;
  if_sync_send["hue"] = notifyHue;
  if_sync_send["grp"] = syncGroups;
  if_sync_send["ret"] = udpNumRetries;

  JsonObject if_nodes = interfaces.createNestedObject("nodes");
  if_nodes[F("list")] = nodeListEnabled;
  if_nodes[F("bcast")] = nodeBroadcastEnabled;

  JsonObject if_live = interfaces.createNestedObject("live");
  if_live["en"] = receiveDirect; // UDP/Hyperion realtime
  if_live[F("mso")] = useMainSegmentOnly;
  if_live[F("rlm")] = realtimeRespectLedMaps;
  if_live["port"] = e131Port;
  if_live[F("mc")] = e131Multicast;

  JsonObject if_live_dmx = if_live.createNestedObject("dmx");
  if_live_dmx[F("uni")] = e131Universe;
  if_live_dmx[F("seqskip")] = e131SkipOutOfSequence;
  // if_live_dmx[F("e131prio")] = e131Priority;
  if_live_dmx[F("addr")] = DMXAddress;
  if_live_dmx[F("dss")] = DMXSegmentSpacing;
  if_live_dmx["mode"] = DMXMode;
  #ifdef WLED_ENABLE_DMX_INPUT
    if_live_dmx[F("inputRxPin")] = dmxInputTransmitPin;
    if_live_dmx[F("inputTxPin")] = dmxInputReceivePin;
    if_live_dmx[F("inputEnablePin")] = dmxInputEnablePin;
    if_live_dmx[F("dmxInputPort")] = dmxInputPort;
  #endif

  if_live[F("timeout")] = realtimeTimeoutMs / 100;
  if_live[F("maxbri")] = arlsForceMaxBri;
  if_live[F("no-gc")] = arlsDisableGammaCorrection;
  if_live[F("offset")] = arlsOffset;

#ifndef WLED_DISABLE_ALEXA
  JsonObject if_va = interfaces.createNestedObject("va");
  // if_va[F("alexa")] = alexaEnabled;

  JsonArray if_va_macros = if_va.createNestedArray("macros");
  // if_va_macros.add(macroAlexaOn);
  // if_va_macros.add(macroAlexaOff);

  // if_va["p"] = alexaNumPresets;
#endif

// #ifndef WLED_DISABLE_MQTT
//   JsonObject if_mqtt = interfaces.createNestedObject("mqtt");
//   if_mqtt["en"] = mqttEnabled;
//   if_mqtt[F("broker")] = mqttServer;
//   if_mqtt["port"] = mqttPort;
//   if_mqtt[F("user")] = mqttUser;
//   if_mqtt[F("pskl")] = strlen(mqttPass);
//   if_mqtt[F("cid")] = mqttClientID;
//   if_mqtt[F("rtn")] = retainMqttMsg;

//   JsonObject if_mqtt_topics = if_mqtt.createNestedObject(F("topics"));
//   if_mqtt_topics[F("device")] = mqttDeviceTopic;
//   if_mqtt_topics[F("group")] = mqttGroupTopic;
// #endif

#ifndef WLED_DISABLE_HUESYNC
  JsonObject if_hue = interfaces.createNestedObject("hue");
  // if_hue["en"] = huePollingEnabled;
  // if_hue["id"] = huePollLightId;
  // if_hue[F("iv")] = huePollIntervalMs / 100;

  JsonObject if_hue_recv = if_hue.createNestedObject(F("recv"));
  // if_hue_recv["on"] = hueApplyOnOff;
  // if_hue_recv["bri"] = hueApplyBri;
  // if_hue_recv["col"] = hueApplyColor;

  JsonArray if_hue_ip = if_hue.createNestedArray("ip");
  // for (unsigned i = 0; i < 4; i++) {
  //   if_hue_ip.add(hueIP[i]);
  // }
#endif

#ifndef ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING
  JsonObject if_ntp = interfaces.createNestedObject("ntp");
  // if_ntp["en"] = ntpEnabled;
  if_ntp[F("host")] = ntpServerName;
  // if_ntp[F("tz")] = currentTimezone;
  // if_ntp[F("offset")] = utcOffsetSecs;
  if_ntp[F("ampm")] = useAMPM;
  if_ntp[F("ln")] = longitude;
  if_ntp[F("lt")] = latitude;
  #endif

  JsonObject ol = root.createNestedObject("ol");
  // ol[F("clock")] = overlayCurrent;
  ol[F("cntdwn")] = countdownMode;

  // ol["min"] = overlayMin;
  // ol[F("max")] = overlayMax;
  // ol[F("o12pix")] = analogClock12pixel;
  // ol[F("o5m")] = analogClock5MinuteMarks;
  // ol[F("osec")] = analogClockSecondsTrail;
  // ol[F("osb")] = analogClockSolidBlack;

  JsonObject timers = root.createNestedObject(F("timers"));

  JsonObject cntdwn = timers.createNestedObject(F("cntdwn"));
  JsonArray goal = cntdwn.createNestedArray(F("goal"));
  goal.add(countdownYear); goal.add(countdownMonth); goal.add(countdownDay);
  goal.add(countdownHour); goal.add(countdownMin); goal.add(countdownSec);
  // cntdwn["macro"] = macroCountdown;

  JsonArray timers_ins = timers.createNestedArray("ins");
  // for (size_t i = 0; i < ::timers.size(); i++) {
  //   const Timer& t = ::timers[i];
  //   if (t.preset == 0 && t.hour == 0 && t.minute == 0) continue;
  //   JsonObject ti = timers_ins.createNestedObject();
  //   ti[F("en")] = t.isEnabled() ? 1 : 0;
  //   ti[F("hour")] = t.hour;
  //   ti[F("min")] = t.minute;
  //   ti[F("macro")] = t.preset;
  //   ti[F("dow")] = t.weekdays >> 1;
  //   JsonObject start = ti.createNestedObject(F("start"));
  //   start[F("mon")] = t.monthStart;
  //   start[F("day")] = t.dayStart;
  //   JsonObject end = ti.createNestedObject(F("end"));
  //   end[F("mon")] = t.monthEnd;
  //   end[F("day")] = t.dayEnd;
  // }

  JsonObject ota = root.createNestedObject("ota");
  ota[F("lock")] = otaLock;
  ota[F("lock-wifi")] = wifiLock;
  
  #ifndef ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING
  ota[F("pskl")] = strlen(otaPass);
  #endif
  // #ifndef WLED_DISABLE_OTA
  // ota[F("aota")] = aOtaEnabled;
  // #endif
  // ota[F("same-subnet")] = otaSameSubnet;

  #ifdef WLED_ENABLE_DMX
  JsonObject dmx = root.createNestedObject("dmx");
  dmx[F("chan")] = DMXChannels;
  dmx[F("gap")] = DMXGap;
  dmx["start"] = DMXStart;
  dmx[F("start-led")] = DMXStartLED;

  JsonArray dmx_fixmap = dmx.createNestedArray(F("fixmap"));
  for (unsigned i = 0; i < 15; i++) {
    dmx_fixmap.add(DMXFixtureMap[i]);
  }

  dmx[F("e131proxy")] = e131ProxyUniverse;
  #endif

  JsonObject usermods_settings = root.createNestedObject("um");
  // UsermodManager::addToConfig(usermods_settings);
}




//macro to convert F to const
#define SET_F(x)  (const char*)F(x)

bool mAnimatorLight::oappend(const char* txt)
{
  uint16_t len = strlen(txt);
  if (olen + len >= SETTINGS_STACK_BUF_SIZE)
    return false;        // buffer full
  strcpy(obuf + olen, txt);
  olen += len;
  return true;
}


bool mAnimatorLight::oappendi(int i)
{
  char s[11];
  sprintf(s, "%d", i);
  return oappend(s);
}


//append a string setting to buffer
void mAnimatorLight::sappends(char stype, const char* key, char* val)
{
  switch(stype)
  {
    case 's': {//string (we can interpret val as char*)
      String buf = val;
      //convert "%" to "%%" to make EspAsyncWebServer happy
      //buf.replace("%","%%");
      oappend("d.Sf.");
      oappend(key);
      oappend(".value=\"");
      oappend(buf.c_str());
      oappend("\";");
      break;}
    case 'm': //message
      oappend(SET_F("d.getElementsByClassName"));
      oappend(key);
      oappend(SET_F(".innerHTML=\""));
      oappend(val);
      oappend("\";");
      break;
  }
}

//append a numeric setting to string buffer
void mAnimatorLight::sappend(char stype, const char* key, int val)
{
  char ds[] = "d.Sf.";

  switch(stype)
  {
    case 'c': //checkbox
      oappend(ds);
      oappend(key);
      oappend(".checked=");
      oappendi(val);
      oappend(";");
      break;
    case 'v': //numeric
      oappend(ds);
      oappend(key);
      oappend(".value=");
      oappendi(val);
      oappend(";");
      break;
    case 'i': //selectedIndex
      oappend(ds);
      oappend(key);
      oappend(SET_F(".selectedIndex="));
      oappendi(val);
      oappend(";");
      break;
  }
}


/*
 * JSON API (De)serialization
 */
namespace {
  typedef struct {
    uint32_t colors[NUM_COLORS];
    uint16_t start;
    uint16_t stop;
    uint16_t offset;
    uint16_t grouping;
    uint16_t spacing;
    uint16_t startY;
    uint16_t stopY;
    uint16_t options;
    uint8_t  mode;
    uint8_t  palette;
    uint8_t  opacity;
    uint8_t  speed;
    uint8_t  intensity;
    uint8_t  custom1;
    uint8_t  custom2;
    uint8_t  custom3;
    bool     check1;
    bool     check2;
    bool     check3;
  } SegmentCopy;

  uint8_t differs(const mAnimatorLight::Segment& b, const SegmentCopy& a) {
    uint8_t d = 0;
    if (a.start != b.start)         d |= SEG_DIFFERS_BOUNDS;
    if (a.stop != b.stop)           d |= SEG_DIFFERS_BOUNDS;
    if (a.offset != b.offset)       d |= SEG_DIFFERS_GSO;
    if (a.grouping != b.grouping)   d |= SEG_DIFFERS_GSO;
    if (a.spacing != b.spacing)     d |= SEG_DIFFERS_GSO;
    if (a.opacity != b.opacity)     d |= SEG_DIFFERS_BRI;
    if (a.mode != b.effect_id)           d |= SEG_DIFFERS_FX;
    if (a.speed != b.speed)         d |= SEG_DIFFERS_FX;
    if (a.intensity != b.intensity) d |= SEG_DIFFERS_FX;
    if (a.palette != b.palette)     d |= SEG_DIFFERS_FX;
    if (a.custom1 != b.custom1)     d |= SEG_DIFFERS_FX;
    if (a.custom2 != b.custom2)     d |= SEG_DIFFERS_FX;
    if (a.custom3 != b.custom3)     d |= SEG_DIFFERS_FX;
    if (a.check1 != b.check1)       d |= SEG_DIFFERS_FX;
    if (a.check2 != b.check2)       d |= SEG_DIFFERS_FX;
    if (a.check3 != b.check3)       d |= SEG_DIFFERS_FX;
    if (a.startY != b.startY)       d |= SEG_DIFFERS_BOUNDS;
    if (a.stopY != b.stopY)         d |= SEG_DIFFERS_BOUNDS;

    //bit pattern: (msb first)
    // set:2, sound:2, mapping:3, transposed, mirrorY, reverseY, [reset,] paused, mirrored, on, reverse, [selected]
    if ((a.options & 0b1111111111011110U) != (b.options & 0b1111111111011110U)) d |= SEG_DIFFERS_OPT;
    if ((a.options & 0x0001U) != (b.options & 0x0001U))                         d |= SEG_DIFFERS_SEL;
    for (unsigned i = 0; i < NUM_COLORS; i++) if (a.colors[i] != b.segcol[i].colour)   d |= SEG_DIFFERS_COL;

    return d;
  }
}


bool mAnimatorLight::deserializeSegment(JsonObject elem, byte it, uint16_t presetId)
{

  // ALOG_INF(PSTR("================deserializeSegment"));

  byte id = elem["id"] | it;
  if (id >= getMaxSegments())
  {
    ALOG_INF(PSTR("deserializeSegment id >= getMaxSegments()"));
    return false;
  }

  bool newSeg = false;
  int stop = elem["stop"] | -1;

  // if using vectors use this code to append segment
  if (id >= getSegmentsNum()) {
    if (stop <= 0) return false; // ignore empty/inactive segments
    ALOG_HGL(PSTR("DESTROYING SEGMENT, BAD %d %d"), id, getSegmentsNum());
    appendSegment(0, getLengthTotal());
    id = getSegmentsNum()-1; // segments are added at the end of list
  }

  Segment& seg = getSegment(id);
  if (newSeg && presetId == 0) {
    seg.segcol[0].colour = DEFAULT_COLOR; // set color of newly created segment to warm orange as an indicator to the user
  }
  // we do not want to make segment copy as it may use a lot of RAM (effect data and pixel buffer)
  // so we will create a copy of segment options and compare it with original segment when done processing
  SegmentCopy prev = {
    {seg.segcol[0].colour, seg.segcol[1].colour, seg.segcol[2].colour},
    seg.start,
    seg.stop,
    seg.offset,
    seg.grouping,
    seg.spacing,
    seg.startY,
    seg.stopY,
    seg.options,
    seg.effect_id,
    seg.palette,
    seg.opacity,
    seg.speed,
    seg.intensity,
    seg.custom1,
    seg.custom2,
    seg.custom3,
    seg.check1,
    seg.check2,
    seg.check3
  };

  uint16_t start = elem["start"] | seg.start;
  if (stop < 0) {
    uint16_t len = elem["len"];
    stop = (len > 0) ? start + len : seg.stop;
  }

  // 2D segments
  uint16_t startY = elem["startY"] | seg.startY;
  uint16_t stopY = elem["stopY"] | seg.stopY;

  //repeat, multiplies segment until all LEDs are used, or max segments reached
  bool repeat = elem["rpt"] | false;
  if (repeat && stop>0) {
    elem.remove("id");  // remove for recursive call
    elem.remove("rpt"); // remove for recursive call
    elem.remove("n");   // remove for recursive call
    uint16_t len = stop - start;
    for (size_t i=id+1; i<getMaxSegments(); i++) {
      start = start + len;
      if (start >= getLengthTotal()) break;
      //TODO: add support for 2D
      elem["start"] = start;
      elem["stop"]  = start + len;
      elem["rev"]   = !elem["rev"]; // alternate reverse on even/odd segments
      DEBUG_LINE_HERE;
      deserializeSegment(elem, i, presetId); // recursive call with new id
    }
    return true;
  }

  if (elem["n"]) {
    // name field exists
    if (seg.name) { //clear old name
      delete[] seg.name;
      seg.name = nullptr;
    }

    const char * name = elem["n"].as<const char*>();
    size_t len = 0;
    if (name != nullptr) len = strlen(name);
    if (len > 0) {
      if (len > WLED_MAX_SEGNAME_LEN) len = WLED_MAX_SEGNAME_LEN;
      seg.name = new char[len+1];
      if (seg.name) strlcpy(seg.name, name, WLED_MAX_SEGNAME_LEN+1);
    } else {
      // but is empty (already deleted above)
      elem.remove("n");
    }
  } else if (start != seg.start || stop != seg.stop) {
    // clearing or setting segment without name field
    if (seg.name) {
      delete[] seg.name;
      seg.name = nullptr;
    }
  }

  uint16_t grp = elem["grp"] | seg.grouping;
  uint16_t spc = elem[F("spc")] | seg.spacing;
  uint16_t of  = seg.offset;
  uint8_t  soundSim = elem["si"] | seg.soundSim;
  uint8_t  map1D2D  = elem["m12"] | seg.map1D2D;

  if ((spc>0 && spc!=seg.spacing) || seg.map1D2D!=map1D2D) seg.fill(BLACK); // clear spacing gaps

  seg.map1D2D  = constrain(map1D2D, 0, 7);
  seg.soundSim = constrain(soundSim, 0, 1);

  uint8_t set = elem[F("set")] | 0;//seg.set;   // unknown, phase into newer WLED UI
  // seg.set = constrain(set, 0, 3);

  uint16_t len = 1;
  if (stop > start) len = stop - start;
  int offset = elem[F("of")] | INT32_MAX;
  if (offset != INT32_MAX) {
    int offsetAbs = abs(offset);
    if (offsetAbs > len - 1) offsetAbs %= len;
    if (offset < 0) offsetAbs = len - offsetAbs;
    of = offsetAbs;
  }
  if (stop > start && of > len -1) of = len -1;
  seg.setUp(start, stop, grp, spc, of, startY, stopY);

  if (seg.reset && seg.stop == 0) return true; // segment was deleted & is marked for reset, no need to change anything else

  byte segbri = seg.opacity;
  if (getVal(elem["bri"], segbri)) {
    ALOG_INF(PSTR("getVal(elem[\"bri\"], &segbri) %d"), segbri);
    if (segbri > 0) seg.setOpacity(segbri);
    // seg.setOption(SEG_OPTION_ON, segbri); // use transition
    // ALOG_INF(PSTR("USing the opacity as RGB, but need to decide where to use later"));
    // seg.setBrightnessRGB(segbri);
    // seg.setBrightnessCCT(segbri);
  }

  // if (getVal(elem["cBri"], &seg._brightness_rgb)) {
  //   ALOG_INF(PSTR("getVal(elem[\"cBri\"], &seg._brightness_rgb) %d"), seg._brightness_rgb);
  //   // if (segbri > 0) seg.setOpacity(segbri);
  //   // seg.setOption(SEG_OPTION_ON, segbri); // use transition
  // }
  // if (getVal(elem["wBri"], &seg._brightness_cct)) {
  //   ALOG_INF(PSTR("getVal(elem[\"wBri\"], &seg._brightness_cct) %d"), seg._brightness_cct);
  //   // if (segbri > 0) seg.setOpacity(segbri);
  //   // seg.setOption(SEG_OPTION_ON, segbri); // use transition
  // }


  bool on = elem["on"] | seg.on;
  if (elem["on"].is<const char*>() && elem["on"].as<const char*>()[0] == 't') on = !on;
  seg.setOption(SEG_OPTION_ON, on); // use transition
  bool frz = elem["frz"] | seg.freeze;
  if (elem["frz"].is<const char*>() && elem["frz"].as<const char*>()[0] == 't') frz = !seg.freeze;
  seg.freeze = frz;


  // seg.setBrightnessRGB(elem["rgbbri"] | seg._brightness_rgb);
  // seg.setBrightnessCCT(elem["cctbri"] | seg._brightness_cct);

  seg.live_palette.intensity  = elem["palix"] | seg.live_palette.intensity;

  seg.setCCT(elem["cct"] | seg.cct_slider);

  JsonArray colarr = elem["col"];
  if (!colarr.isNull())
  {

    // ALOG_INF(PSTR(DEBUG_INSERT_PAGE_BREAK "JsonArray colarr"));

    if (seg.getLightCapabilities() & 3) {
      // segment has RGB or White
      for (size_t i = 0; i < 5; i++)
      {
        int rgbw[] = {0,0,0,0};
        bool colValid = false;
        JsonArray colX = colarr[i];
        if (colX.isNull()) {
          byte brgbw[] = {0,0,0,0};
          const char* hexCol = colarr[i];
          if (hexCol == nullptr) { //Kelvin color temperature (or invalid), e.g 2400
            int kelvin = colarr[i] | -1;
            if (kelvin <  0) continue;
            if (kelvin == 0)
            {
              // ALOG_INF(PSTR("seg.setColor(i, 0); %d"), i);
              seg.setColor(i, 0);
            }
            if (kelvin >  0) colorKtoRGB(kelvin, brgbw);
            colValid = true;
          } else { //HEX string, e.g. "FFAA00"
            colValid = colorFromHexString(brgbw, hexCol);
          }
          for (size_t c = 0; c < 4; c++) rgbw[c] = brgbw[c];
        } else { //Array of ints (RGB or RGBW color), e.g. [255,160,0]
          byte sz = colX.size();
          if (sz == 0) continue; //do nothing on empty array

          copyArray(colX, rgbw, 4);
          colValid = true;
        }

        if (!colValid) continue;

        // ALOG_INF(PSTR("seg.setColor(%d, RGBW32(rgbw[%d],rgbw[%d],rgbw[%d],rgbw[%d]));"),i, rgbw[0], rgbw[1], rgbw[2], rgbw[3]);
    
        seg.setColor(i, RGBW32(rgbw[0],rgbw[1],rgbw[2],rgbw[3]));
        if (seg.animation_mode_id == 0) force_update(); //instant refresh
      }
    } else {
      // non RGB & non White segment (usually On/Off bus)
      seg.setColor(0, ULTRAWHITE);
      seg.setColor(1, BLACK);
    }
  }

  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  bool reverse  = seg.reverse;
  bool mirror   = seg.mirror;
  #endif
  seg.selected  = elem["sel"] | seg.selected;
  seg.reverse   = elem["rev"] | seg.reverse;
  seg.mirror    = elem["mi"]  | seg.mirror;
  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  bool reverse_y = seg.reverse_y;
  bool mirror_y  = seg.mirror_y;
  seg.reverse_y  = elem["rY"]  | seg.reverse_y;
  seg.mirror_y   = elem["mY"]  | seg.mirror_y;
  seg.transpose  = elem[F("tp")] | seg.transpose;
  if (seg.is2D() && seg.map1D2D == M12_pArc && (reverse != seg.reverse || reverse_y != seg.reverse_y || mirror != seg.mirror || mirror_y != seg.mirror_y)) seg.fill(BLACK); // clear entire segment (in case of Arc 1D to 2D expansion)
  #endif

  uint16_t fx = seg.effect_id;

  /**
   * @brief Adding support for JSON to be specified by its name, not just ID. 
   * Useful for manual, it may be better for auto saving inside too to prevent errors when building different levels of effects   * 
   */
  if(elem["fx"].is<const char*>())
  {
    ALOG_INF(PSTR("elem[\"fx\"].is<const char*>() == STRING"));
    const char* fxName = elem["fx"];
    ALOG_INF(PSTR("fxName %s"), fxName);


    int16_t tmp_id = -1;
    if((tmp_id=GetFlasherFunctionIDbyName(fxName))>=0)
    {
      CommandSet_Flasher_FunctionID(tmp_id, id);
    }



  }else
  {
    // ALOG_INF(PSTR("elem[\"fx\"].is<const char*>() == NUMBER"));
    if (getVal(elem["fx"], fx, uint16_t(0), getEffectIdLimit()) && GetEffectIndexByID(fx) >= 0) { //load effect ('r' random, '~' inc/dec, 0-255 exact value)
      // ALOG_INF(PSTR("getVal(elem[\"fx\"], &fx, 0, getModeCount()) %d"), fx);      
      #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
      if (!presetId && currentPlaylist>=0) unloadPlaylist(); // applying a preset unloads the playlist, may be needed here too?
      #endif
      // if (fx != seg.animation_mode_id)
      DEBUG_LINE_HERE; 

      // Segment& seg = SEGMENT_I(segment_index);
ALOG_INF(PSTR("CommandSet effect seg=%p stored=%p index=%u"), &seg, &segments[0], 0);
// seg.setEffect(value, true);


      seg.setEffect(fx, elem[F("fxdef")]); // elem[F("fxdef") effect default, if set, load in defined defaults
    }
  }







  //getVal also supports inc/decrementing and random
  getVal(elem["sx"], seg.speed);
  getVal(elem["ix"], seg.intensity);

  // uint8_t transition_slider_time = 0;
  // getVal(elem["tt"], &transition_slider_time);
  // Map scale into internal rate
  
  // uint8_t transition_slider_rate = 0;
  // getVal(elem["tr"], &transition_slider_rate);
  // Map scale into internal rate
  if (elem["ep"].is<int>()) {
    seg.cycle_time__rate_ms = elem["ep"];//map(transition_slider_rate, 0,255, 0,10000);
    ALOG_INF(PSTR("cycle_time__rate_ms = %d"), seg.cycle_time__rate_ms);
  }

  /**
   * @brief I see the issue right now, is load default is not actually pushing through ep, as its not the command sent. I need to print out the conversion from load default into effect defaults at end of string
   * 
   */

  // getVal(elem["tr"], &seg.cycle_time__rate_ms);

  uint8_t pal = seg.palette_id;
  // if (seg.getLightCapabilities() & 1) {  // ignore palette for White and On/Off segments 
  //   ALOG_INF(PSTR("getVal(elem[\"pal\"], &pal)"));


  // ALOG_HGL(PSTR("elem[\"pal\"].is<const char*>() %d"), elem["pal"].is<const char*>());

  if(elem["pal"].is<const char*>())
  {
    const char* palName = elem["pal"];
    int16_t tmp_id = -1;
    if((tmp_id=GetPaletteIDbyName((char*)palName))>=0){
      ALOG_INF(PSTR("tmp_id=%d"),tmp_id);
      CommandSet_PaletteID(tmp_id, id);
    }
  }else{
    if (getVal(elem["pal"], pal)) seg.setPalette(pal);
  }

  if(elem["pal2"].is<const char*>())
  {
    const char* palName = elem["pal2"];
    int16_t tmp_id = -1;
    if((tmp_id=GetPaletteIDbyName((char*)palName))>=0){
      ALOG_INF(PSTR("tmp_id=%d"),tmp_id);
      // CommandSet_PaletteID(tmp_id, id);
      seg.palette2_id = tmp_id;
    }
  }else{
    if (getVal(elem["pal2"], pal))
      seg.palette2_id = pal;
      //  seg.setPalette(pal);
      ALOG_INF(PSTR("palette2_id=%d"),seg.palette2_id);
  }



  // }

  getVal(elem["c1"], seg.custom1);
  getVal(elem["c2"], seg.custom2);
  uint8_t cust3 = seg.custom3;
  getVal(elem["c3"], cust3); // we can't pass reference to bifield
  seg.custom3 = constrain(cust3, 0, 31);

  seg.cycle_time__rate_ms = elem["ep"] | seg.cycle_time__rate_ms;

  ALOG_INF(PSTR("seg.cycle_time__rate_ms %d"),seg.cycle_time__rate_ms);


  seg.params_user[0] = elem["v0"] | 0;
  seg.params_user[1] = elem["v1"] | 0;
  seg.params_user[2] = elem["v2"] | 0;
  seg.params_user[3] = elem["v3"] | 0;





  seg.check1 = elem["o1"] | seg.check1;
  seg.check2 = elem["o2"] | seg.check2;
  seg.check3 = elem["o3"] | seg.check3;
  
  ALOG_INF(PSTR("o1 %d"), seg.check1);

  

  getVal(elem["dec"], seg.decimate);


  JsonArray iarr = elem[F("i")]; //set individual LEDs
  if (!iarr.isNull()) {
    uint8_t oldMap1D2D = seg.map1D2D;
    seg.map1D2D = M12_Pixels; // no mapping

    // set brightness immediately and disable transition
    // transitionDelayTemp = 0;
    jsonTransitionOnce = true;

    // freeze and init to black
    if (!seg.freeze) {
      seg.freeze = true;
      seg.fill(BLACK);
    }

    uint16_t start = 0, stop = 0;
    byte set = 0; //0 nothing set, 1 start set, 2 range set

    for (size_t i = 0; i < iarr.size(); i++) {
      if(iarr[i].is<JsonInteger>()) {
        if (!set) {
          start = abs(iarr[i].as<int>());
          set++;
        } else {
          stop = abs(iarr[i].as<int>());
          set++;
        }
      } else { //color
        uint8_t rgbw[] = {0,0,0,0};
        JsonArray icol = iarr[i];
        if (!icol.isNull()) { //array, e.g. [255,0,0]
          byte sz = icol.size();
          if (sz > 0 && sz < 5) copyArray(icol, rgbw);
        } else { //hex string, e.g. "FF0000"
          byte brgbw[] = {0,0,0,0};
          const char* hexCol = iarr[i];
          if (colorFromHexString(brgbw, hexCol)) {
            for (size_t c = 0; c < 4; c++) rgbw[c] = brgbw[c];
          }
        }

        if (set < 2 || stop <= start) stop = start + 1;
        uint32_t c = gamma32(RGBW32(rgbw[0], rgbw[1], rgbw[2], rgbw[3]));
        while (start < stop) seg.setPixelColor(start++, c);
        set = 0;
      }
    }
    seg.map1D2D = oldMap1D2D; // restore mapping
    force_update(); // force segment update
  }

  
  // send UDP/WS if segment options changed (except selection; will also deselect current preset)
  // if (seg.differs(prev) & 0x7F) stateChanged = true;

  
  // send UDP/WS if segment options changed (except selection; will also deselect current preset)
  if (differs(seg, prev) & ~SEG_DIFFERS_SEL) stateChanged = true;

  return true;
}
          

#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__CORE


#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

constexpr uint8_t VIRTUALVIEW_PROTOCOL_MARKER  = 'P';
constexpr uint8_t VIRTUALVIEW_PROTOCOL_VERSION = 1;

constexpr uint8_t VIRTUALVIEW_MODE_SEGMENTS = 0;
constexpr uint8_t VIRTUALVIEW_MODE_BUSES    = 1;

constexpr uint8_t VIRTUALVIEW_FLAG_2D       = 0x01;
constexpr uint8_t VIRTUALVIEW_FLAG_REVERSED = 0x02;
constexpr uint8_t VIRTUALVIEW_FLAG_LAST     = 0x04;

constexpr size_t VIRTUALVIEW_HEADER_SIZE = 25;

#ifdef ESP8266
constexpr uint16_t VIRTUALVIEW_PIXELS_PER_PACKET = 300;
#else
constexpr uint16_t VIRTUALVIEW_PIXELS_PER_PACKET = 1000;
#endif


#ifndef ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS
#define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 100
#endif
constexpr uint32_t VIRTUALVIEW_INTERVAL_MS = ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS;


struct VirtualViewState
{
  uint32_t client_id   = 0;
  uint32_t last_send   = 0;
  uint32_t block_offset = 0;
  uint8_t mode         = VIRTUALVIEW_MODE_SEGMENTS;
  uint8_t block_id     = 0;
};

static VirtualViewState virtual_view;

#endif
#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

static inline void VirtualView_WriteU16(uint8_t* output, uint16_t value)
{
  output[0] = static_cast<uint8_t>(value >> 8);
  output[1] = static_cast<uint8_t>(value);
}

static inline void VirtualView_WriteU32(uint8_t* output, uint32_t value)
{
  output[0] = static_cast<uint8_t>(value >> 24);
  output[1] = static_cast<uint8_t>(value >> 16);
  output[2] = static_cast<uint8_t>(value >> 8);
  output[3] = static_cast<uint8_t>(value);
}

#endif
#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

static bool sendVirtualViewPacket(
  AsyncWebSocketClient* client,
  uint8_t mode,
  uint8_t block_id,
  uint8_t flags,
  uint32_t global_start,
  uint32_t total_pixels,
  uint32_t block_offset,
  uint16_t width,
  uint16_t height,
  const mAnimatorLight::Segment* segment
)
{
  if (!client || client->queueLength() > 0) return false;
  if (total_pixels == 0 || block_offset >= total_pixels) return false;

  const uint32_t remaining_pixels = total_pixels - block_offset;
  const uint16_t packet_pixels = static_cast<uint16_t>(
    remaining_pixels > VIRTUALVIEW_PIXELS_PER_PACKET
      ? VIRTUALVIEW_PIXELS_PER_PACKET
      : remaining_pixels
  );

  const uint32_t chunk_count_u32 = (total_pixels + VIRTUALVIEW_PIXELS_PER_PACKET - 1U) / VIRTUALVIEW_PIXELS_PER_PACKET;
  const uint32_t chunk_index_u32 = block_offset / VIRTUALVIEW_PIXELS_PER_PACKET;

  const uint8_t chunk_count = static_cast<uint8_t>(chunk_count_u32 > 255U ? 255U : chunk_count_u32);
  const uint8_t chunk_index = static_cast<uint8_t>(chunk_index_u32 > 255U ? 255U : chunk_index_u32);

  if (block_offset + packet_pixels >= total_pixels) flags |= VIRTUALVIEW_FLAG_LAST;

  const size_t packet_size = VIRTUALVIEW_HEADER_SIZE + static_cast<size_t>(packet_pixels) * 3U;

  AsyncWebSocketBuffer ws_buffer(packet_size);
  if (!ws_buffer) return false;

  uint8_t* buffer = reinterpret_cast<uint8_t*>(ws_buffer.data());
  if (!buffer) return false;

  buffer[0] = VIRTUALVIEW_PROTOCOL_MARKER;
  buffer[1] = VIRTUALVIEW_PROTOCOL_VERSION;
  buffer[2] = mode;
  buffer[3] = flags;
  buffer[4] = block_id;
  buffer[5] = chunk_index;
  buffer[6] = chunk_count;

  VirtualView_WriteU32(buffer + 7, global_start);
  VirtualView_WriteU32(buffer + 11, total_pixels);
  VirtualView_WriteU32(buffer + 15, block_offset);
  VirtualView_WriteU16(buffer + 19, packet_pixels);
  VirtualView_WriteU16(buffer + 21, width);
  VirtualView_WriteU16(buffer + 23, height);

  size_t position = VIRTUALVIEW_HEADER_SIZE;

  for (uint16_t packet_pixel = 0; packet_pixel < packet_pixels; packet_pixel++)
  {
    const uint32_t block_pixel = block_offset + packet_pixel;
    uint32_t global_pixel;

    if ((flags & VIRTUALVIEW_FLAG_2D) && segment != nullptr)
    {
      const uint32_t local_x = block_pixel % width;
      const uint32_t local_y = block_pixel / width;
      const uint32_t matrix_x = static_cast<uint32_t>(segment->start) + local_x;
      const uint32_t matrix_y = static_cast<uint32_t>(segment->startY) + local_y;

      global_pixel = matrix_y * static_cast<uint32_t>(mAnimatorLight::Segment::maxWidth) + matrix_x;
    }
    else
    {
      global_pixel = global_start + block_pixel;
    }

    const uint32_t colour = tkr_anim->getPixelColor(global_pixel);
    const uint8_t white = W(colour);

    buffer[position++] = tkr_iLight->_briRGB_Global ? qadd8(white, R(colour)) : 0;
    buffer[position++] = tkr_iLight->_briRGB_Global ? qadd8(white, G(colour)) : 0;
    buffer[position++] = tkr_iLight->_briRGB_Global ? qadd8(white, B(colour)) : 0;
  }

  client->binary(std::move(ws_buffer));
  return true;
}

#endif
#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

static bool sendNextVirtualViewSegmentPacket(AsyncWebSocketClient* client)
{
  const uint8_t segment_count = static_cast<uint8_t>(
    tkr_anim->getSegmentsNum() > 255U ? 255U : tkr_anim->getSegmentsNum()
  );

  if (segment_count == 0)
  {
    virtual_view.block_id = 0;
    virtual_view.block_offset = 0;
    return false;
  }

  for (uint16_t attempts = 0; attempts < segment_count; attempts++)
  {
    if (virtual_view.block_id >= segment_count)
    {
      virtual_view.block_id = 0;
      virtual_view.block_offset = 0;
    }

    mAnimatorLight::Segment& segment = tkr_anim->getSegment(virtual_view.block_id);

    if (!segment.isActive())
    {
      virtual_view.block_id++;
      virtual_view.block_offset = 0;
      continue;
    }

    uint8_t flags = 0;
    uint32_t global_start = segment.start;
    uint32_t total_pixels = segment.stop > segment.start ? segment.stop - segment.start : 0;
    uint16_t width = static_cast<uint16_t>(total_pixels > 65535U ? 65535U : total_pixels);
    uint16_t height = 1;

    #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
    if (tkr_anim->isMatrix && segment.is2D())
    {
      width = segment.stop > segment.start ? segment.stop - segment.start : 0;
      height = segment.stopY > segment.startY ? segment.stopY - segment.startY : 0;
      total_pixels = static_cast<uint32_t>(width) * static_cast<uint32_t>(height);
      global_start = static_cast<uint32_t>(segment.startY) * static_cast<uint32_t>(mAnimatorLight::Segment::maxWidth) + segment.start;
      flags |= VIRTUALVIEW_FLAG_2D;
    }
    #endif

    if (total_pixels == 0 || width == 0 || height == 0)
    {
      virtual_view.block_id++;
      virtual_view.block_offset = 0;
      continue;
    }

    const uint32_t remaining_pixels = total_pixels - virtual_view.block_offset;
    const uint16_t packet_pixels = static_cast<uint16_t>(
      remaining_pixels > VIRTUALVIEW_PIXELS_PER_PACKET
        ? VIRTUALVIEW_PIXELS_PER_PACKET
        : remaining_pixels
    );

    if (!sendVirtualViewPacket(
      client,
      VIRTUALVIEW_MODE_SEGMENTS,
      virtual_view.block_id,
      flags,
      global_start,
      total_pixels,
      virtual_view.block_offset,
      width,
      height,
      &segment
    )) return false;

    virtual_view.block_offset += packet_pixels;

    if (virtual_view.block_offset >= total_pixels)
    {
      virtual_view.block_offset = 0;
      virtual_view.block_id++;

      if (virtual_view.block_id >= segment_count) virtual_view.block_id = 0;
    }

    return true;
  }

  virtual_view.block_id = 0;
  virtual_view.block_offset = 0;

  return false;
}

#endif
#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

static bool sendNextVirtualViewBusPacket(AsyncWebSocketClient* client)
{
  const uint8_t bus_count = static_cast<uint8_t>(
    BusManager::getNumBusses() > 255U ? 255U : BusManager::getNumBusses()
  );

  if (bus_count == 0)
  {
    virtual_view.block_id = 0;
    virtual_view.block_offset = 0;
    return false;
  }

  for (uint16_t attempts = 0; attempts < bus_count; attempts++)
  {
    if (virtual_view.block_id >= bus_count)
    {
      virtual_view.block_id = 0;
      virtual_view.block_offset = 0;
    }

    Bus* bus = BusManager::getBus(virtual_view.block_id);

    if (!bus || !bus->isOk() || bus->getLength() == 0)
    {
      virtual_view.block_id++;
      virtual_view.block_offset = 0;
      continue;
    }

    const uint32_t global_start = bus->getStart();
    const uint32_t total_pixels = bus->getLength();
    const uint16_t width = static_cast<uint16_t>(total_pixels > 65535U ? 65535U : total_pixels);
    const uint16_t height = 1;
    uint8_t flags = 0;

    /*
     * Add this flag later if your Bus base class exposes a public reversed
     * accessor. Pixel data remains in global animator order for now.
     */
    // if (bus->isReversed()) flags |= VIRTUALVIEW_FLAG_REVERSED;

    const uint32_t remaining_pixels = total_pixels - virtual_view.block_offset;
    const uint16_t packet_pixels = static_cast<uint16_t>(
      remaining_pixels > VIRTUALVIEW_PIXELS_PER_PACKET
        ? VIRTUALVIEW_PIXELS_PER_PACKET
        : remaining_pixels
    );

    if (!sendVirtualViewPacket(
      client,
      VIRTUALVIEW_MODE_BUSES,
      virtual_view.block_id,
      flags,
      global_start,
      total_pixels,
      virtual_view.block_offset,
      width,
      height,
      nullptr
    )) return false;

    virtual_view.block_offset += packet_pixels;

    if (virtual_view.block_offset >= total_pixels)
    {
      virtual_view.block_offset = 0;
      virtual_view.block_id++;

      if (virtual_view.block_id >= bus_count) virtual_view.block_id = 0;
    }

    return true;
  }

  virtual_view.block_id = 0;
  virtual_view.block_offset = 0;

  return false;
}

#endif
#ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW

void mAnimatorLight::handleVirtualViewWs()
{
  if (!virtual_view.client_id) return;
  if (millis() - virtual_view.last_send < VIRTUALVIEW_INTERVAL_MS) return;

  AsyncWebSocketClient* client = websocket_lights->client(virtual_view.client_id);

  if (!client)
  {
    virtual_view = {};
    return;
  }

  if (client->queueLength() > 0) return;

  bool sent;

  if (virtual_view.mode == VIRTUALVIEW_MODE_BUSES) sent = sendNextVirtualViewBusPacket(client);
  else sent = sendNextVirtualViewSegmentPacket(client);

  if (sent) virtual_view.last_send = millis();
}

#endif



/*
 * WebSockets server for bidirectional communication
 */

uint16_t wsLiveClientId = 0;
uint16_t wsVirtualViewClientId = 0;
unsigned long wsLastLiveTime = 0;
//uint8_t* wsFrameBuffer = nullptr;

#define WS_LIVE_INTERVAL 40

void sendDataWs(AsyncWebSocketClient * client = nullptr);

void sendDataWs(AsyncWebSocketClient * client)
{
  if (!tkr_anim->websocket_lights->count())
  {
    ALOG_ERR(PSTR("No WS clients connected"));
    return;
  }

  if (!tkr_jsona->requestJSONBufferLock(JSON_LOCK_WS_SEND)) {
    const char* error = PSTR("{\"error\":3}");
    if (client) {
      client->text(FPSTR(error)); // ERR_NOBUF
    } else {
      tkr_anim->websocket_lights->textAll(FPSTR(error)); // ERR_NOBUF
    }
    return;
  }

  JsonObject state = tkr_jsona->pDoc->createNestedObject("state");
  tkr_anim->serializeState(state);
  JsonObject info  = tkr_jsona->pDoc->createNestedObject("info");
  tkr_anim->serializeInfo(info);

  size_t len = measureJson(*tkr_jsona->pDoc);
  #ifdef ENABLE_DEBUG__JSON_BUFFER_LOCKS
  ALOG_INF(PSTR("JSON buffer size: %u for WS request (%u).\n"), tkr_jsona->pDoc->memoryUsage(), len);
  #endif

  // the following may no longer be necessary as heap management has been fixed by @willmmiles in AWS
  size_t heap1 = ESP.getFreeHeap();
  ALOG_INF(PSTR("heap %u\n"), ESP.getFreeHeap());
  #ifdef ESP8266
  if (len>heap1) {
    DEBUG_PRINTLN(F("Out of memory (WS)!"));
    return;
  }
  #endif
  AsyncWebSocketBuffer buffer(len);
  #ifdef ESP8266
  size_t heap2 = ESP.getFreeHeap();
  ALOG_INF(PSTR("heap %u\n"), ESP.getFreeHeap());
  #else
  size_t heap2 = 0; // ESP32 variants do not have the same issue and will work without checking heap allocation
  #endif
  if (!buffer || heap1-heap2<len) {
    tkr_jsona->releaseJSONBufferLock();
    ALOG_ERR(PSTR("WS buffer allocation failed."));
    tkr_anim->websocket_lights->closeAll(1013); //code 1013 = temporary overload, try again later
    tkr_anim->websocket_lights->cleanupClients(0); //disconnect all clients to release memory
    return; //out of memory
  }
  serializeJson(*tkr_jsona->pDoc, (char *)buffer.data(), len);

  ALOG_INF(PSTR("Sending WS data to %d clients"), client ? 1 : tkr_anim->websocket_lights->count());
  if (client) {
    client->text(std::move(buffer));
  } else {
    tkr_anim->websocket_lights->textAll(std::move(buffer));
  }

  tkr_jsona->releaseJSONBufferLock();
}

void mAnimatorLight::updateInterfaces(uint8_t callMode)
{
  if (!interfaceUpdateCallMode || millis() - lastInterfaceUpdate < INTERFACE_UPDATE_COOLDOWN) return;

  sendDataWs();
  lastInterfaceUpdate = millis();
  interfaceUpdateCallMode = CALL_MODE_INIT; //disable further updates

  if (callMode == CALL_MODE_WS_SEND) return;
  
}


void wsEvent(AsyncWebSocket * server, AsyncWebSocketClient * client, AwsEventType type, void * arg, uint8_t *data, size_t len)
{
  uint8_t log = LOG_LEVEL_INFO;

  Serial.println("wsEvent called");

  if (type == WS_EVT_CONNECT) {
    DEBUG_PRINTLN(F("WS client connected."));
    sendDataWs(client);
    return;
  }

  if (type == WS_EVT_DISCONNECT) {
    if (client->id() == wsLiveClientId) wsLiveClientId = 0;
    #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
    if (client->id() == virtual_view.client_id) virtual_view = {};
    #endif
    DEBUG_PRINTLN(F("WS client disconnected."));
    return;
  }

  if (type == WS_EVT_DATA) {
    ALOG_INF(PSTR("wsEvent::WS_EVT_DATA"));
    AwsFrameInfo * info = (AwsFrameInfo*)arg;

    // Single-frame, full payload
    if (info->final && info->index == 0 && info->len == len) {
      if (info->opcode == WS_TEXT) {
        // Lightweight heartbeat
        if (len > 0 && len < 10 && data[0] == 'p') {
          client->text(F("pong"));
          return;
        }

        // -------- Pass 1: ALWAYS run Tasker on raw WS payload (pre-parse, no JSON lock) --------
        if (len < DATA_BUFFER_PAYLOAD_MAX_LENGTH) {
          ALOG_INF(PSTR("wsEvent:: len %d < DATA_BUFFER_PAYLOAD_MAX_LENGTH"), len);
          if (data_buffer.requestLock(tkr_anim->GetModuleUniqueID())) {
            data_buffer.ClearSoft();
            data_buffer.payload.length_used = (uint16_t)len;
            memcpy(data_buffer.payload.ctr, data, len);
            data_buffer.payload.ctr[len] = '\0'; // NUL terminate for logging/consumers

            ALOG_INF(PSTR(D_LOG_LIGHT "WS State Payload [len:%d] %s"),
                   data_buffer.payload.length_used, data_buffer.payload.ctr);

            tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);
            data_buffer.releaseLock();
          } else {
            ALOG_WRN(PSTR("WS Tasker: buffer lock busy; skipping Tasker pass"));
          }
        } else {
          ALOG_ERR(PSTR("WS Tasker: payload too large (%u)"), (unsigned)len);
        }
        // ----------------------------------------------------------------------------------------

        // -------- Pass 2: ArduinoJson parse + lighting state (with JSON buffer lock) -----------
        bool verboseResponse = false;

        if (!tkr_jsona->requestJSONBufferLock(11)) {
          client->text(F("{\"error\":3}")); // ERR_NOBUF
          return;
        }

        DeserializationError error = deserializeJson(*tkr_jsona->pDoc, data, len);
        JsonObject root = tkr_jsona->pDoc->as<JsonObject>();
        if (error || root.isNull()) {
          tkr_jsona->releaseJSONBufferLock();
          ALOG(log, PSTR("{\"error\":2}")); // ERR_JSON
          return;
        }

        ALOG_INF(PSTR("wsEvent::WS_EVT_DATA::deserializeJson OK"));

        if (root["v"] && root.size() == 1)
        {
          ALOG_INF(PSTR("wsEvent::WS_EVT_DATA::Verbose response request"));
          verboseResponse = true;
        }
        #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
else if (root.containsKey("vv"))
{
  ALOG_INF(PSTR("wsEvent::WS_EVT_DATA::VirtualView request"));

  const int vv_value = root["vv"].as<int>();
  const bool enabled = vv_value != 0;
  const uint8_t requested_mode = root["mode"].isNull() ? VIRTUALVIEW_MODE_SEGMENTS : root["mode"].as<uint8_t>();

  ALOG_INF(
    PSTR("VirtualView request client=%u vv=%d enabled=%u requested_mode=%u"),
    static_cast<unsigned>(client->id()),
    vv_value,
    static_cast<unsigned>(enabled),
    static_cast<unsigned>(requested_mode)
  );

  if (enabled)
  {
    virtual_view.client_id    = client->id();
    virtual_view.mode         = requested_mode == VIRTUALVIEW_MODE_BUSES ? VIRTUALVIEW_MODE_BUSES : VIRTUALVIEW_MODE_SEGMENTS;
    virtual_view.block_id     = 0;
    virtual_view.block_offset = 0;
    virtual_view.last_send    = 0;

    ALOG_INF(
      PSTR("VirtualView enabled client=%u mode=%u"),
      static_cast<unsigned>(virtual_view.client_id),
      static_cast<unsigned>(virtual_view.mode)
    );
  }
  else if (virtual_view.client_id == client->id())
  {
    virtual_view = {};
    ALOG_INF(PSTR("VirtualView disabled client=%u"), static_cast<unsigned>(client->id()));
  }
  else
  {
    ALOG_INF(
      PSTR("VirtualView disable request ignored for non-owner client=%u owner=%u"),
      static_cast<unsigned>(client->id()),
      static_cast<unsigned>(virtual_view.client_id)
    );
  }

  verboseResponse = false;
}
#endif
        else if (root.containsKey("lv"))
        {
          ALOG_INF(PSTR("wsEvent::WS_EVT_DATA::Live LED request"));
          wsLiveClientId = root["lv"] ? client->id() : 0;
        }
        else
        { 
          ALOG_INF(PSTR("wsEvent::WS_EVT_DATA::Deserialize state"));
          verboseResponse = tkr_anim->deserializeState(root);
        }

        tkr_jsona->releaseJSONBufferLock();

        // Per-client response if no broadcast queued
        if (!tkr_anim->interfaceUpdateCallMode) {
          if (verboseResponse) {
            ALOG(log, PSTR("{\"success\":true} verboseResponse"));
            sendDataWs(client);
          } else {
            ALOG(log, PSTR("{\"success\":true}"));
            client->text(F("{\"success\":true}"));
          }
        }
        // ----------------------------------------------------------------------------------------
      }
      return;
    }

    // Multi-frame / split packets not handled yet
    if ((info->index + len) == info->len) {
      if (info->final && info->message_opcode == WS_TEXT) {
        client->text(F("{\"error\":9}")); // ERR_JSON (we do not handle split packets right now)
      }
    }
    DEBUG_PRINTLN(F("WS multipart message."));
    return;
  }

  if (type == WS_EVT_ERROR) {
    DEBUG_PRINTLN(F("WS error."));
    return;
  }

  if (type == WS_EVT_PONG) {
    DEBUG_PRINTLN(F("WS pong."));
    return;
  }

  DEBUG_PRINTLN(F("WS unknown event."));
}

/***

1D:
    L, 1, R, G, B, R, G, B, ...
2D:
    L, 2, width, height, R, G, B, R, G, B, ...

 */
bool sendLiveLedsWs(uint32_t wsClient)
{
  AsyncWebSocketClient * wsc = tkr_anim->websocket_lights->client(wsClient);
  if (!wsc || wsc->queueLength() > 0) return false; //only send if queue free

  size_t used = tkr_anim->getLengthTotal();
#ifdef ESP8266
  const size_t MAX_LIVE_LEDS_WS = 256U;
#else
  const size_t MAX_LIVE_LEDS_WS = 1024U;
#endif
  size_t n = ((used -1)/MAX_LIVE_LEDS_WS) +1; //only serve every n'th LED if count over MAX_LIVE_LEDS_WS
  size_t pos = 2;  // start of data
#ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  if (tkr_anim->isMatrix) {
    // ignore anything behid matrix (i.e. extra strip)
    used = mAnimatorLight::Segment::maxWidth*mAnimatorLight::Segment::maxHeight; // always the size of matrix (more or less than strip.getLengthTotal())
    n = 1;
    if (used > MAX_LIVE_LEDS_WS) n = 2;
    if (used > MAX_LIVE_LEDS_WS*4) n = 4;
    pos = 4;
  }
#endif
  size_t bufSize = pos + (used/n)*3;

  AsyncWebSocketBuffer wsBuf(bufSize);
  if (!wsBuf) return false; //out of memory
  uint8_t* buffer = reinterpret_cast<uint8_t*>(wsBuf.data());
  if (!buffer) return false; //out of memory
  buffer[0] = 'L';
  buffer[1] = 1; //version

#ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  if (tkr_anim->isMatrix) {
    buffer[1] = 2; //version
    buffer[2] = mAnimatorLight::Segment::maxWidth/n;
    buffer[3] = mAnimatorLight::Segment::maxHeight/n;
  }
#endif

  // Serial.println("Sending live data to WS client");
  for (size_t i = 0; pos < bufSize -2; i += n)
  {
#ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
    if (tkr_anim->isMatrix && n>1 && (i/mAnimatorLight::Segment::maxWidth)%n) i += mAnimatorLight::Segment::maxWidth * (n-1);
#endif

    uint32_t c = tkr_anim->getPixelColor(i);
    
    uint8_t r = R(c);
    uint8_t g = G(c);
    uint8_t b = B(c);
    uint8_t w = W(c);
    buffer[pos++] = tkr_iLight->_briRGB_Global ? qadd8(w, r) : 0; //R, add white channel to RGB channels as a simple RGBW -> RGB map
    buffer[pos++] = tkr_iLight->_briRGB_Global ? qadd8(w, g) : 0; //G
    buffer[pos++] = tkr_iLight->_briRGB_Global ? qadd8(w, b) : 0; //B
    // Serial.println(r);
  }


  wsc->binary(std::move(wsBuf));
  return true;
}

void mAnimatorLight::handleWs()
{
  if (millis() - wsLastLiveTime > WS_LIVE_INTERVAL)
  {
    #ifdef ESP8266
    websocket_lights->cleanupClients(3);
    #else
    websocket_lights->cleanupClients();
    #endif
    bool success = true;
    // if (wsLiveClientId) success = sendLiveLedsWs(wsLiveClientId);
    if (wsLiveClientId)
    {
      // ALOG_INF(PSTR("Sending live WS frame to client %u"), static_cast<unsigned>(wsLiveClientId));
      success = sendLiveLedsWs(wsLiveClientId);
    }
    wsLastLiveTime = millis();
    if (!success) wsLastLiveTime -= 20; //try again in 20ms if failed due to non-empty WS queue
  }

  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
  handleVirtualViewWs();
  #endif
}



/////////////////////////////////////////////////////////////////////////////////










// #ifndef ENABLE_FEATURE_LIGHTING__PRESETS__LOAD_FROM_FILE
// bool mAnimatorLight::handleFileRead(AsyncWebServerRequest* request, String path){
//   DEBUG_PRINTLN("WS FileRead: " + path);
//   DEBUG_LINE_HERE;
//   if(path.endsWith("/")) path += "index.htm";
//   DEBUG_LINE_HERE;
//   if(path.indexOf("sec") > -1) return false;
//   DEBUG_LINE_HERE;
//   String contentType = getContentType(request, path);
//   DEBUG_LINE_HERE;
//   /*String pathWithGz = path + ".gz";
//   if(FILE_SYSTEM.exists(pathWithGz)){
//     request->send(FILE_SYSTEM, pathWithGz, contentType);
//     return true;
//   }*/
//   ALOG_INF(PSTR("mAnimatorLight::handleFileReadA"));
//   if(FILE_SYSTEM.exists(path)) {
//   ALOG_INF(PSTR("mAnimatorLight::handleFileReadB"));
//     request->send(FILE_SYSTEM, path, contentType);
//     return true;
//   }
//   ALOG_INF(PSTR("mAnimatorLight::handleFileReadC"));
//   return false;
// }
// #endif// ENABLE_FEATURE_LIGHTING__PRESETS__LOAD_FROM_FILE




void mAnimatorLight::serveIndex(AsyncWebServerRequest* request)
{
  if (tkr_mfile->handleFileRead(request, "/index.htm"))
  {
    return;
  }

  if (tkr_web->handleIfNoneMatchCacheHeader(request, 200)) //tmp fix of 200, phasing out
  {
    return;
  }

  AsyncWebServerResponse *response;
  #ifdef WLED_ENABLE_SIMPLE_UI
  if (simplifiedUI)
    response = request->beginResponse_P(200, "text/html", PAGE_simple, PAGE_simple_L);
  else
  #endif
    response = request->beginResponse_P(200, "text/html", PAGE_index, PAGE_index_L);

  response->addHeader(FPSTR(s_content_enc),"gzip");
  tkr_web->setStaticContentCacheHeaders(response);
  request->send(response);
}



// #ifndef ENABLE_FEATURE_LIGHTING__WEBUI__XML_API  // phase out

// //get values for settings form in javascript
// void mAnimatorLight::getSettingsJS(byte subPage, char* dest)
// {
//   //0: menu 1: wifi 2: leds 3: ui 4: sync 5: time 6: sec
//   DEBUG_PRINT(F("settings resp"));
//   DEBUG_PRINTLN(subPage);
//   obuf = dest;
//   olen = 0;

//   if (subPage <0 || subPage >10) return;

//   if (subPage == SUBPAGE_MENU)
//   {
//   #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX // include only if 2D is compiled in
//     oappend(PSTR("gId('2dbtn').style.display='';"));
//   #endif
//   #ifdef ENABLE_FEATURE_LIGHTING__DMX // include only if DMX is enabled
//     oappend(PSTR("gId('dmxbtn').style.display='';"));
//   #endif
//   }

//   if (subPage == SUBPAGE_WIFI)
//   {
//     sappends('s',SET_F("CS"),"clientSSID");

//     byte l = strlen(clientPass);
//     char fpass[l+1]; //fill password field with ***
//     fpass[l] = 0;
//     memset(fpass,'*',l);
//     sappends('s',SET_F("CP"),fpass);

//     char k[3]; k[2] = 0; //IP addresses
//     for (int i = 0; i<4; i++)
//     {
//       k[1] = 48+i; //ascii 0,1,2,3
//       k[0] = 'I'; sappend('v',k,staticIP[i]);
//       k[0] = 'G'; sappend('v',k,staticGateway[i]);
//       k[0] = 'S'; sappend('v',k,staticSubnet[i]);
//     }

//     sappends('s',SET_F("CM"),tkr_set->Settings.system_name.device);
//     sappend('i',SET_F("AB"),apBehavior);
//     sappends('s',SET_F("AS"),apSSID);
//     sappend('c',SET_F("AH"),apHide);

//     l = strlen(apPass);
//     char fapass[l+1]; //fill password field with ***
//     fapass[l] = 0;
//     memset(fapass,'*',l);
//     sappends('s',SET_F("AP"),fapass);

//     sappend('v',SET_F("AC"),apChannel);
//     sappend('c',SET_F("WS"),noWifiSleep);

//     #ifndef WLED_DISABLE_ESPNOW
//     sappend('c',SET_F("RE"),enable_espnow_remote);
//     sappends('s',SET_F("RMAC"),linked_remote);
//     #else
//     //hide remote settings if not compiled
//     oappend(SET_F("document.getElementById('remd').style.display='none';"));
//     #endif

//     #ifdef WLED_USE_ETHERNET
//     sappend('v',SET_F("ETH"),ethernetType);
//     #else
//     //hide ethernet setting if not compiled in
//     oappend(SET_F("document.getElementById('ethd').style.display='none';"));
//     #endif

//     if (Network.isConnected()) //is connected
//     {
//       char s[32];
//       IPAddress localIP = Network.localIP();
//       sprintf(s, "%d.%d.%d.%d", localIP[0], localIP[1], localIP[2], localIP[3]);

//       #if defined(ARDUINO_ARCH_ESP32) && defined(WLED_USE_ETHERNET)
//       if (Network.isEthernet()) strcat_P(s ,SET_F(" (Ethernet)"));
//       #endif
//       sappends('m',SET_F("(\"sip\")[0]"),s);
//     } else
//     {
//       sappends('m',SET_F("(\"sip\")[0]"),(char*)F("Not connected"));
//     }

//     if (WiFi.softAPIP()[0] != 0) //is active
//     {
//       char s[16];
//       IPAddress apIP = WiFi.softAPIP();
//       sprintf(s, "%d.%d.%d.%d", apIP[0], apIP[1], apIP[2], apIP[3]);
//       sappends('m',SET_F("(\"sip\")[1]"),s);
//     } else
//     {
//       sappends('m',SET_F("(\"sip\")[1]"),(char*)F("Not active"));
//     }

//     #ifndef WLED_DISABLE_ESPNOW
//     if (last_signal_src[0] != 0) //Have seen an ESP-NOW Remote
//     {
//       sappends('m',SET_F("(\"rlid\")[0]"),last_signal_src);
//     } else if (!enable_espnow_remote)
//     {
//       sappends('m',SET_F("(\"rlid\")[0]"),(char*)F("(Enable remote to listen)"));
//     } else 
//     {
//       sappends('m',SET_F("(\"rlid\")[0]"),(char*)F("None"));
//     }
//     #endif
//   }

//   if (subPage == SUBPAGE_LEDS)
//   {
//     char nS[32];

//     // appendGPIOinfo();

//     // set limits
//     // oappend(SET_F("bLimits("));
//     // oappend(itoa(WLED_MAX_BUSSES,nS,10));  oappend(",");
//     // oappend(itoa(WLED_MIN_VIRTUAL_BUSSES,nS,10));  oappend(",");
//     // oappend(itoa(MAX_LEDS_PER_BUS,nS,10)); oappend(",");
//     // oappend(itoa(MAX_LED_MEMORY,nS,10));   oappend(",");
//     // oappend(itoa(MAX_LEDS,nS,10));
//     // oappend(SET_F(");"));

//   //   sappend('c',SET_F("MS"),autoSegments);
//   //   sappend('c',SET_F("CCT"),correctWB);
//   //   sappend('c',SET_F("CR"),cctFromRgb);
//   //   sappend('v',SET_F("CB"),cctBlending);
//   //   sappend('v',SET_F("FR"),getTargetFps());
//   //   sappend('v',SET_F("AW"),Bus::getGlobalAWMode());
//   //   sappend('c',SET_F("LD"),useLedsArray);

//   //   for (uint8_t s=0; s < busses.getNumBusses(); s++) {
//   //     Bus* bus = busses.getBus(s);
//   //     if (bus == nullptr) continue;
//   //     char lp[4] = "L0"; lp[2] = 48+s; lp[3] = 0; //ascii 0-9 //strip data pin
//   //     char lc[4] = "LC"; lc[2] = 48+s; lc[3] = 0; //strip length
//   //     char co[4] = "CO"; co[2] = 48+s; co[3] = 0; //strip color order
//   //     char lt[4] = "LT"; lt[2] = 48+s; lt[3] = 0; //strip type
//   //     char ls[4] = "LS"; ls[2] = 48+s; ls[3] = 0; //strip start LED
//   //     char cv[4] = "CV"; cv[2] = 48+s; cv[3] = 0; //strip reverse
//   //     char sl[4] = "SL"; sl[2] = 48+s; sl[3] = 0; //skip 1st LED
//   //     char rf[4] = "RF"; rf[2] = 48+s; rf[3] = 0; //off refresh
//   //     char aw[4] = "AW"; aw[2] = 48+s; aw[3] = 0; //auto white mode
//   //     char wo[4] = "WO"; wo[2] = 48+s; wo[3] = 0; //swap channels
//   //     char sp[4] = "SP"; sp[2] = 48+s; sp[3] = 0; //bus clock speed
//   //     oappend(SET_F("addLEDs(1);"));
//   //     uint8_t pins[5];
//   //     uint8_t nPins = bus->getPins(pins);
//   //     for (uint8_t i = 0; i < nPins; i++) {
//   //       lp[1] = 48+i;
//   //       if (pinManager.isPinOk(pins[i]) || bus->getType()>=TYPE_NET_DDP_RGB) sappend('v',lp,pins[i]);
//   //     }
//   //     sappend('v',lc,bus->getLength());
//   //     sappend('v',lt,bus->getType());
//   //     sappend('v',co,bus->getColorOrder() & 0x0F);
//   //     sappend('v',ls,bus->getStart());
//   //     sappend('c',cv,bus->reversed);
//   //     sappend('v',sl,bus->skippedLeds());
//   //     sappend('c',rf,bus->isOffRefreshRequired());
//   //     sappend('v',aw,bus->getAutoWhiteMode());
//   //     sappend('v',wo,bus->getColorOrder() >> 4);
//   //     uint16_t speed = bus->getFrequency();
//   //     if (bus->getType() > TYPE_ONOFF && bus->getType() < 48) {
//   //       switch (speed) {
//   //         case WLED_PWM_FREQ/3 : speed = 0; break;
//   //         case WLED_PWM_FREQ/2 : speed = 1; break;
//   //         default:
//   //         case WLED_PWM_FREQ   : speed = 2; break;
//   //         case WLED_PWM_FREQ*2 : speed = 3; break;
//   //         case WLED_PWM_FREQ*3 : speed = 4; break;
//   //       }
//   //     } else {
//   //       switch (speed) {
//   //         case  1000 : speed = 0; break;
//   //         case  2000 : speed = 1; break;
//   //         default:
//   //         case  5000 : speed = 2; break;
//   //         case 10000 : speed = 3; break;
//   //         case 20000 : speed = 4; break;
//   //       }
//   //     }
//   //     sappend('v',sp,speed);
//   //   }
//   //   sappend('v',SET_F("MA"),ablMilliampsMax);
//   //   sappend('v',SET_F("LA"),milliampsPerLed);
//   //   if (currentMilliamps)
//   //   {
//   //     sappends('m',SET_F("(\"pow\")[0]"),(char*)"");
//   //     olen -= 2; //delete ";
//   //     oappendi(currentMilliamps);
//   //     oappend(SET_F("mA\";"));
//   //   }

//   //   oappend(SET_F("resetCOM("));
//   //   oappend(itoa(WLED_MAX_COLOR_ORDER_MAPPINGS,nS,10));
//   //   oappend(SET_F(");"));
//   //   const ColorOrderMap& com = busses.getColorOrderMap();
//   //   for (uint8_t s=0; s < com.count(); s++) {
//   //     const ColorOrderMapEntry* entry = com.get(s);
//   //     if (entry == nullptr) break;
//   //     oappend(SET_F("addCOM("));
//   //     oappend(itoa(entry->start,nS,10));  oappend(",");
//   //     oappend(itoa(entry->len,nS,10));  oappend(",");
//   //     oappend(itoa(entry->colorOrder,nS,10));  oappend(");");
//   //   }

//   //   sappend('v',SET_F("CA"),briS);

//   //   sappend('c',SET_F("BO"),turnOnAtBoot);
//   //   sappend('v',SET_F("BP"),bootPreset);

//   //   sappend('c',SET_F("GB"),gammaCorrectBri);
//   //   sappend('c',SET_F("GC"),gammaCorrectCol);
//   //   dtostrf(gammaCorrectVal,3,1,nS); sappends('s',SET_F("GV"),nS);
//   //   sappend('c',SET_F("TF"),fadeTransition);
//   //   sappend('v',SET_F("TD"),transitionDelayDefault);
//   //   sappend('c',SET_F("PF"),paletteFade);
//   //   sappend('v',SET_F("TP"),randomPaletteChangeTime);
//   //   sappend('v',SET_F("BF"),briMultiplier);
//   //   sappend('v',SET_F("TB"),nightlightTargetBri);
//   //   sappend('v',SET_F("TL"),nightlightDelayMinsDefault);
//   //   sappend('v',SET_F("TW"),nightlightMode);
//   //   sappend('i',SET_F("PB"),paletteBlend);
//   //   sappend('v',SET_F("RL"),rlyPin);
//   //   sappend('c',SET_F("RM"),rlyMde);
//   //   for (uint8_t i=0; i<WLED_MAX_BUTTONS; i++) {
//   //     oappend(SET_F("addBtn("));
//   //     oappend(itoa(i,nS,10));  oappend(",");
//   //     oappend(itoa(btnPin[i],nS,10)); oappend(",");
//   //     oappend(itoa(buttonType[i],nS,10));
//   //     oappend(SET_F(");"));
//   //   }
//   //   sappend('c',SET_F("IP"),disablePullUp);
//   //   sappend('v',SET_F("TT"),touchThreshold);
//   //   sappend('v',SET_F("IR"),irPin);
//   //   sappend('v',SET_F("IT"),irEnabled);
//   //   sappend('c',SET_F("MSO"),!irApplyToAllSelected);
//   }

//   if (subPage == SUBPAGE_UI)
//   {
//   //   sappends('s',SET_F("DS"),serverDescription);
//   //   sappend('c',SET_F("ST"),syncToggleReceive);
//   // #ifdef WLED_ENABLE_SIMPLE_UI
//   //   sappend('c',SET_F("SU"),simplifiedUI);
//   // #else
//   //   oappend(SET_F("toggle('Simple');"));    // hide Simplified UI settings
//   // #endif
//   }

//   if (subPage == SUBPAGE_SYNC)
//   {
//   //   sappend('v',SET_F("UP"),udpPort);
//   //   sappend('v',SET_F("U2"),udpPort2);
//   //   sappend('v',SET_F("GS"),syncGroups);
//   //   sappend('v',SET_F("GR"),receiveGroups);

//   //   sappend('c',SET_F("RB"),receiveNotificationBrightness);
//   //   sappend('c',SET_F("RC"),receiveNotificationColor);
//   //   sappend('c',SET_F("RX"),receiveNotificationEffects);
//   //   sappend('c',SET_F("SO"),receiveSegmentOptions);
//   //   sappend('c',SET_F("SG"),receiveSegmentBounds);
//   //   sappend('c',SET_F("SD"),notifyDirectDefault);
//   //   sappend('c',SET_F("SB"),notifyButton);
//   //   sappend('c',SET_F("SH"),notifyHue);
//   //   sappend('c',SET_F("SM"),notifyMacro);
//   //   sappend('v',SET_F("UR"),udpNumRetries);

//   //   sappend('c',SET_F("NL"),nodeListEnabled);
//   //   sappend('c',SET_F("NB"),nodeBroadcastEnabled);

//   //   sappend('c',SET_F("RD"),receiveDirect);
//   //   sappend('c',SET_F("MO"),useMainSegmentOnly);
//   //   sappend('v',SET_F("EP"),e131Port);
//   //   sappend('c',SET_F("ES"),e131SkipOutOfSequence);
//   //   sappend('c',SET_F("EM"),e131Multicast);
//   //   sappend('v',SET_F("EU"),e131Universe);
//   //   sappend('v',SET_F("DA"),DMXAddress);
//   //   sappend('v',SET_F("XX"),DMXSegmentSpacing);
//   //   sappend('v',SET_F("PY"),e131Priority);
//   //   sappend('v',SET_F("DM"),DMXMode);
//   //   sappend('v',SET_F("ET"),realtimeTimeoutMs);
//   //   sappend('c',SET_F("FB"),arlsForceMaxBri);
//   //   sappend('c',SET_F("RG"),arlsDisableGammaCorrection);
//   //   sappend('v',SET_F("WO"),arlsOffset);
//   //   sappend('c',SET_F("AL"),alexaEnabled);
//   //   sappends('s',SET_F("AI"),alexaInvocationName);
//   //   sappend('c',SET_F("SA"),notifyAlexa);
//   //   sappend('v',SET_F("AP"),alexaNumPresets);
//   //   #ifdef WLED_DISABLE_ALEXA
//   //   oappend(SET_F("toggle('Alexa');"));  // hide Alexa settings
//   //   #endif

//   //   #ifdef WLED_ENABLE_MQTT
//   //   sappend('c',SET_F("MQ"),mqttEnabled);
//   //   sappends('s',SET_F("MS"),mqttServer);
//   //   sappend('v',SET_F("MQPORT"),mqttPort);
//   //   sappends('s',SET_F("MQUSER"),mqttUser);
//   //   byte l = strlen(mqttPass);
//   //   char fpass[l+1]; //fill password field with ***
//   //   fpass[l] = 0;
//   //   memset(fpass,'*',l);
//   //   sappends('s',SET_F("MQPASS"),fpass);
//   //   sappends('s',SET_F("MQCID"),mqttClientID);
//   //   sappends('s',"MD",mqttDeviceTopic);
//   //   sappends('s',SET_F("MG"),mqttGroupTopic);
//   //   sappend('c',SET_F("BM"),buttonPublishMqtt);
//   //   sappend('c',SET_F("RT"),retainMqttMsg);
//   //   #else
//   //   oappend(SET_F("toggle('MQTT');"));    // hide MQTT settings
//   //   #endif

//   //   #ifndef WLED_DISABLE_HUESYNC
//   //   sappend('v',SET_F("H0"),hueIP[0]);
//   //   sappend('v',SET_F("H1"),hueIP[1]);
//   //   sappend('v',SET_F("H2"),hueIP[2]);
//   //   sappend('v',SET_F("H3"),hueIP[3]);
//   //   sappend('v',SET_F("HL"),huePollLightId);
//   //   sappend('v',SET_F("HI"),huePollIntervalMs);
//   //   sappend('c',SET_F("HP"),huePollingEnabled);
//   //   sappend('c',SET_F("HO"),hueApplyOnOff);
//   //   sappend('c',SET_F("HB"),hueApplyBri);
//   //   sappend('c',SET_F("HC"),hueApplyColor);
//   //   char hueErrorString[25];
//   //   switch (hueError)
//   //   {
//   //     case HUE_ERROR_INACTIVE     : strcpy_P(hueErrorString,PSTR("Inactive"));                break;
//   //     case HUE_ERROR_ACTIVE       : strcpy_P(hueErrorString,PSTR("Active"));                  break;
//   //     case HUE_ERROR_UNAUTHORIZED : strcpy_P(hueErrorString,PSTR("Unauthorized"));            break;
//   //     case HUE_ERROR_LIGHTID      : strcpy_P(hueErrorString,PSTR("Invalid light ID"));        break;
//   //     case HUE_ERROR_PUSHLINK     : strcpy_P(hueErrorString,PSTR("Link button not pressed")); break;
//   //     case HUE_ERROR_JSON_PARSING : strcpy_P(hueErrorString,PSTR("JSON parsing error"));      break;
//   //     case HUE_ERROR_TIMEOUT      : strcpy_P(hueErrorString,PSTR("Timeout"));                 break;
//   //     default: sprintf_P(hueErrorString,PSTR("Bridge Error %i"),hueError);
//   //   }

//   //   sappends('m',SET_F("(\"sip\")[0]"),hueErrorString);
//   //   #else
//   //   oappend(SET_F("toggle('Hue');"));    // hide Hue Sync settings
//   //   #endif
//   //   sappend('v',SET_F("BD"),serialBaud);
//   }

//   if (subPage == SUBPAGE_TIME)
//   {
//   //   sappend('c',SET_F("NT"),ntpEnabled);
//   //   sappends('s',SET_F("NS"),ntpServerName);
//   //   sappend('c',SET_F("CF"),!useAMPM);
//   //   sappend('i',SET_F("TZ"),currentTimezone);
//   //   sappend('v',SET_F("UO"),utcOffsetSecs);
//   //   char tm[32];
//   //   dtostrf(longitude,4,2,tm);
//   //   sappends('s',SET_F("LN"),tm);
//   //   dtostrf(latitude,4,2,tm);
//   //   sappends('s',SET_F("LT"),tm);
//   //   getTimeString(tm);
//   //   sappends('m',SET_F("(\"times\")[0]"),tm);
//   //   if ((int)(longitude*10.) || (int)(latitude*10.)) {
//   //     sprintf_P(tm, PSTR("Sunrise: %02d:%02d Sunset: %02d:%02d"), hour(sunrise), minute(sunrise), hour(sunset), minute(sunset));
//   //     sappends('m',SET_F("(\"times\")[1]"),tm);
//   //   }
//   //   sappend('c',SET_F("OL"),overlayCurrent);
//   //   sappend('v',SET_F("O1"),overlayMin);
//   //   sappend('v',SET_F("O2"),overlayMax);
//   //   sappend('v',SET_F("OM"),analogClock12pixel);
//   //   sappend('c',SET_F("OS"),analogClockSecondsTrail);
//   //   sappend('c',SET_F("O5"),analogClock5MinuteMarks);

//   //   sappend('c',SET_F("CE"),countdownMode);
//   //   sappend('v',SET_F("CY"),countdownYear);
//   //   sappend('v',SET_F("CI"),countdownMonth);
//   //   sappend('v',SET_F("CD"),countdownDay);
//   //   sappend('v',SET_F("CH"),countdownHour);
//   //   sappend('v',SET_F("CM"),countdownMin);
//   //   sappend('v',SET_F("CS"),countdownSec);

//   //   sappend('v',SET_F("A0"),macroAlexaOn);
//   //   sappend('v',SET_F("A1"),macroAlexaOff);
//   //   sappend('v',SET_F("MC"),macroCountdown);
//   //   sappend('v',SET_F("MN"),macroNl);
//   //   for (uint8_t i=0; i<WLED_MAX_BUTTONS; i++) {
//   //     oappend(SET_F("addRow("));
//   //     oappend(itoa(i,tm,10));  oappend(",");
//   //     oappend(itoa(macroButton[i],tm,10)); oappend(",");
//   //     oappend(itoa(macroLongPress[i],tm,10)); oappend(",");
//   //     oappend(itoa(macroDoublePress[i],tm,10));
//   //     oappend(SET_F(");"));
//   //   }

//   //   char k[4];
//   //   k[2] = 0; //Time macros
//   //   for (int i = 0; i<10; i++)
//   //   {
//   //     k[1] = 48+i; //ascii 0,1,2,3
//   //     if (i<8) { k[0] = 'H'; sappend('v',k,timerHours[i]); }
//   //     k[0] = 'N'; sappend('v',k,timerMinutes[i]);
//   //     k[0] = 'T'; sappend('v',k,timerMacro[i]);
//   //     k[0] = 'W'; sappend('v',k,timerWeekday[i]);
//   //     if (i<8) {
//   //       k[0] = 'M'; sappend('v',k,(timerMonth[i] >> 4) & 0x0F);
// 	// 			k[0] = 'P'; sappend('v',k,timerMonth[i] & 0x0F);
//   //       k[0] = 'D'; sappend('v',k,timerDay[i]);
// 	// 			k[0] = 'E'; sappend('v',k,timerDayEnd[i]);
//   //     }
//   //   }
//   }

//   if (subPage == SUBPAGE_SEC)
//   {
//   //   byte l = strlen(settingsPIN);
//   //   char fpass[l+1]; //fill PIN field with 0000
//   //   fpass[l] = 0;
//   //   memset(fpass,'0',l);
//   //   sappends('s',SET_F("PIN"),fpass);
//   //   sappend('c',SET_F("NO"),otaLock);
//   //   sappend('c',SET_F("OW"),wifiLock);
//   //   sappend('c',SET_F("AO"),aOtaEnabled);
//   //   sappends('m',SET_F("(\"sip\")[0]"),(char*)F("WLED "));
//   //   olen -= 2; //delete ";
//   //   oappend(versionString);
//   //   oappend(SET_F(" (build "));
//   //   oappendi(VERSION);
//   //   oappend(SET_F(")\";"));
//   //   oappend(SET_F("sd=\""));
//   //   oappend(serverDescription);
//   //   oappend(SET_F("\";"));
//   // }

//   // #ifdef ENABLE_FEATURE_LIGHTING__DMX // include only if DMX is enabled
//   // if (subPage == SUBPAGE_DMX)
//   // {
//   //   sappend('v',SET_F("PU"),e131ProxyUniverse);

//   //   sappend('v',SET_F("CN"),DMXChannels);
//   //   sappend('v',SET_F("CG"),DMXGap);
//   //   sappend('v',SET_F("CS"),DMXStart);
//   //   sappend('v',SET_F("SL"),DMXStartLED);

//   //   sappend('i',SET_F("CH1"),DMXFixtureMap[0]);
//   //   sappend('i',SET_F("CH2"),DMXFixtureMap[1]);
//   //   sappend('i',SET_F("CH3"),DMXFixtureMap[2]);
//   //   sappend('i',SET_F("CH4"),DMXFixtureMap[3]);
//   //   sappend('i',SET_F("CH5"),DMXFixtureMap[4]);
//   //   sappend('i',SET_F("CH6"),DMXFixtureMap[5]);
//   //   sappend('i',SET_F("CH7"),DMXFixtureMap[6]);
//   //   sappend('i',SET_F("CH8"),DMXFixtureMap[7]);
//   //   sappend('i',SET_F("CH9"),DMXFixtureMap[8]);
//   //   sappend('i',SET_F("CH10"),DMXFixtureMap[9]);
//   //   sappend('i',SET_F("CH11"),DMXFixtureMap[10]);
//   //   sappend('i',SET_F("CH12"),DMXFixtureMap[11]);
//   //   sappend('i',SET_F("CH13"),DMXFixtureMap[12]);
//   //   sappend('i',SET_F("CH14"),DMXFixtureMap[13]);
//   //   sappend('i',SET_F("CH15"),DMXFixtureMap[14]);
//   }
//   // #endif

//   if (subPage == SUBPAGE_UM) //usermods
//   {
//   //   appendGPIOinfo();
//   //   oappend(SET_F("numM="));
//   //   oappendi(usermods.getModCount());
//   //   oappend(";");
//   //   sappend('v',SET_F("SDA"),i2c_sda);
//   //   sappend('v',SET_F("SCL"),i2c_scl);
//   //   sappend('v',SET_F("MOSI"),spi_mosi);
//   //   sappend('v',SET_F("MISO"),spi_miso);
//   //   sappend('v',SET_F("SCLK"),spi_sclk);
//   //   oappend(SET_F("addInfo('SDA','"));  oappendi(HW_PIN_SDA);      oappend(SET_F("');"));
//   //   oappend(SET_F("addInfo('SCL','"));  oappendi(HW_PIN_SCL);      oappend(SET_F("');"));
//   //   oappend(SET_F("addInfo('MOSI','")); oappendi(HW_PIN_DATASPI);  oappend(SET_F("');"));
//   //   oappend(SET_F("addInfo('MISO','")); oappendi(HW_PIN_MISOSPI);  oappend(SET_F("');"));
//   //   oappend(SET_F("addInfo('SCLK','")); oappendi(HW_PIN_CLOCKSPI); oappend(SET_F("');"));
//   //   usermods.appendConfigData();
//   // }

//   // if (subPage == SUBPAGE_UPDATE) // update
//   // {
//   //   sappends('m',SET_F("(\"sip\")[0]"),(char*)F("WLED "));
//   //   olen -= 2; //delete ";
//   //   oappend(versionString);
//   //   oappend(SET_F("<br>("));
//   //   #if defined(ARDUINO_ARCH_ESP32)
//   //   oappend(ESP.getChipModel());
//   //   #else
//   //   oappend("esp8266");
//   //   #endif
//   //   oappend(SET_F(" build "));
//   //   oappendi(VERSION);
//   //   oappend(SET_F(")\";"));
//   // }

//   // if (subPage == SUBPAGE_2D) // 2D matrices
//   // {
//   //   sappend('v',SET_F("SOMP"),isMatrix);
//   //   #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
//   //   oappend(SET_F("maxPanels=")); oappendi(WLED_MAX_PANELS); oappend(SET_F(";"));
//   //   oappend(SET_F("resetPanels();"));
//   //   if (isMatrix) {
//   //     if(panels>0){
//   //       sappend('v',SET_F("PW"),panel[0].width); //Set generator Width and Height to first panel size for convenience
//   //       sappend('v',SET_F("PH"),panel[0].height);
//   //     }
//   //     sappend('v',SET_F("MPC"),panels);
//   //     // panels
//   //     for (uint8_t i=0; i<panels; i++) {
//   //       char n[5];
//   //       oappend(SET_F("addPanel("));
//   //       oappend(itoa(i,n,10));
//   //       oappend(SET_F(");"));
//   //       char pO[8] = { '\0' };
//   //       snprintf_P(pO, 7, PSTR("P%d"), i);       // MAX_PANELS is 64 so pO will always only be 4 characters or less
//   //       pO[7] = '\0';
//   //       uint8_t l = strlen(pO);
//   //       // create P0B, P1B, ..., P63B, etc for other PxxX
//   //       pO[l] = 'B'; sappend('v',pO,panel[i].bottomStart);
//   //       pO[l] = 'R'; sappend('v',pO,panel[i].rightStart);
//   //       pO[l] = 'V'; sappend('v',pO,panel[i].vertical);
//   //       pO[l] = 'S'; sappend('c',pO,panel[i].serpentine);
//   //       pO[l] = 'X'; sappend('v',pO,panel[i].xOffset);
//   //       pO[l] = 'Y'; sappend('v',pO,panel[i].yOffset);
//   //       pO[l] = 'W'; sappend('v',pO,panel[i].width);
//   //       pO[l] = 'H'; sappend('v',pO,panel[i].height);
//   //     }
//   //   }
//   //   #else
//   //   oappend(SET_F("gId(\"somp\").remove(1);")); // remove 2D option from dropdown
//   //   #endif
//   }
// }

// #endif // ENABLE_FEATURE_LIGHTING__WEBUI__XML_API





void mAnimatorLight::handleUpload(AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data, size_t len, bool final) {
  // if (!correctPIN) {
  //   if (final) request->send(500, "text/plain", FPSTR(s_unlock_cfg));
  //   return;
  // }
  if (!index) {
    String finalname = filename;
    if (finalname.charAt(0) != '/') {
      finalname = '/' + finalname; // prepend slash if missing
    }

    request->_tempFile = FILE_SYSTEM.open(finalname, "w");
    DEBUG_PRINT(F("Uploading "));
    DEBUG_PRINTLN(finalname);
    if (finalname.equals("/presets.json"))
    { 
      // presetsModifiedTime = toki.second();
    }
  }
  if (len) {
    request->_tempFile.write(data,len);
  }
  if (final) {
    request->_tempFile.close();
    if (filename.indexOf(F("cfg.json")) >= 0) { // check for filename with or without slash
      doReboot = true;
      request->send(200, "text/plain", F("Configuration restore successful.\nRebooting..."));
    } else {
      if (filename.indexOf(F("palette")) >= 0 && filename.indexOf(F(".json")) >= 0)
      {
        // loadCustomPalettes();
      }
      request->send(200, "text/plain", F("File Uploaded!"));
    }
    tkr_web->cacheInvalidate++;
  }
}



void mAnimatorLight::setPaletteColors(JsonArray json, CRGBPalette16 palette)
{
    for (int i = 0; i < 16; i++) {
      JsonArray colors =  json.createNestedArray();
      CRGB color = palette[i];
      colors.add(i<<4);
      colors.add(color.red);
      colors.add(color.green);
      colors.add(color.blue);
    }
}


void mAnimatorLight::serializePalettes(JsonObject root, int page)
{
  #ifdef ESP8266
  int itemPerPage = 5;
  #else
  int itemPerPage = 8;
  #endif

  bool flag_request_is_for_full_visual_output = true;

  int palettesCount = mPaletteI->GetPaletteListLength(); // includes the dynamic!
  int customPalettes = tkr_anim->customPalettes.size();

  int maxPage = (palettesCount + customPalettes - 1) / itemPerPage;
  if (page > maxPage) page = maxPage;

  int start = itemPerPage * page;
  int end = start + itemPerPage;
  if (end > palettesCount + customPalettes) end = palettesCount + customPalettes;

  root[F("m")] = maxPage; // inform caller how many pages there are
  JsonObject palettes = root.createNestedObject("p");
  JsonObject palettes_style = root.createNestedObject("s"); // Could be extended to encode other useful info

  uint8_t encoded_gradient = 0;

  /**
   * @brief
   * Start by sending the current palette loaded
   */
  for (int palette_id = start; palette_id < end; palette_id++)
  {
    bool palette_display_as_banded_gradient = false;

    #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
    ALOG_INF(PSTR("i=%d|p%d|m%d"), palette_id, page, maxPage);
    ALOG_INF(PSTR("p=%d|s%d|e%d"), palette_id, start, end);
    #endif

    /**
     * @brief
     * Static CRGBPalette16 palettes are now all stored as indexed gradients in
     * gGradientPalettes[] and are read directly below for WebUI serialization.
     *
     * They therefore do not need to be expanded into the segment's loaded
     * CRGBPalette16 simply to generate their preview.
     *
     * All other palette types retain the existing LoadPalette() behaviour.
     */
    const bool static_crgb16 =
      (palette_id >= mPalette::PALETTELIST_STATIC_CRGBPALETTE16__RAINBOW_COLOUR__ID) &&
      (palette_id < mPalette::PALETTELIST_STATIC_CRGBPALETTE16__LENGTH__ID);

    if (!static_crgb16)
    {
      DEBUG_LINE_HERE_TRACE

      #ifndef ENABLE_DEVFEATURE_LIGHTING__CRITICAL_DISABLE_LOAD_PALETTE
      SEGMENT.LoadPalette(palette_id); // Assume segment 1 exists, and use it to load all palettes. Effect should reset to active palette in main loop. Or here, have it then flip back. Though this may cause flickering midanimation. Animation may also need paused on esp32.
      #endif

      DEBUG_LINE_HERE_TRACE
    }

    uint16_t colours_in_palette = static_crgb16 ? 0 : SEGMENT.palette_loaded->colours_in_palette; // GetNumberOfColoursInUNLOADEDPalette(palette_id);

    #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
    ALOG_INF(PSTR("colours_in_palette[%d]=%d"), palette_id, colours_in_palette);
    #endif

    JsonArray curPalette_obj = palettes.createNestedArray(String(palette_id));
    JsonObject curPalette_s_obj = palettes_style.createNestedObject(String(palette_id));

    /**
     * @brief
     * Static CRGBPalette16 palettes are stored in flash as compact indexed
     * gradients. Read the original gradient control points directly rather than
     * serializing the expanded 16-entry runtime CRGBPalette16.
     *
     * This preserves the original gradient positions and avoids unnecessary
     * palette expansion for WebUI preview generation.
     */
    if (static_crgb16)
    {
      uint16_t adjusted_id = palette_id - mPalette::PALETTELIST_STATIC_CRGBPALETTE16__RAINBOW_COLOUR__ID;
      const byte* gradient_ptr = (const byte*)pgm_read_dword(&(gGradientPalettes[adjusted_id]));

      /**
       * @brief
       * Each gradient entry is:
       *
       *   index, red, green, blue
       *
       * and every valid gradient terminates with an index of 255.
       *
       * Read each entry directly from PROGMEM until that terminal entry rather
       * than blindly copying 72 bytes from potentially much smaller definitions.
       */
      uint16_t count = 0;

      while (count < 18)
      {
        const uint16_t offset = count * 4;

        TRGBGradientPaletteEntryUnion u;
        u.index = pgm_read_byte(gradient_ptr + offset + 0);
        u.r = pgm_read_byte(gradient_ptr + offset + 1);
        u.g = pgm_read_byte(gradient_ptr + offset + 2);
        u.b = pgm_read_byte(gradient_ptr + offset + 3);

        JsonArray colors = curPalette_obj.createNestedArray();
        colors.add(u.index);
        colors.add(u.r);
        colors.add(u.g);
        colors.add(u.b);

        count++;

        if (u.index == 255) {
          break;
        }
      }

      #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
      ALOG_DBM(PSTR("palette_id%d,count=%d"), palette_id, count);
      #endif

      palette_display_as_banded_gradient = false;
    }
    else
    {
      DEBUG_LINE_HERE_TRACE
      palette_display_as_banded_gradient = false;

      encoded_gradient = 0;

      uint32_t color;

      #ifdef ENABLE_FEATURE_WATCHDOG_TIMER
      WDT_Reset();
      #endif

      /******************************************************************************************************************************************
       * Generate RGB Colours *******************************************************************************************************************
       ******************************************************************************************************************************************/

      // Handle RGBCCT color palettes
      if (
        palette_id >= mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_01__ID &&
        palette_id < mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_LENGTH__ID
      )
      {
        DEBUG_LINE_HERE_TRACE

        const char* color_id = nullptr;

        switch (palette_id)
        {
          case mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_01__ID: color_id = "c1"; break;
          case mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_02__ID: color_id = "c2"; break;
          case mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_03__ID: color_id = "c3"; break;
          case mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_04__ID: color_id = "c4"; break;
          case mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_05__ID: color_id = "c5"; break;
        }

        if (color_id) {
          curPalette_obj.add(color_id);
        }
      }

      // Handle CRGBPalette16 paired palettes
      else if (
        palette_id >= mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_TWO_12__ID &&
        palette_id < mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__LENGTH__ID
      )
      {
        DEBUG_LINE_HERE_TRACE

        const char* color_ids[] = {"c1", "c2", "c3", "c4", "c5"};
        int color_count = 0;

        switch (palette_id)
        {
          case mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_TWO_12__ID:
            color_count = 2;
          break;

          case mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_THREE_123__ID:
            color_count = 3;
          break;

          case mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_FOUR_1234__ID:
            color_count = 4;
          break;

          case mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_FIVE_12345__ID:
            color_count = 5;
          break;

          case mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_REPEATED_ACTIVE__ID:
            color_count = 5;

            for (int repeat = 0; repeat < 3; ++repeat) { // Repeat active colors three times
              for (int i = 0; i < color_count; ++i) {
                curPalette_obj.add(color_ids[i]);
              }
            }

            curPalette_obj.add("c5"); // Add one more "c5" as required
          break;
        }

        // Add the color IDs according to the count
        for (int i = 0; i < color_count; ++i)
        {
          curPalette_obj.add(color_ids[i]);

          if (palette_id == mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_TWO_12__ID) {
            curPalette_obj.add(color_ids[i]); // Add the same color twice for the "two" palette
          }
        }
      }

      // Handle random hue palettes
      else if (
        palette_id >= mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__RANDOMISE_COLOURS_01__ID &&
        palette_id < mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__LENGTH__ID
      )
      {
        // Add "r" for random color-based palettes
        for (int i = 0; i < 4; ++i) {
          curPalette_obj.add("r");
        }
      }

      /**
       * @brief Palettes that the RGB data should be retrived
       **/
      else
      {
        DEBUG_LINE_HERE_TRACE

        #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
        ALOG_DBM(PSTR(DEBUG_INSERT_PAGE_BREAK "palette_id=%d"), palette_id);
        #endif

        // ------------------------------------------------------------------
        // PROCEDURAL palette preview
        //
        // Procedural palettes have no stored colour count. The preview only
        // needs enough evenly-spaced samples to show the generated gradient.
        // Actual colour generation remains inside the palette getter.
        // ------------------------------------------------------------------
        if (palette_id == mPalette::PALETTELIST_PROCEDURAL__COLOUR_WHEEL__ID) {
          colours_in_palette = 16;
        }

        // ------------------------------------------------------------------
        // LIVE palette preview override: force 5 slots for segcol cycling
        // ------------------------------------------------------------------
        if (
          palette_id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_IMMEDIATE_01__ID ||
          palette_id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_BLENDING_02__ID
        ) {
          colours_in_palette = 5;
        }

        if (
          palette_id == mPalette::PALETTELIST_DYNAMIC__TIMEREACTIVE__SEGMENT_COLOUR__MINUTE_BLEND__ID ||
          palette_id == mPalette::PALETTELIST_DYNAMIC__TIMEREACTIVE__SEGMENT_COLOUR__HOUR_BLEND__ID ||
          palette_id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__WHITE_COLOUR_TEMPERATURE_01__ID
        ) {
          colours_in_palette = 2;
        }


        for (int j = 0; j < colours_in_palette; j++)
        {
          DEBUG_LINE_HERE_TRACE

          JsonArray colors = curPalette_obj.createNestedArray();

          /**
           * @brief
           * Load/sample the requested palette colour.
           *
           * PALETTE_MODE__FORCE_DISCRETE is used here because the WebUI data
           * represents the palette's basic colour/control points. The browser
           * decides whether those points are then rendered as a smooth gradient
           * or discrete bands using curPalette_s_obj["bg"] below.
           *
           * Procedural palettes are the exception: j is converted below into an
           * evenly-spaced 0-255 index so the preview spans the full procedure.
           */
          uint16_t palette_sample_index = j;

          if (
            palette_id == mPalette::PALETTELIST_PROCEDURAL__COLOUR_WHEEL__ID &&
            colours_in_palette > 1
          ) {
            palette_sample_index = map(j, 0, colours_in_palette - 1, 0, 255);
          }

          color = GetPaletteColour_WithTemporaryLoad(
            palette_id,
            palette_sample_index,
            PALETTE_SPAN_OFF,
            PALETTE_WRAP_HARDEDGE,
            PALETTE_MODE__FORCE_DISCRETE, // "PALETTE_MODE__FORCE_DISCRETE" should be the only thing to get the basic colors, without gradients
            &encoded_gradient,
            flag_request_is_for_full_visual_output
          );

          #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
          Serial.print("++++++++++++++++++++++++++++++++++++++++++++++encoded_gradient: ");
          Serial.println(encoded_gradient);
          Serial.flush();
          ALOG_INF(PSTR("unload col %d,%d,%d"), (uint8_t)R(color), (uint8_t)G(color), (uint8_t)B(color));
          #endif

          // Handle the encoded gradient
          if (encoded_gradient > 0)
          {
            // Gradient exists, use the encoded value directly
            colors.add(encoded_gradient);
          }
          else
          {
            // If encoded gradient is 0, map j to create a smooth gradient
            if (colours_in_palette > 1)
            {
              /*
              Issue with Scaling Using colours_in_palette:
                If you scale directly with colours_in_palette (i.e., mapping 0 to 255 across the range 0 to colours_in_palette), you end up with the following issue:
                  You divide the range 0-255 into colours_in_palette equal segments.
                  However, the last color in the palette, when mapped, gets placed beyond 255 (or at the last position), meaning it effectively doesn’t get visualized properly, and the gradient appears to be missing the final color.
              Correct Scaling Using colours_in_palette - 1:
                When you use colours_in_palette - 1:
                  You ensure that the entire range of colors, including the first and last, is properly displayed.
                  The colors will be evenly distributed from 0 to 255, and the last color will correctly align with 255.
              */
              colors.add(map(j, 0, colours_in_palette - 1, 0, 255));
            }
            else
            {
              // If there's only one color, just add a default index
              colors.add(0); // Add a base index for a single-color palette
            }
          }

          // Add the RGB color components
          colors.add(R(color));
          colors.add(G(color));
          colors.add(B(color));

          #ifdef ENABLE_DEBUGFEATURE_LIGHT__PALETTE_RELOAD_LOGGING
          ALOG_DBM(PSTR("j=%d,encoded_gradient=%d,rgb=%d,%d,%d"), j, encoded_gradient, R(color), G(color), B(color));
          #endif
        }
      }

    } // end CSL colours


    /******************************************************************************************************************************************
     * Generate Preview as Gradient or Discrete ***********************************************************************************************
     ******************************************************************************************************************************************/

    if (
      palette_id >= mPalette::PALETTELIST_STATIC__COLOURFUL_DEFAULT__ID &&
      palette_id < mPalette::PALETTELIST_STATIC__LENGTH__ID
    )
    {
      palette_display_as_banded_gradient = true; // Assume banded by default

      uint16_t adjusted_id = palette_id - mPalette::PALETTELIST_STATIC__COLOURFUL_DEFAULT__ID;
      mPalette::PALETTE_DATA* ptr = &mPaletteI->static_palettes[adjusted_id];

      if (ptr->encoding.index_gradient) {
        palette_display_as_banded_gradient = false; // Use gradient if index_gradient is set
      }
    }

    else if (
      palette_id >= mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_01__ID &&
      palette_id < mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_LENGTH__ID
    )
    {
      palette_display_as_banded_gradient = false; // No gradient for segment palettes
    }

    else if (
      palette_id >= mPalette::PALETTELIST_STATIC_CRGBPALETTE16__RAINBOW_COLOUR__ID &&
      palette_id < mPalette::PALETTELIST_STATIC_CRGBPALETTE16__LENGTH__ID
    ){
      palette_display_as_banded_gradient = false; // Static CRGBPalette16 palettes use gradients
    }

    else if (
      palette_id >= mPalette::PALETTELIST_PROCEDURAL__COLOUR_WHEEL__ID &&
      palette_id < mPalette::PALETTELIST_PROCEDURAL__LENGTH__ID
    ){
      palette_display_as_banded_gradient = false; // Procedural colour wheel is displayed as a continuous gradient
    }

    else if (
      palette_id >= mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__RANDOMISE_COLOURS_01__ID &&
      palette_id < mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__LENGTH__ID
    ){
      palette_display_as_banded_gradient = false; // These palettes use gradients
    }

    else if (palette_id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_IMMEDIATE_01__ID) {
      palette_display_as_banded_gradient = true;
    }

    else if (palette_id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_BLENDING_02__ID) {
      palette_display_as_banded_gradient = false;
    }

    // Custom Palettes
    else if (
      palette_id >= mPalette::PALETTELIST_LENGTH_OF_PALETTES_IN_FLASH_THAT_ARE_NOT_USER_DEFINED &&
      palette_id < mPaletteI->GetPaletteListLength()
    ){
      uint16_t adjusted_id = palette_id - mPalette::PALETTELIST_LENGTH_OF_PALETTES_IN_FLASH_THAT_ARE_NOT_USER_DEFINED;

      palette_display_as_banded_gradient = true; // Assume banded for custom palettes

      if (mPaletteI->custom_palettes[adjusted_id].encoding.index_gradient) {
        palette_display_as_banded_gradient = false; // Use gradient if index_gradient is set
      }
    }

    // Set the background type based on gradient detection
    curPalette_s_obj["bg"] = palette_display_as_banded_gradient ? "B" : "L";
  }
}



#if defined(ESP32) && defined(ENABLE_DEVFEATURE_LIGHTS__WEBUI_PALETTES_DETACHED_FREERTOS_TASK)
namespace {

// One on-demand job, with backpressure from the HTTP response. No persistent preview cache.
static std::atomic<bool> palettePreviewActive{false};

struct PalettePreviewJob {
  QueueHandle_t queue = xQueueCreate(4, sizeof(String*));
  std::atomic<bool> cancelled{false};
  std::atomic<bool> finished{false};
  String* current = nullptr; // owned by the response consumer
  size_t offset = 0;

  ~PalettePreviewJob() {
    delete current;
    if (queue) {
      String* record = nullptr;
      while (xQueueReceive(queue, &record, 0) == pdTRUE) delete record;
      vQueueDelete(queue);
    }
    palettePreviewActive.store(false);
  }

  bool enqueue(String* record) {
    if (!record) return false;
    const TickType_t started = xTaskGetTickCount();
    while (!cancelled.load() && (xTaskGetTickCount() - started) < pdMS_TO_TICKS(15000)) {
      if (xQueueSend(queue, &record, pdMS_TO_TICKS(20)) == pdTRUE) return true;
    }
    delete record;
    return false;
  }
};

static String* palettePreviewRecord(JsonDocument& doc) {
  if (doc.overflowed()) return nullptr;
  String* record = new(std::nothrow) String();
  if (!record) return nullptr;
  const size_t length = measureJson(doc);
  if (!record->reserve(length + 1) || serializeJson(doc, *record) != length || !record->concat('\n')) {
    delete record;
    return nullptr;
  }
  return record;
}

static void palettePreviewAddRGB(JsonArray colours, uint8_t position, uint8_t r, uint8_t g, uint8_t b) {
  JsonArray entry = colours.createNestedArray();
  entry.add(position);
  entry.add(r);
  entry.add(g);
  entry.add(b);
}

// Preview data only: never load or sample a live Segment, or use the global JSON document.
static String* makeDetachedPalettePreview(uint16_t id, const std::vector<mPalette::PALETTE_DATA>& custom) {
  const mPalette::PALETTE_DATA* packed = nullptr;
  bool banded = false;
  if (id >= mPalette::PALETTELIST_STATIC__COLOURFUL_DEFAULT__ID && id < mPalette::PALETTELIST_STATIC__LENGTH__ID) {
    const size_t index = id - mPalette::PALETTELIST_STATIC__COLOURFUL_DEFAULT__ID;
    if (index < mPaletteI->static_palettes.size()) packed = &mPaletteI->static_palettes[index];
    banded = packed && !packed->encoding.index_gradient;
  } else if (id >= mPalette::PALETTELIST_LENGTH_OF_PALETTES_IN_FLASH_THAT_ARE_NOT_USER_DEFINED) {
    const size_t index = id - mPalette::PALETTELIST_LENGTH_OF_PALETTES_IN_FLASH_THAT_ARE_NOT_USER_DEFINED;
    if (index < custom.size()) packed = &custom[index];
    banded = packed && !packed->encoding.index_gradient;
  } else if (id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__SOLID_COLOUR_OF_SKY__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__GRADIENT_COLOUR_OF_SKY__ID) {
    const size_t index = id - mPalette::PALETTELIST_DYNAMIC__COLOUR__ID_START;
    if (index < mPaletteI->dynamic_palettes.size()) packed = &mPaletteI->dynamic_palettes[index];
  }

  const uint8_t width = packed ? mPaletteI->GetEncodedColourWidth(packed->encoding) : 0;
  const size_t packedCount = width ? packed->data.size() / width : 0;
  const size_t capacityCount = packedCount > 20 ? packedCount : 20;
  DynamicJsonDocument doc(JSON_OBJECT_SIZE(3) + JSON_ARRAY_SIZE(capacityCount) +
                          capacityCount * JSON_ARRAY_SIZE(4) + 32);
  doc["id"] = id;
  JsonArray colours = doc.createNestedArray("c");
  static const char* const slots[] = {"c1", "c2", "c3", "c4", "c5"};

  if (id >= mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_01__ID &&
      id < mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_LENGTH__ID) {
    colours.add(slots[id - mPalette::PALETTELIST_SEGMENT__SEGMENT_COLOUR_01__ID]);
  } else if (id >= mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_TWO_12__ID &&
             id < mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__LENGTH__ID) {
    if (id == mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_REPEATED_ACTIVE__ID) {
      for (uint8_t i = 0; i < 15; ++i) colours.add(slots[i % 5]);
      colours.add(slots[4]);
    } else {
      const uint8_t count = id - mPalette::PALETTELIST_SEGMENT__RGBCCT_CRGBPALETTE16_PALETTES__PAIRED_TWO_12__ID + 2;
      for (uint8_t i = 0; i < count; ++i) {
        colours.add(slots[i]);
        if (count == 2) colours.add(slots[i]);
      }
    }
  } else if (id == mPalette::PALETTELIST_PROCEDURAL__COLOUR_WHEEL__ID) {
    for (uint8_t i = 0; i < 16; ++i) {
      const uint8_t position = i * 17;
      uint8_t pos = 255 - position;
      if (pos < 85) palettePreviewAddRGB(colours, position, 255 - pos * 3, 0, pos * 3);
      else if (pos < 170) { pos -= 85; palettePreviewAddRGB(colours, position, 0, pos * 3, 255 - pos * 3); }
      else { pos -= 170; palettePreviewAddRGB(colours, position, pos * 3, 255 - pos * 3, 0); }
    }
  } else if (id >= mPalette::PALETTELIST_STATIC_CRGBPALETTE16__RAINBOW_COLOUR__ID &&
             id < mPalette::PALETTELIST_STATIC_CRGBPALETTE16__LENGTH__ID) {
    const uint16_t index = id - mPalette::PALETTELIST_STATIC_CRGBPALETTE16__RAINBOW_COLOUR__ID;
    const byte* gradient = (const byte*)pgm_read_dword(&gGradientPalettes[index]);
    for (uint8_t i = 0; i < 18; ++i) {
      const byte* entry = gradient + i * 4;
      const uint8_t position = pgm_read_byte(entry);
      palettePreviewAddRGB(colours, position, pgm_read_byte(entry+1), pgm_read_byte(entry+2), pgm_read_byte(entry+3));
      if (position == 255) break;
    }
  } else if (id >= mPalette::PALETTELIST_STATIC_SINGLE_COLOUR__RED__ID &&
             id < mPalette::PALETTELIST_STATIC_SINGLE_COLOUR__LENGTH__ID) {
    const uint8_t* entry = PM_STATIC_SINGLE_COLOURS__DATA + 3 * (id - mPalette::PALETTELIST_STATIC_SINGLE_COLOUR__RED__ID);
    palettePreviewAddRGB(colours, 0, pgm_read_byte(entry), pgm_read_byte(entry+1), pgm_read_byte(entry+2));
  } else if (id >= mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__RANDOMISE_COLOURS_01__ID &&
             id < mPalette::PALETTELIST_DYNAMIC__ELASPEDTIME__CRGBPALETTE16__LENGTH__ID) {
    for (uint8_t i = 0; i < 4; ++i) colours.add("r");
  } else if (id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_IMMEDIATE_01__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_BLENDING_02__ID) {
    for (uint8_t i = 0; i < 5; ++i) colours.add(slots[i]);
    banded = id == mPalette::PALETTELIST_DYNAMIC__ELAPSEDTIME_PALIX__SEGCOLOUR_CYCLE_IMMEDIATE_01__ID;
  } else if (id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__WHITE_COLOUR_TEMPERATURE_01__ID) {
    // Illustrative warm-to-cool gradient, independent of current solar position.
    palettePreviewAddRGB(colours, 0, 255, 160, 80);
    palettePreviewAddRGB(colours, 255, 220, 235, 255);
  } else if (id == mPalette::PALETTELIST_DYNAMIC__TIMEREACTIVE__SEGMENT_COLOUR__MINUTE_BLEND__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__TIMEREACTIVE__SEGMENT_COLOUR__HOUR_BLEND__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__SEGMENT_COLOUR_BLEND_DAYTIME_01__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__SEGMENT_COLOUR_BLEND_DAWNDUSKTIME_01__ID ||
             id == mPalette::PALETTELIST_DYNAMIC__SOLAR_ELEVATION__SEGMENT_COLOUR_BLEND_NIGHTTIME_01__ID) {
    colours.add(slots[0]);
    colours.add(slots[1]);
  } else if (packed && packedCount) {
    for (size_t i = 0; i < packedCount; ++i) {
      uint8_t position = packedCount > 1 ? (i * 255) / (packedCount - 1) : 0;
      // Read the encoded RGB controls directly; no animation lookup state.
      const uint8_t* entry = packed->data.data() + i * width;
      size_t offset = 0;
      if (packed->encoding.index_gradient) position = entry[offset++];
      const uint8_t r = packed->encoding.red_enabled && offset < width ? entry[offset++] : 0;
      const uint8_t g = packed->encoding.green_enabled && offset < width ? entry[offset++] : 0;
      const uint8_t b = packed->encoding.blue_enabled && offset < width ? entry[offset++] : 0;
      palettePreviewAddRGB(colours, position, r, g, b);
    }
  }

  // Missing/uninitialised definitions still occupy their own palette ID.
  if (colours.size() == 0) palettePreviewAddRGB(colours, 0, 0, 0, 0);
  doc["bg"] = banded ? "B" : "L";
  return palettePreviewRecord(doc);
}

static void palettePreviewTask(void* argument) {
  {
    std::unique_ptr<std::shared_ptr<PalettePreviewJob>> owner(static_cast<std::shared_ptr<PalettePreviewJob>*>(argument));
    const auto job = *owner;
    owner.reset();

    // Mutable custom definitions are copied once under their writer's lock.
    // Built-in and solar source data are initialised at startup and remain read-only.
    const auto custom = mPaletteI->CopyCustomPalettesForWebUI();
    const uint16_t total = mPaletteI->GetPaletteListLength();
    StaticJsonDocument<128> marker;
    marker["total"] = total;
    bool ok = job->enqueue(palettePreviewRecord(marker));
    for (uint16_t id = 0; ok && id < total && !job->cancelled.load(); ++id) {
      ok = job->enqueue(makeDetachedPalettePreview(id, custom));
      if ((id & 15) == 15) vTaskDelay(1);
    }
    if (ok && !job->cancelled.load()) {
      marker.clear();
      marker["done"] = true;
      marker["count"] = total;
      job->enqueue(palettePreviewRecord(marker));
    }
    job->finished.store(true);
  } // release the worker's ownership before deleting its FreeRTOS task
  vTaskDelete(nullptr);
}

static void serveDetachedPalettePreviews(AsyncWebServerRequest* request) {
  if (palettePreviewActive.exchange(true)) {
    request->send(503, "application/json", "{\"error\":\"Palette preview busy\"}");
    return;
  }

  auto* raw = new(std::nothrow) PalettePreviewJob();
  if (!raw) {
    palettePreviewActive.store(false);
    request->send(503, "application/json", "{\"error\":\"Palette preview allocation failed\"}");
    return;
  }
  const std::shared_ptr<PalettePreviewJob> job(raw);
  auto* argument = new(std::nothrow) std::shared_ptr<PalettePreviewJob>(job);
  if (!job->queue || !argument || xTaskCreate(palettePreviewTask, "PaletteWebUI", 6144, argument, 1, nullptr) != pdPASS) {
    delete argument;
    request->send(503, "application/json", "{\"error\":\"Palette preview task unavailable\"}");
    return;
  }

  request->onDisconnect([job]() { job->cancelled.store(true); });
  request->sendChunked("application/x-ndjson", [job](uint8_t* data, size_t len, size_t) -> size_t {
    size_t written = 0;
    while (len) {
      if (!job->current) {
        if (xQueueReceive(job->queue, &job->current, 0) != pdTRUE) {
          // Recheck the queue after observing finished: the producer may have
          // published its last record just after the first receive attempt.
          if (!job->finished.load()) return written ? written : RESPONSE_TRY_AGAIN;
          if (xQueueReceive(job->queue, &job->current, 0) != pdTRUE) return written;
        }
        job->offset = 0;
      }
      const size_t remaining = job->current->length() - job->offset;
      const size_t count = len < remaining ? len : remaining;
      memcpy(data, job->current->c_str() + job->offset, count);
      data += count;
      len -= count;
      written += count;
      job->offset += count;
      if (job->offset == job->current->length()) {
        delete job->current;
        job->current = nullptr;
      }
    }
    return written ? written : RESPONSE_TRY_AGAIN;
  });
}

} // namespace
#endif


void mAnimatorLight::serializeNetworks(JsonObject root)
{
  JsonArray networks = root.createNestedArray(F("networks"));
  int16_t status = WiFi.scanComplete();

  switch (status) {
    case WIFI_SCAN_FAILED:
      WiFi.scanNetworks(true);
      return;
    case WIFI_SCAN_RUNNING:
      return;
  }

  for (int i = 0; i < status; i++) {
    JsonObject node = networks.createNestedObject();
    node["ssid"]    = WiFi.SSID(i);
    node["rssi"]    = WiFi.RSSI(i);
    node["bssid"]   = WiFi.BSSIDstr(i);
    node["channel"] = WiFi.channel(i);
    node["enc"]     = WiFi.encryptionType(i);
  }

  WiFi.scanDelete();

  if (WiFi.scanComplete() == WIFI_SCAN_FAILED) {
    WiFi.scanNetworks(true);
  }
}



// void  mAnimatorLight::serializeNodes(JsonObject root)
// {
//   JsonArray nodes = root.createNestedArray("nodes");

//   for (NodesMap::iterator it = Nodes.begin(); it != Nodes.end(); ++it)
//   {
//     if (it->second.ip[0] != 0)
//     {
//       JsonObject node = nodes.createNestedObject();
//       node[F("name")] = it->second.nodeName;
//       node["type"]    = it->second.nodeType;
//       node["ip"]      = it->second.ip.toString();
//       node[F("age")]  = it->second.age;
//       node[F("vid")]  = it->second.build;
//     }
//   }
// }
void mAnimatorLight::serializeNodes(JsonObject root)
{
  JsonArray nodes = root.createNestedArray("nodes");

#if defined(ESP32) && defined(USE_DISCOVERY)

  const int count = MDNS.queryService("pulsar", "tcp");

  ALOG_DBG(PSTR("PulSar mDNS nodes found: %d"), count);

  for (int i = 0; i < count; i++)
  {
    const String hostname = MDNS.hostname(i);
    const IPAddress ip = MDNS.IP(i);

    if (hostname.length() == 0) continue;
    if ((uint32_t)ip == 0) continue;

    JsonObject node = nodes.createNestedObject();

    node["name"] = hostname;
    node["ip"] = ip.toString();
    node["type"] = 0x80;
  }

#endif
}




void  mAnimatorLight::serializePins(JsonObject root)
{
  JsonArray pins = root.createNestedArray(F("pins"));
  // #ifdef ESP8266
  // constexpr int ENUM_PINS = WLED_NUM_PINS; // GPIO0-16 (A0 (17) is analog input only and always assigned to any analog input, even if set "unused") TODO: can currently not be handled
  // #else
  // constexpr int ENUM_PINS = WLED_NUM_PINS;
  // #endif
  // for (int gpio = 0; gpio < ENUM_PINS; gpio++) {
  //   bool canInput = PinManager::isPinOk(gpio, false);
  //   bool canOutput = PinManager::isPinOk(gpio, true);
  //   bool isAllocated = PinManager::isPinAllocated(gpio);
  //   // Skip pins that are neither usable nor allocated (truly unusable pins)
  //   if (!canInput && !canOutput && !isAllocated) continue;

  //   JsonObject pinObj = pins.createNestedObject();
  //   pinObj["p"] = gpio;  // pin number

  //   // Pin capabilities
  //   // Touch capability is provided by appendGPIOinfo() via d.touch
  //   uint8_t caps = 0;

  //   #ifdef ARDUINO_ARCH_ESP32
  //   if (PinManager::isAnalogPin(gpio)) caps |= PIN_CAP_ADC;

  //   // PWM on all ESP32 variants: all output pins can use ledc PWM so this is redundant
  //   //if (canOutput) caps |= PIN_CAP_PWM;

  //   // Input-only pins (ESP32 classic: GPIO34-39)
  //   if (canInput && !canOutput) caps |= PIN_CAP_INPUT_ONLY;

  //   // Bootloader/strapping pins
  //   #if defined(CONFIG_IDF_TARGET_ESP32S3)
  //   if (gpio == 0) caps |= PIN_CAP_BOOT;  // pull low to enter bootloader mode
  //   if (gpio == 45 || gpio == 46) caps |= PIN_CAP_BOOTSTRAP; // IO46 must be low to enter bootloader mode, IO45 controls flash voltage, keep low for 3.3V flash
  //   #elif defined(CONFIG_IDF_TARGET_ESP32S2)
  //   if (gpio == 0) caps |= PIN_CAP_BOOT; // pull low to enter bootloader mode
  //   if (gpio == 45 || gpio == 46) caps |= PIN_CAP_BOOTSTRAP; // IO46 must be low to enter bootloader mode, IO45 controls flash voltage, keep low for 3.3V flash
  //   #elif defined(CONFIG_IDF_TARGET_ESP32C3)
  //   if (gpio == 9) caps |= PIN_CAP_BOOT; // pull low to enter bootloader mode
  //   if (gpio == 2 || gpio == 8) caps |= PIN_CAP_BOOTSTRAP; // both GPIO2 and GPIO8 must be high to enter bootloader mode
  //   #elif defined(CONFIG_IDF_TARGET_ESP32) // ESP32 classic
  //   if (gpio == 0) caps |= PIN_CAP_BOOT; // pull low to enter bootloader mode
  //   if (gpio == 2 || gpio == 12) caps |= PIN_CAP_BOOTSTRAP; // note: if GPIO12 must be low at boot, (high=1.8V flash mode), GPIO 2 must be low or floating to enter bootloader mode
  //   #endif
  //   #else
  //   // ESP8266: GPIO 0-16 + GPIO17=A0
  //   // if (gpio < 16) caps |= PIN_CAP_PWM;  // software PWM available on all GPIO except GPIO16
  //   // ESP8266 strapping pins
  //   if (gpio == 0) caps |= PIN_CAP_BOOT;
  //   if (gpio == 2 || gpio == 15) caps |= PIN_CAP_BOOTSTRAP; // GPIO2 must be high, GPIO15 low to boot normally
  //   if (gpio == 17) caps = PIN_CAP_INPUT_ONLY | PIN_CAP_ADC; // TODO: display as A0 pin
  //   #endif

  //   pinObj["c"] = caps;  // capabilities

  //   // Add allocated status and owner
  //   pinObj["a"] = isAllocated;  // allocated status

  //   // check if this pin is used as a button (need to get button type for owner name)
  //   int buttonIndex = PinManager::getButtonIndex(gpio); // returns -1 if not a button pin, otherwise returns index in buttons array

  //   // Add owner ID and name
  //   PinOwner owner = PinManager::getPinOwner(gpio);
  //   if (isAllocated) {
  //     pinObj["o"] = static_cast<uint8_t>(owner);  // owner ID (can be used for UI lookup)
  //     pinObj["n"] = PinManager::getPinOwnerName(gpio);  // owner name (string)

  //     // Relay pin
  //     if (owner == PinOwner::Relay) {
  //       pinObj["m"] = 1;  // mode: output
  //       pinObj["s"] = digitalRead(rlyPin); // read state from hardware (digitalRead returns output state for output pins)
  //     }
  //     // Button pins, get type and state using isButtonPressed()
  //     else if (buttonIndex >= 0) {
  //       pinObj["m"] = 0;  // mode: input
  //       pinObj["t"] = buttons[buttonIndex].type; // button type
  //       pinObj["s"] = isButtonPressed(buttonIndex) ? 1 : 0;  // state

  //       // for touch buttons, get raw reading value (useful for debugging threshold)
  //       #if defined(CONFIG_IDF_TARGET_ESP32) || defined(CONFIG_IDF_TARGET_ESP32S2) || defined(CONFIG_IDF_TARGET_ESP32S3)
  //       if (buttons[buttonIndex].type == BTN_TYPE_TOUCH || buttons[buttonIndex].type == BTN_TYPE_TOUCH_SWITCH) {
  //         if (digitalPinToTouchChannel(gpio) >= 0) {
  //           #ifdef SOC_TOUCH_VERSION_2 // ESP32 S2 and S3
  //           pinObj["r"] = touchRead(gpio) >> 4; // Touch V2 returns larger values, right shift by 4 to match threshold range, see set.cpp
  //           #else
  //           pinObj["r"] = touchRead(gpio); // send raw value
  //           #endif
  //         }
  //       }
  //       #endif
  //       // for analog buttons, get raw reading value
  //       if (buttons[buttonIndex].type == BTN_TYPE_ANALOG || buttons[buttonIndex].type == BTN_TYPE_ANALOG_INVERTED) {
  //         int analogRaw = 0;
  //         #ifdef ESP8266
  //         analogRaw = analogRead(A0) >> 2;   // convert 10bit read to 8bit, ESP8266 only has one analog pin
  //         #else
  //         if (digitalPinToAnalogChannel(gpio) >= 0) {
  //           analogRaw = (analogRead(gpio)>>4); // right shift to match button value (8bit) see button.cpp
  //         }
  //         #endif
  //         if (buttons[buttonIndex].type == BTN_TYPE_ANALOG_INVERTED) analogRaw = 255 - analogRaw;
  //         pinObj["r"] = analogRaw; // send raw value
  //       }
  //     }
  //     // other allocated output pins that are simple GPIO (BusOnOff, Multi Relay, etc.) TODO: expand for other pin owners as needed
  //     else if (owner == PinOwner::BusOnOff || owner == PinOwner::UM_MultiRelay) {
  //       pinObj["m"] = 1;  // mode: output
  //       pinObj["s"] = digitalRead(gpio);  // read state from hardware (digitalRead returns output state for output pins)
  //     }
  //   }
  // }
}













// deserializes mode data string into JsonArray
void mAnimatorLight::serializeModeData(JsonArray fxdata)
{
  char lineBuffer[256];
  const uint16_t limit = getEffectIdLimit();
  for (uint16_t id = 0; id < limit; id++) {
    const int16_t i = GetEffectIndexByID(id);
    if (i < 0) { fxdata.add(""); continue; }
    strncpy_P(lineBuffer, effects.config[i], sizeof(lineBuffer) - 1);
    lineBuffer[sizeof(lineBuffer) - 1] = '\0'; // terminate string

    ALOG_DBM(PSTR("lineBuffer %d %s"), i, lineBuffer);

    if (lineBuffer[0] != 0) {
      char* dataPtr = strchr(lineBuffer, '@');
      if (dataPtr) {
#ifdef ENABLE_DEVFEATURE_LIGHTING__ADD_EFFECT_DEVSTAGE_TO_WEBUI
        // Append development stage directly to the string if within bounds
        if (i < effects.development_stage.size()) {
          uint8_t devStage = effects.development_stage[i];
          snprintf(lineBuffer + strlen(lineBuffer), sizeof(lineBuffer) - strlen(lineBuffer), "~%u", devStage);
        }
#endif
        fxdata.add(dataPtr + 1); // Add data after '@' to the JsonArray
      } else {
        fxdata.add("");
      }
    }
  }
}



// Writes a JSON-escaped string (with surrounding quotes) into dest[0..maxLen-1].
// Returns bytes written, or 0 if the buffer was too small.
static size_t writeJSONString(uint8_t* dest, size_t maxLen, const char* src) {
  size_t pos = 0;

  auto emit = [&](char c) -> bool {
    if (pos >= maxLen) return false;
    dest[pos++] = (uint8_t)c;
    return true;
  };

  if (!emit('"')) return 0;

  for (const char* p = src; *p; ++p) {
    char esc = ARDUINOJSON_NAMESPACE::EscapeSequence::escapeChar(*p);
    if (esc) {
      if (!emit('\\') || !emit(esc)) return 0;
    } else {
      if (!emit(*p)) return 0;
    }
  }

  if (!emit('"')) return 0;
  return pos;
}

// Stream positional effect metadata. A single entry may span multiple TCP chunks.
void mAnimatorLight::respondModeData(AsyncWebServerRequest* request) {
  size_t fx_index = 0;
  size_t entry_offset = 0;
  bool opened = false;
  bool closed = false;
  const uint16_t limit = getEffectIdLimit();

  request->sendChunked(FPSTR(CONTENT_TYPE_JSON),
    [fx_index, entry_offset, opened, closed, limit](uint8_t* data, size_t len, size_t) mutable {
      size_t bytes_written = 0;
      if (closed) return bytes_written;

      if (!opened && len > 0) {
        *data++ = '[';
        --len;
        ++bytes_written;
        opened = true;
      }

      char lineBuffer[256];
      // Each source byte can escape to two bytes, plus quotes and comma.
      uint8_t entry[2 * sizeof(lineBuffer) + 3];

      while (fx_index < limit && len > 0) {
        const char* config = tkr_anim->getModeData(fx_index);
        lineBuffer[0] = '\0';
        if (config) strncpy_P(lineBuffer, config, sizeof(lineBuffer)-1);
        lineBuffer[sizeof(lineBuffer)-1] = '\0';
        const char* dataPtr = strchr(lineBuffer, '@');

        const size_t prefix = fx_index ? 1 : 0;
        if (prefix) entry[0] = ',';
        const size_t entry_len = prefix + writeJSONString(entry + prefix, sizeof(entry) - prefix, dataPtr ? dataPtr + 1 : "");
        const size_t remaining = entry_len - entry_offset;
        const size_t copied = len < remaining ? len : remaining;
        memcpy(data, entry + entry_offset, copied);
        data += copied;
        len -= copied;
        bytes_written += copied;
        entry_offset += copied;

        if (entry_offset == entry_len) {
          entry_offset = 0;
          ++fx_index;
        }
      }

      if (opened && fx_index == limit && len > 0) {
        *data = ']';
        ++bytes_written;
        closed = true;
      }

      return bytes_written;
  });
}


// deserializes mode names string into JsonArray also removes effect data extensions (@...) from deserialised names
void mAnimatorLight::serializeModeNames(JsonArray arr, bool flag_get_first_name_only) 
{

  char lineBuffer[128] = {0};
  const uint16_t limit = getEffectIdLimit();
  for(uint16_t id = 0; id < limit; id++)
  {
    const int16_t i = GetEffectIndexByID(id);
    if (i < 0) { arr.add("RSVD"); continue; }
    GetFlasherFunctionNamebyID(id, lineBuffer, sizeof(lineBuffer), true);
    #ifdef ENABLE_DEVFEATURE_LIGHTING__ADD_DEVSTAGE_TO_EFFECT_NAME
    switch(effects.development_stage[i])
    {
      default:
      case 0: break; // leave when stable
      case 1: strcat_P(lineBuffer, PSTR(" (alpha)")); break;
      case 2: strcat_P(lineBuffer, PSTR(" (beta)")); break;
      case 3: strcat_P(lineBuffer, PSTR(" (dev)")); break; 
      case 4: strcat_P(lineBuffer, PSTR(" (uns)")); break; 
    }
    #endif // ENABLE_DEVFEATURE_LIGHTING__ADD_DEVSTAGE_TO_EFFECT_NAME
    // ALOG_INF(PSTR("serializeModeNames2 %d/%d %s"), i, getEffectsAmount(), lineBuffer);
    arr.add(lineBuffer);
  }

}



// #define MAX_LIVE_LEDS 256

// bool mAnimatorLight::serveLiveLeds(AsyncWebServerRequest* request, uint32_t wsClient)
// {
//   AsyncWebSocketClient * wsc = nullptr;
//   if (!request) { //not HTTP, use Websockets
//     wsc = websocket_lights->client(wsClient);
//     if (!wsc || wsc->queueLength() > 0) return false; //only send if queue free
//   }

//   unsigned used = getLengthTotal();
//   unsigned n = (used -1) /MAX_LIVE_LEDS +1; //only serve every n'th LED if count over MAX_LIVE_LEDS
// #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
//   if (isMatrix) {
//     // ignore anything behid matrix (i.e. extra strip)
//     used = Segment::maxWidth*Segment::maxHeight; // always the size of matrix (more or less than strip.getLengthTotal())
//     n = 1;
//     if (used > MAX_LIVE_LEDS) n = 2;
//     if (used > MAX_LIVE_LEDS*4) n = 4;
//   }
// #endif

//   DynamicBuffer buffer(9 + (9*(1+(used/n))) + 7 + 5 + 6 + 5 + 6 + 5 + 2);  
//   char* buf = buffer.data();      // assign buffer for oappnd() functions
//   strncpy_P(buffer.data(), PSTR("{\"leds\":["), buffer.size());
//   buf += 9; // sizeof(PSTR()) from last line

//   for (size_t i = 0; i < used; i += n)
//   {
// #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
//     if (isMatrix && n>1 && (i/Segment::maxWidth)%n) i += Segment::maxWidth * (n-1);
// #endif
//     uint32_t c = getPixelColor(i);
//     uint8_t r = R(c);
//     uint8_t g = G(c);
//     uint8_t b = B(c);
//     uint8_t w = W(c);
//     r = scale8(qadd8(w, r), getBrightness()); //R, add white channel to RGB channels as a simple RGBW -> RGB map
//     g = scale8(qadd8(w, g), getBrightness()); //G
//     b = scale8(qadd8(w, b), getBrightness()); //B
//     buf += sprintf_P(buf, PSTR("\"%06X\","), RGBW32(r,g,b,0));
//   }
//   buf--;  // remove last comma
//   buf += sprintf_P(buf, PSTR("],\"n\":%d"), n);
// #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
//   if (isMatrix) {
//     buf += sprintf_P(buf, PSTR(",\"w\":%d"), Segment::maxWidth/n);
//     buf += sprintf_P(buf, PSTR(",\"h\":%d"), Segment::maxHeight/n);
//   }
// #endif
//   (*buf++) = '}';
//   (*buf++) = 0;
  
//   if (request) {
//     request->send(200, "application/json", toString(std::move(buffer)));
//   }
//   else {
//     wsc->text(toString(std::move(buffer)));
//   }
//   return true;
// }


#define MAX_LIVE_LEDS 256

bool mAnimatorLight::serveLiveLeds(AsyncWebServerRequest* request, uint32_t wsClient)
{
  #ifdef WLED_ENABLE_WEBSOCKETS
  AsyncWebSocketClient * wsc = nullptr;
  if (!request) { //not HTTP, use Websockets
    wsc = websocket_lights->client(wsClient);
    if (!wsc || wsc->queueLength() > 0) return false; //only send if queue free
  }
  #endif

  unsigned used = getLengthTotal();
  unsigned n = (used -1) /MAX_LIVE_LEDS +1; //only serve every n'th LED if count over MAX_LIVE_LEDS
#ifndef WLED_DISABLE_2D
  if (isMatrix) {
    // ignore anything behid matrix (i.e. extra strip)
    used = Segment::maxWidth*Segment::maxHeight; // always the size of matrix (more or less than strip.getLengthTotal())
    n = 1;
    if (used > MAX_LIVE_LEDS) n = 2;
    if (used > MAX_LIVE_LEDS*4) n = 4;
  }
#endif

  DynamicBuffer buffer(9 + (9*(1+(used/n))) + 7 + 5 + 6 + 5 + 6 + 5 + 2);  
  char* buf = buffer.data();      // assign buffer for oappnd() functions
  strncpy_P(buffer.data(), PSTR("{\"leds\":["), buffer.size());
  buf += 9; // sizeof(PSTR()) from last line

  for (size_t i = 0; i < used; i += n)
  {
#ifndef WLED_DISABLE_2D
    if (isMatrix && n>1 && (i/Segment::maxWidth)%n) i += Segment::maxWidth * (n-1);
#endif
    uint32_t c = getPixelColor(i);
    uint8_t r = R(c);
    uint8_t g = G(c);
    uint8_t b = B(c);
    uint8_t w = W(c);
    r = scale8(qadd8(w, r), getBrightness()); //R, add white channel to RGB channels as a simple RGBW -> RGB map
    g = scale8(qadd8(w, g), getBrightness()); //G
    b = scale8(qadd8(w, b), getBrightness()); //B
    buf += sprintf_P(buf, PSTR("\"%06X\","), RGBW32(r,g,b,0));
  }
  buf--;  // remove last comma
  buf += sprintf_P(buf, PSTR("],\"n\":%d"), n);
#ifndef WLED_DISABLE_2D
  if (isMatrix) {
    buf += sprintf_P(buf, PSTR(",\"w\":%d"), Segment::maxWidth/n);
    buf += sprintf_P(buf, PSTR(",\"h\":%d"), Segment::maxHeight/n);
  }
#endif
  (*buf++) = '}';
  (*buf++) = 0;
  
  if (request) {
    request->send(200, FPSTR(CONTENT_TYPE_JSON), toString(std::move(buffer)));
  }
  #ifdef WLED_ENABLE_WEBSOCKETS
  else {
    wsc->text(toString(std::move(buffer)));
  }
  #endif  
  return true;
}

// Global buffer locking response helper class (to make sure lock is released when AsyncJsonResponse is destroyed)
class LockedJsonResponse: public AsyncJsonResponse {
  bool _holding_lock;
  public:
  // WARNING: constructor assumes requestJSONBufferLock() was successfully acquired externally/prior to constructing the instance
  // Not a good practice with C++. Unfortunately AsyncJsonResponse only has 2 constructors - for dynamic buffer or existing buffer,
  // with existing buffer it clears its content during construction
  // if the lock was not acquired (using JSONBufferGuard class) previous implementation still cleared existing buffer
  inline LockedJsonResponse(JsonDocument* doc, bool isArray) : AsyncJsonResponse(doc, isArray), _holding_lock(true) {};

  virtual size_t _fillBuffer(uint8_t *buf, size_t maxLen) { 
    size_t result = AsyncJsonResponse::_fillBuffer(buf, maxLen);
    // Release lock as soon as we're done filling content
    if (((result + _sentLength) >= (_contentLength)) && _holding_lock) {
      tkr_jsona->releaseJSONBufferLock();
      _holding_lock = false;
    }
    return result;
  }

  // destructor will remove JSON buffer lock when response is destroyed in AsyncWebServer
  virtual ~LockedJsonResponse() { if (_holding_lock) tkr_jsona->releaseJSONBufferLock(); };
};


void mAnimatorLight::serveJson(AsyncWebServerRequest* request)
{

  enum class json_target {
    all, state, info, state_info, nodes, effects, palettes, networks, config, pins
  };
  json_target subJson = json_target::all;
  
  const String& url = request->url();
  if      (url.indexOf("state") > 0) subJson = json_target::state;
  else if (url.indexOf("info")  > 0) subJson = json_target::info;
  else if (url.indexOf("si")    > 0) subJson = json_target::state_info;
  else if (url.indexOf("nodes") > 0) subJson = json_target::nodes;
  else if (url.indexOf("eff")   > 0) subJson = json_target::effects;
  else if (url.indexOf("palx") > 0) {
    #if defined(ESP32) && defined(ENABLE_DEVFEATURE_LIGHTS__WEBUI_PALETTES_DETACHED_FREERTOS_TASK)
    if (request->hasParam("stream") && request->getParam("stream")->value() == "1") {
      serveDetachedPalettePreviews(request);
      return;
    }
    #endif
    subJson = json_target::palettes;
  }
  else if (url.indexOf("fxda")  > 0) { respondModeData(request); return; }
  else if (url.indexOf("net")   > 0) subJson = json_target::networks;
  else if (url.indexOf(F("cfg"))   > 0) subJson = json_target::config;
  else if (url.indexOf(F("pins"))  > 0) subJson = json_target::pins;
  else if (url.indexOf("live")  > 0) { 
    serveLiveLeds(request);
    return;
  }
  else if (url.indexOf("pal") > 0) { // "/json/palettes" - names only (flat array)
    // Build JSON into a local String to avoid races with the global tkr_jsona buffer
    String out;
    out.reserve(64 + 24 * mPaletteI->GetPaletteListLength()); // rough reserve

    out += '[';

    char nameBuf[96];
    bool first = true;
    const bool firstNameOnly = true; // keep your current behavior

    for (uint16_t i = 0; i < mPaletteI->GetPaletteListLength(); i++) {
      GetPaletteNameByID(i, nameBuf, sizeof(nameBuf));
      if (firstNameOnly) {
        if (char* p = strchr(nameBuf, PALETTE_MULTIPLE_NAME_DELIMETER)) *p = '\0';
      }

      // minimal JSON string escape (quotes + backslashes); names are simple, but be safe
      String nm; nm.reserve(strlen(nameBuf) + 8);
      for (const char* s = nameBuf; *s; ++s) {
        char c = *s;
        if (c == '\"' || c == '\\') { nm += '\\'; nm += c; }
        else                         { nm += c; }
      }

      if (!first) out += ',';
      first = false;
      out += '\"'; out += nm; out += '\"';
    }

    out += ']';

    // Creating ETAGs which differ on a fresh compile, forcing palettes to be reloaded on first webpage load
    char etag[32];
    tkr_web->generateEtag(etag, (uint16_t)json_target::palettes);
    AsyncWebServerResponse* resp = request->beginResponse(200, "application/json", out);
    resp->addHeader(F("ETag"), etag);
    request->send(resp);

    return;
  }
  else if (url.length() > 6) { //not just /json
    request->send(501, "application/json", F("{\"error\":\"Not implemented\"}"));
    return;
  }

  if (!tkr_jsona->requestJSONBufferLock(JSON_LOCK_SERVEJSON)) {
    request->send(503, "application/json", F("{\"error\":3}"));
    return;
  }

  // releaseJSONBufferLock() will be called when "response" is destroyed (from AsyncWebServer)
  // make sure you delete "response" if no "request->send(response);" is made
  LockedJsonResponse *response = new LockedJsonResponse(tkr_jsona->pDoc, subJson==json_target::effects); // will clear and convert JsonDocument into JsonArray if necessary



  JsonVariant lDoc = response->getRoot();

  switch (subJson)
  {
    case json_target::state:
      serializeState(lDoc);     break;
    case json_target::info:
      serializeInfo(lDoc);        break;
    case json_target::nodes:
      serializeNodes(lDoc); break;
    case json_target::palettes:
      serializePalettes(lDoc, request->hasParam("page") ? request->getParam("page")->value().toInt() : 0);     break;
    case json_target::effects:
      serializeModeNames(lDoc);     break;
    case json_target::networks:
      serializeNetworks(lDoc);     break;      
    case json_target::config:
      serializeConfig(lDoc);     break;
    case json_target::pins:
      serializePins(lDoc); break;      
    case json_target::state_info:
    case json_target::all:
      JsonObject state = lDoc.createNestedObject("state");
      serializeState(state);
      JsonObject info = lDoc.createNestedObject("info");
      serializeInfo(info);
      if (subJson == json_target::all)
      {
        JsonArray effects = lDoc.createNestedArray(F("effects"));
        serializeModeNames(effects);

        tkr_anim->force_update(); // New data in, so we should update

        bool flag_get_first_name_only = true;        
        char lineBuffer[100] = {0};
        JsonArray pal = lDoc.createNestedArray(F("palettes"));
        for(uint16_t i = 0; i < mPaletteI->GetPaletteListLength(); i++)
        {
          GetPaletteNameByID(i, lineBuffer, sizeof(lineBuffer));
          if(flag_get_first_name_only)
          {    
            char* dataPtr = strchr(lineBuffer,'|');
            if (dataPtr) *dataPtr = 0; // replace name dividor with null termination early
            // Serial.println(lineBuffer);
          }
          pal.add(lineBuffer);
        }

      }
      lDoc["m"] = lDoc.memoryUsage(); // JSON buffer usage, for remote debugging
  }

  #ifdef ENABLE_DEBUG__JSON_BUFFER_LOCKS
  ALOG_DBG(PSTR("JSON buffer size: %u for request: %d\n"), lDoc.memoryUsage(), subJson);
  #endif
  
  size_t len = response->setLength();
  ALOG_DBG(PSTR("JSON content length: %d"), len);

  request->send(response);
  tkr_jsona->releaseJSONBufferLock();
}


void mAnimatorLight::serveSettingsJS(AsyncWebServerRequest* request)
{

  ALOG_INF(PSTR("serveSettingsJS url %s"), request->url().c_str());

  static const char _common_js[] PROGMEM = "/lights/common.js";
  if (request->url().indexOf(FPSTR(_common_js)) > 0) {
    tkr_web->handleStaticContent(request, FPSTR(_common_js), 200, FPSTR(CONTENT_TYPE_JAVASCRIPT), JS_common, JS_common_length);
    return;
  }
  
  byte subPage = request->arg(F("p")).toInt();
  if (subPage > 10) {
    request->send_P(501, FPSTR(CONTENT_TYPE_JAVASCRIPT), PSTR("alert('Settings for this request are not implemented.');"));
    return;
  }
  // if (subPage > 0 && !correctPIN && strlen(settingsPIN)>0) {
  //   request->send_P(401, FPSTR(CONTENT_TYPE_JAVASCRIPT), PSTR("alert('PIN incorrect.');"));
  //   return;
  // }
  
  AsyncResponseStream *response = request->beginResponseStream(FPSTR(CONTENT_TYPE_JAVASCRIPT));
  response->addHeader(F("Cache-Control"), F("no-store"));
  response->addHeader(F("Expires"), F("0"));

  response->print(F("function GetV(){var d=document;"));
  getSettingsJS(subPage, *response);
  response->print(F("}"));
  request->send(response);

}


void mAnimatorLight::serveSettings(AsyncWebServerRequest* request, bool post)
{
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  if (post && Installation_IsActive()) { request->send(409, "text/plain", "Installation mode active"); return; }
  #endif
  byte subPage = 0, originalSubPage = 0;
  const String& url = request->url();

  if (url.indexOf("sett") >= 0)
  {
    if      (url.indexOf(".js")  > 0) subPage = SUBPAGE_JS;
    else if (url.indexOf(".css") > 0) subPage = SUBPAGE_CSS;
    else if (url.indexOf("wifi") > 0) subPage = SUBPAGE_WIFI;
    else if (url.indexOf("leds") > 0) subPage = SUBPAGE_LEDS;
    else if (url.indexOf("ui")   > 0) subPage = SUBPAGE_UI;
    else if (url.indexOf("sync") > 0) subPage = SUBPAGE_SYNC;
    else if (url.indexOf("time") > 0) subPage = SUBPAGE_TIME;
    else if (url.indexOf("sec")  > 0) subPage = SUBPAGE_SEC;
    #ifdef ENABLE_FEATURE_LIGHTING__DMX
    else if (url.indexOf("dmx")  > 0) subPage = SUBPAGE_DMX;
    #endif
    else if (url.indexOf("um")   > 0) subPage = SUBPAGE_UM;
    #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
    else if (url.indexOf("2D")   > 0) subPage = SUBPAGE_2D;
    #endif
    else if (url.indexOf("lock") > 0) subPage = SUBPAGE_LOCK;
  }
  else subPage = SUBPAGE_MENU;

  if(
  #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
  !correctPIN && strlen(settingsPIN) > 0 && 
  #endif
  (subPage > 0 && subPage < 11))
  {
    originalSubPage = subPage;
    #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
    subPage = SUBPAGE_PINREQ; // require PIN
    #endif
  }

  #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
  // if OTA locked or too frequent PIN entry requests fail hard
  if ((subPage == SUBPAGE_WIFI && wifiLock && otaLock) || (post && !correctPIN && millis()-lastEditTime < PIN_RETRY_COOLDOWN))
  {
    serveMessage(request, 401, FPSTR(s_accessdenied), FPSTR(s_unlock_ota), 254); return;
  }
  #endif

  if (post) { //settings/set POST request, saving

    #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__URL_QUERY_SETTINGS
    if (subPage != SUBPAGE_WIFI || !(wifiLock && otaLock)) SettingsPages__ParseForm(request, subPage);   // I should have this?
    #endif

    char s[32];
    char s2[45] = "";

    switch (subPage) {
      case SUBPAGE_WIFI   : strcpy_P(s, PSTR("WiFi")); strcpy_P(s2, PSTR("Please connect to the new IP (if changed)")); break;
      case SUBPAGE_LEDS   : strcpy_P(s, PSTR("LED")); break;
      case SUBPAGE_UI     : strcpy_P(s, PSTR("UI")); break;
      case SUBPAGE_SYNC   : strcpy_P(s, PSTR("Sync")); break;
      case SUBPAGE_TIME   : strcpy_P(s, PSTR("Time")); break;
      case SUBPAGE_SEC    : strcpy_P(s, PSTR("Security")); if (doReboot) strcpy_P(s2, PSTR("Rebooting, please wait ~10 seconds...")); break;
      #ifdef ENABLE_FEATURE_LIGHTING__DMX
      case SUBPAGE_DMX    : strcpy_P(s, PSTR("DMX")); break;
      #endif
      case SUBPAGE_UM     : strcpy_P(s, PSTR("Usermods")); break;
      #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
      case SUBPAGE_2D     : strcpy_P(s, PSTR("2D")); break;
      #endif
      #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
      case SUBPAGE_PINREQ : strcpy_P(s, correctPIN ? PSTR("PIN accepted") : PSTR("PIN rejected")); break;
      #endif
    }

    #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
    if (subPage != SUBPAGE_PINREQ) strcat_P(s, PSTR(" settings saved."));

    if (subPage == SUBPAGE_PINREQ ){//&& correctPIN) {
      subPage = originalSubPage; // on correct PIN load settings page the user intended
    } else {
      // if (!s2[0]) strcpy_P(s2, s_redirecting);

      // bool redirectAfter9s = (subPage == SUBPAGE_WIFI || ((subPage == SUBPAGE_SEC || subPage == SUBPAGE_UM) && doReboot));
      // serveMessage(request, 200, s, s2, redirectAfter9s ? 129 : (correctPIN ? 1 : 3));
      return;
    }
    #endif
  }

  AsyncWebServerResponse *response;
  switch (subPage)
  {
    // case SUBPAGE_WIFI    : response = request->beginResponse_P(200, "text/html", PAGE_settings_wifi, PAGE_settings_wifi_length); break;
    case SUBPAGE_LEDS    : response = request->beginResponse_P(200, "text/html", PAGE_settings_leds, PAGE_settings_leds_length); break;
    case SUBPAGE_UI      : response = request->beginResponse_P(200, "text/html", PAGE_settings_ui,   PAGE_settings_ui_length);   break;
    case SUBPAGE_SYNC    : response = request->beginResponse_P(200, "text/html", PAGE_settings_sync, PAGE_settings_sync_length); break;
    // case SUBPAGE_TIME    : response = request->beginResponse_P(200, "text/html", PAGE_settings_time, PAGE_settings_time_length); break;
    // case SUBPAGE_SEC     : response = request->beginResponse_P(200, "text/html", PAGE_settings_sec,  PAGE_settings_sec_length);  break;
    #ifdef ENABLE_FEATURE_LIGHTING__DMX
    case SUBPAGE_DMX     : response = request->beginResponse_P(200, "text/html", PAGE_settings_dmx,  PAGE_settings_dmx_length);  break;
    #endif
    // case SUBPAGE_UM      : response = request->beginResponse_P(200, "text/html", PAGE_settings_um,   PAGE_settings_um_length);   break;
    // case SUBPAGE_UPDATE  : response = request->beginResponse_P(200, "text/html", PAGE_update,        PAGE_update_length);        break;
    #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
    case SUBPAGE_2D      : response = request->beginResponse_P(200, "text/html", PAGE_settings_2D,   PAGE_settings_2D_length);   break;
    #endif
    #ifdef ENABLE_FEATURE_WEBSERVER__PIN_PROTECTION
    case SUBPAGE_LOCK    : {
      correctPIN = !strlen(settingsPIN); // lock if a pin is set
      createEditHandler(correctPIN);
      serveMessage(request, 200, strlen(settingsPIN) > 0 ? PSTR("Settings locked") : PSTR("No PIN set"), FPSTR(s_redirecting), 1);
      return;
    }
    #endif
    // case SUBPAGE_PINREQ  : response = request->beginResponse_P(200, "text/html", PAGE_settings_pin,  PAGE_settings_pin_length);  break;
    case SUBPAGE_CSS     : response = request->beginResponse_P(200, "text/css",  PAGE_settingsCss,   PAGE_settingsCss_length);   break;
    case SUBPAGE_JS      : serveSettingsJS(request); return;
    default:  response = request->beginResponse_P(200, "text/html", PAGE_settings,      PAGE_settings_length);      break;
  }
  response->addHeader(FPSTR(s_content_enc),"gzip");
  tkr_web->setStaticContentCacheHeaders(response);
  request->send(response);
}

//Is this an IP?
bool mAnimatorLight::isIp(String str) {
  for (size_t i = 0; i < str.length(); i++) {
    int c = str.charAt(i);
    if (c != '.' && (c < '0' || c > '9')) {
      return false;
    }
  }
  return true;
}


// bool  mAnimatorLight::captivePortal(AsyncWebServerRequest *request)
// {
//   if (!apActive) return false; //only serve captive in AP mode
//   if (!request->hasHeader(F("Host"))) return false;

//   String hostH = request->getHeader(F("Host"))->value();
//   if (!isIp(hostH) && hostH.indexOf(F("wled.me")) < 0 && hostH.indexOf(tkr_web->cmDNS) < 0 && hostH.indexOf(':') < 0) {
//     DEBUG_PRINTLN(F("Captive portal"));
//     AsyncWebServerResponse *response = request->beginResponse(302);
//     response->addHeader(F("Location"), F("http://4.3.2.1"));
//     request->send(response);
//     return true;
//   }
//   return false;
// }


void mAnimatorLight::WebPage_Root_AddHandlers()
{
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  Installation_AddHandlers();
  #endif
  tkr_web->server->addHandler(websocket_lights);
  // AddURLtoList(PM_URL_WS_LIGHTS, HTTP_GET); // add manually here if websocket_lights path is known

  tkr_jsona->releaseJSONBufferLock();


  SPGM_CTR(PM_URL_PLAYLIST_VIEWER) "/lights/playlist_viewer";
  tkr_web->server->on(PM_URL_PLAYLIST_VIEWER, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, "", 200, FPSTR(CONTENT_TYPE_HTML), PAGE_playlist_viewer, PAGE_playlist_viewer_length);
  });
  AddURLtoList(PM_URL_PLAYLIST_VIEWER, HTTP_GET);


  #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
  SPGM_CTR(PM_URL_LIVEVIEW2D) "/liveview2D";
  tkr_web->server->on(PM_URL_LIVEVIEW2D, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, "", 200, FPSTR(CONTENT_TYPE_HTML), PAGE_liveviewws2D, PAGE_liveviewws2D_length);
  });
  AddURLtoList(PM_URL_LIVEVIEW2D, HTTP_GET);
  #endif


  SPGM_CTR(PM_URL_LIVEVIEW) "/liveview";
  tkr_web->server->on(PM_URL_LIVEVIEW, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, "", 200, FPSTR(CONTENT_TYPE_HTML), PAGE_liveview, PAGE_liveview_length);
  });
  AddURLtoList(PM_URL_LIVEVIEW, HTTP_GET);
  
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
  SPGM_CTR(PM_URL_VIRTUALVIEW) "/lights/virtualview";
  tkr_web->server->on(PM_URL_VIRTUALVIEW, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, "", 200, FPSTR(CONTENT_TYPE_HTML), PAGE_virtualview, PAGE_virtualview_length);
  });
  AddURLtoList(PM_URL_VIRTUALVIEW, HTTP_GET);
  #endif

  // settings page for LEDs, UI, sync, time, security, usermods, update
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS) "/lights/settings";
  tkr_web->server->on(PM_URL_LIGHTS_SETTINGS, HTTP_GET, [this](AsyncWebServerRequest *request){
    this->serveSettings(request);
  });
  AddURLtoList(PM_URL_LIGHTS_SETTINGS, HTTP_GET);

  // "/settings/settings.js&p=x" request also handled by serveSettings()

  SPGM_CTR(PM_URL_LIGHTS_COMMON_JS) "/lights/common.js";
  tkr_web->server->on(PM_URL_LIGHTS_COMMON_JS, HTTP_GET, [this](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_LIGHTS_COMMON_JS), 200, FPSTR(CONTENT_TYPE_JAVASCRIPT), JS_common, JS_common_length);
  });
  AddURLtoList(PM_URL_LIGHTS_COMMON_JS, HTTP_GET);

  
  SPGM_CTR(PM_URL_LIGHTS_IRO_JS) "/lights/iro.js";
  tkr_web->server->on(PM_URL_LIGHTS_IRO_JS, HTTP_GET, [this](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_LIGHTS_IRO_JS), 200, FPSTR(CONTENT_TYPE_JAVASCRIPT), JS_iro, JS_iro_length);
  });
  AddURLtoList(PM_URL_LIGHTS_IRO_JS, HTTP_GET);


  SPGM_CTR(PM_URL_STYLE_CSS) "/lights/style.css";
  tkr_web->server->on(PM_URL_STYLE_CSS, HTTP_GET, [this](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_STYLE_CSS), 200, FPSTR(CONTENT_TYPE_CSS), PAGE_settingsCss, PAGE_settingsCss_length);
  });
  AddURLtoList(PM_URL_STYLE_CSS, HTTP_GET);

  // SPGM_CTR(PM_URL_COMMON_JS) "/common.js";
  // server->on(PM_URL_COMMON_JS, HTTP_GET, [this](AsyncWebServerRequest *request){
  //   handleStaticContent(request, FPSTR(PM_URL_COMMON_JS), 200, FPSTR(CONTENT_TYPE_JAVASCRIPT), JS_common_web, JS_common_web_length);
  // });
  // AddURLtoList(PM_URL_COMMON_JS, HTTP_GET);


  SPGM_CTR(PM_URL_WELCOME) "/welcome";
  tkr_web->server->on(PM_URL_WELCOME, HTTP_GET, [this](AsyncWebServerRequest *request){
    this->serveSettings(request);
  });
  AddURLtoList(PM_URL_WELCOME, HTTP_GET);

  tkr_web->server->on(PM_URL_LIGHTS_SETTINGS, HTTP_POST, [this](AsyncWebServerRequest *request){
    this->serveSettings(request, true);
  });
  AddURLtoList(PM_URL_LIGHTS_SETTINGS, HTTP_POST);

  SPGM_CTR(PM_URL_JSON) "/json";
  tkr_web->server->on(PM_URL_JSON, HTTP_GET, [this](AsyncWebServerRequest *request){
    this->serveJson(request);
  });
  AddURLtoList(PM_URL_JSON, HTTP_GET);

  AsyncCallbackJsonWebHandler* handler = new AsyncCallbackJsonWebHandler(PM_URL_JSON, [this](AsyncWebServerRequest *request)
  {
    #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
    if (Installation_IsActive()) { request->send(409, "text/plain", "Installation mode active"); return; }
    #endif
    bool verboseResponse = false;
    bool isConfig = false;

    ALOG_INF(PSTR("AsyncCallbackJsonWebHandler"));

    Serial.println((char*)request->_tempObject);

    if (!tkr_jsona->requestJSONBufferLock(14)) return;

    #ifdef ENABLE_FEATURE_LIGHTING__PLAYLISTS__PRIMARY_JSON_COMMANDS

      uint16_t jsonBufferLength = request->contentLength();
      if(jsonBufferLength < DATA_BUFFER_PAYLOAD_MAX_LENGTH)
      {
        ALOG_INF(PSTR("AsyncCallbackJsonWebHandler jsonBufferLength %d"), jsonBufferLength);

        /**
         * @brief LOAD TO PARSE
         *
         */
        if(data_buffer.requestLock(GetModuleUniqueID()))
        {
          data_buffer.ClearSoft();

          char* jsonBuffer = (char*)request->_tempObject;

          data_buffer.payload.length_used = jsonBufferLength;
          memcpy(data_buffer.payload.ctr, jsonBuffer, data_buffer.payload.length_used);
          data_buffer.payload.ctr[data_buffer.payload.length_used] = '\0'; // null terminate

          LoggingLevels level = LOG_LEVEL_INFO;
          #ifdef ENABLE_DEVFEATURE_SHOW_INCOMING_MQTT_COMMANDS
          level = LOG_LEVEL_DEV_TEST;
          #endif
          #ifdef ENABLE_LOG_LEVEL_INFO
          AddLog(level, PSTR(D_LOG_LIGHT "State Payload [len:%d] %s"), data_buffer.payload.length_used, data_buffer.payload.ctr);
          #endif

          tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

          data_buffer.releaseLock();
        }
      }

    #endif

    DeserializationError error = deserializeJson(*tkr_jsona->pDoc, (uint8_t*)(request->_tempObject));
    JsonObject root = tkr_jsona->pDoc->as<JsonObject>();
    if (error || root.isNull()) {
      tkr_jsona->releaseJSONBufferLock();
      request->send(400, "application/json", F("{\"error\":9}")); // ERR_JSON
      return;
    }

    const String& url = request->url();
    isConfig = url.indexOf("cfg") > -1;
    if (!isConfig) {
      ALOG_INF(PSTR("deserializeState"));
      serializeJson(root, Serial);

      verboseResponse = this->deserializeState(root);

    } else {
      ALOG_INF(PSTR("deserializeConfig"));
      verboseResponse = this->deserializeConfig(root); // use verboseResponse to determine whether cfg change should be saved immediately
    }

    tkr_jsona->releaseJSONBufferLock();

    if (verboseResponse) {
      if (!isConfig) {
        ALOG_INF(PSTR("Serve the json back, set CALL_MODE_WS_SEND"));
        lastInterfaceUpdate = millis(); // prevent WS update until cooldown
        interfaceUpdateCallMode = CALL_MODE_WS_SEND; // schedule WS update
        this->serveJson(request); return; // if JSON contains "v"
      } else {
        doSerializeConfig = true; // serializeConfig(); // Save new settings to FS
      }
    }
    request->send(200, CONTENT_TYPE_JSON, F("{\"success\":true}"));
  }, JSON_BUFFER_SIZE);
  tkr_web->server->addHandler(handler);
  AddURLtoList(PM_URL_JSON, HTTP_POST);

  SPGM_CTR(PM_URL_FREEHEAP) "/freeheap";
  tkr_web->server->on(PM_URL_FREEHEAP, HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, FPSTR(CONTENT_TYPE_PLAIN), (String)ESP.getFreeHeap());
  });
  AddURLtoList(PM_URL_FREEHEAP, HTTP_GET);

  #ifdef WLED_ENABLE_USERMOD_PAGE
  SPGM_CTR(PM_URL_USERMOD) "/u";
  tkr_web->server->on(PM_URL_USERMOD, HTTP_GET, [](AsyncWebServerRequest *request){
    if (handleIfNoneMatchCacheHeader(request)) return;
    AsyncWebServerResponse *response = request->beginResponse_P(200, "text/html", PAGE_usermod, PAGE_usermod_length);
    response->addHeader(FPSTR(s_content_enc), "gzip");
    setStaticContentCacheHeaders(response);
    request->send(response);
  });
  AddURLtoList(PM_URL_USERMOD, HTTP_GET);
  #endif

  SPGM_CTR(PM_URL_UPLOAD) "/upload";
  tkr_web->server->on(PM_URL_UPLOAD, HTTP_POST, [this](AsyncWebServerRequest *request) {},
        [this](AsyncWebServerRequest *request, const String& filename, size_t index, uint8_t *data,
                      size_t len, bool final) { this->handleUpload(request, filename, index, data, len, final); }
  );
  AddURLtoList(PM_URL_UPLOAD, HTTP_POST);

  /**
   * @brief
   * /iro.js and /rangetouch.js are inlined via the compress,minify code during npm compile
   * It adds them into the index.htm file to reduce repeated loads
   **/

  #ifdef ENABLE_FEATURE_LIGHTING__DMX
  SPGM_CTR(PM_URL_DMXMAP) "/dmxmap";
  tkr_web->server->on(PM_URL_DMXMAP, HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", PAGE_dmxmap, dmxProcessor);
  });
  AddURLtoList(PM_URL_DMXMAP, HTTP_GET);
  #else
  SPGM_CTR(PM_URL_DMXMAP) "/dmxmap";
  tkr_web->server->on(PM_URL_DMXMAP, HTTP_GET, [this](AsyncWebServerRequest *request){
    tkr_web->serveMessage(request, 501, "Not implemented", F("DMX support is not enabled in this build."), 254);
  });
  AddURLtoList(PM_URL_DMXMAP, HTTP_GET);
  #endif

  SPGM_CTR(PM_URL_LIGHTS) "/lights";
  tkr_web->server->on(PM_URL_LIGHTS, HTTP_GET, [this](AsyncWebServerRequest *request){
    if (tkr_web->captivePortal(request)) return;
    if (!showWelcomePage || request->hasArg(F("sliders"))) {
      tkr_web->handleStaticContent(
        request,
        F("/index.htm"),
        200,
        FPSTR(CONTENT_TYPE_HTML),
        PAGE_index,
        PAGE_index_L
      );
    } else {
      serveSettings(request);
    }
  });
  AddURLtoList(PM_URL_LIGHTS, HTTP_GET);

  #ifdef WLED_ENABLE_PIXART
  SPGM_CTR(PM_URL_PIXART_HTM) "/pixart.htm";
  tkr_web->server->on(PM_URL_PIXART_HTM, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_PIXART_HTM), 200, FPSTR(CONTENT_TYPE_HTML), PAGE_pixart, PAGE_pixart_L);
  });
  AddURLtoList(PM_URL_PIXART_HTM, HTTP_GET);
  #endif

  #ifndef WLED_DISABLE_PXMAGIC
  SPGM_CTR(PM_URL_PXMAGIC_HTM) "/pxmagic.htm";
  tkr_web->server->on(PM_URL_PXMAGIC_HTM, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_PXMAGIC_HTM), 200, FPSTR(CONTENT_TYPE_HTML), PAGE_pxmagic, PAGE_pxmagic_L);
  });
  AddURLtoList(PM_URL_PXMAGIC_HTM, HTTP_GET);
  #endif

  SPGM_CTR(PM_URL_CPAL_HTM) "/cpal.htm";
  tkr_web->server->on(PM_URL_CPAL_HTM, HTTP_GET, [](AsyncWebServerRequest *request){
    tkr_web->handleStaticContent(request, FPSTR(PM_URL_CPAL_HTM), 200, FPSTR(CONTENT_TYPE_HTML), PAGE_cpal, PAGE_cpal_L);
  });
  AddURLtoList(PM_URL_CPAL_HTM, HTTP_GET);

  
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_WIFI) "/lights/settings/wifi";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_WIFI, HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_LEDS) "/lights/settings/leds";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_LEDS, HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_2D)   "/lights/settings/2D";    AddURLtoList(PM_URL_LIGHTS_SETTINGS_2D,   HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_UI)   "/lights/settings/ui";    AddURLtoList(PM_URL_LIGHTS_SETTINGS_UI,   HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_DMX)  "/lights/settings/dmx";   AddURLtoList(PM_URL_LIGHTS_SETTINGS_DMX,  HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_SYNC) "/lights/settings/sync";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_SYNC, HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_TIME) "/lights/settings/time";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_TIME, HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_UM)   "/lights/settings/um";    AddURLtoList(PM_URL_LIGHTS_SETTINGS_UM,   HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_SEC)  "/lights/settings/sec";   AddURLtoList(PM_URL_LIGHTS_SETTINGS_SEC,  HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_LOCK) "/lights/settings/lock";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_LOCK, HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_SETTINGS_JS)   "/lights/settings/s.js";  AddURLtoList(PM_URL_LIGHTS_SETTINGS_JS,   HTTP_POST);
  SPGM_CTR(PM_URL_LIGHTS_UPDATE)        "/lights/update";         AddURLtoList(PM_URL_LIGHTS_UPDATE,        HTTP_POST);





  tkr_web->AddURLasApplication(GetModuleUniqueID(), "/lights", "Lights");

}


#endif // ENABLE_FEATURE_LIGHTING__WEBUI__CORE


void mAnimatorLight::Init(void) // tmp thrown in this file for wsevent
{ 
  
  #ifdef USE_DEBUGFEATURE_DEVICE_CLONE_TESTBED
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__SHOW_BUILD_DATETIME
  snprintf(serverDescription, sizeof(serverDescription), "PulSar %s \"%s\" [%s]", tkr_set->Settings.system_name.friendly, DEVICENAME_DESCRIPTION_CTR, tkr_time->GetBuildDateAndTime().c_str() );
  #else
  snprintf(serverDescription, sizeof(serverDescription), tkr_set->Settings.system_name.friendly);
  #endif
  #else
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__SHOW_BUILD_DATETIME
  #ifdef DEVICENAME_DESCRIPTION_CTR
  snprintf(serverDescription, sizeof(serverDescription), "PulSar \"%s\" [%s] %s", tkr_set->Settings.system_name.friendly, tkr_time->GetBuildDateAndTime().c_str() , tkr_set->runtime.firmware_version.current.name_ctr);
  #else
  snprintf(serverDescription, sizeof(serverDescription), "PulSar %s [%s]", tkr_set->Settings.system_name.friendly, tkr_time->GetBuildDateAndTime().c_str());
  #endif
  #else
  snprintf(serverDescription, sizeof(serverDescription), tkr_set->Settings.system_name.friendly);
  #endif
  #endif
  DEBUG_LINE_HERE4

  #ifndef ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING
  #define CLIENT_SSID "HACS2400"
  #define CLIENT_PASS "af4d8bc9ab"
  sprintf(ntpServerName, NTP_SERVER1);  
  sprintf(apPass, CLIENT_SSID);
  sprintf(otaPass, "PulSar");
  sprintf(clientSSID, CLIENT_SSID);
  sprintf(clientPass, CLIENT_PASS);
  #endif
  

  WAIT_WITH_PRINT_TICK(1000);

  #ifdef ENABLE_FEATURE_LIGHTING__CORE__PRESETS
  initPresetsFile(true);
  #endif

  #ifdef USE_LEDMAP_TEMPLATE
  initLedmapFile();
  #endif

  DEBUG_LINE_HERE4
  WAIT_WITH_PRINT_TICK(1000);
  Reset_CustomPalette_NamesDefault();  

  WAIT_WITH_PRINT_TICK(1000);
  DEBUG_LINE_HERE4
  
  
  websocket_lights = new AsyncWebSocket("/ws");
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__CORE
  websocket_lights->onEvent(wsEvent);
  #endif
  
  DEBUG_LINE_HERE4
  loadLedmap = 0; // To enable it to load once
  paletteFade=0;
  paletteBlend = 0;
  milliampsPerLed = 5;
  cctBlending = 0;
  ablMilliampsMax = 0;
  currentMilliamps = 0;
  effect_start_time = millis();
  timebase = 0;
  isMatrix = false;
  // _virtualSegmentLength = 0;
  _length = DEFAULT_LED_COUNT;
  _brightness = DEFAULT_BRIGHTNESS;
  _targetFps = 40;
  _frametime = FRAMETIME;
  _cumulativeFps = 2;
  _isServicing = false;
  _isOffRefreshRequired = false;
  _hasWhiteChannel = false;
  _triggered = false;

  
  _targetFps = WLED_FPS;
  _frametime = FRAMETIME_FIXED; 
  _cumulativeFps = WLED_FPS << FPS_CALC_SHIFT;

  _callback = nullptr;
  customMappingTable = nullptr;
  customMappingSize = 0;
  _lastShow = 0;
  segment_index = 0;
  _mainSegment = 0;

  DEBUG_LINE_HERE4

  
  uint16_t effects_count = getEffectCount();
  effects.function.reserve(effects_count);     // allocate memory to prevent initial fragmentation (does not increase size())
  effects.config.reserve(effects_count); // allocate memory to prevent initial fragmentation (does not increase size())
  
  LoadEffects();

  DEBUG_LINE_HERE4
  Init_Segments();


  NeoGammaWLEDMethod::calcGammaTable(2.8f);
    
  #ifdef ENABLE_FEATURE_LIGHTING__STANDBY_MODE
  Standby_Init();
  #endif
  #ifdef ENABLE_FEATURE_LIGHTING__STANDBY_NEW
  Standby_Init();
  #endif

  DEBUG_PRINTF_P(PSTR("Heap after strip init: %uB\n"), getFreeHeapSize());

  DEBUG_LINE_HERE4
  module_state.mode = ModuleStatus::Running;

  DEBUG_LINE_HERE4
} // END "Init"

#endif // USE_MODULE_LIGHTS_ANIMATOR