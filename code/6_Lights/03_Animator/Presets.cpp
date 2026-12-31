#include "_AnimatorLight.h"


#ifdef ENABLE_FEATURE_LIGHTING__CORE__PRESETS

/*
 * Methods to handle saving and loading presets to/from the filesystem
 * TODO:I want to serialise the preset file and send over mqtt anytime it changes as debug
 * 
 * lets keep the preset as you gave it, update the other code to now work with u16. This is because I would like to index things into ranges of presets
    <100 steady
    100-500 flashy etc
    preset 1000+

    just because it makes it a lot easier to add new presets/playlists without worrying of collision. Of course my file space wont support that many at the same time, but this can lead to perhaps me making some custom presets that are "mine", then using like a python script to take from a toolbox of designed presets and build a custom preset.json for a device. We can simply make all preset names completely unique, think of this as "effects customed"
 */

#ifdef ARDUINO_ARCH_ESP32
static char *tmpRAMbuffer = nullptr;
#endif

static volatile uint16_t presetToApply = PRESET_ID_NONE;
static volatile byte callModeToApply = 0;
static volatile uint16_t presetToSave = PRESET_ID_NONE;
static volatile int8_t saveLedmap = -1;
static char *quickLoad = nullptr;
static char *saveName = nullptr;
static bool includeBri = true, segBounds = true, selectedOnly = false, playlistSave = false;;

static const char presets_json[] PROGMEM = "/presets.json";
static const char tmp_json[] PROGMEM = "/tmp.json";
static const char presets_meta_json[] PROGMEM = "/presets_meta.json";

const char *mAnimatorLight::getPresetsFileName(bool persistent) {
  return persistent ? presets_json : tmp_json;
}
static const char* getPresetsMetaFileName() { //likely not needed, do direct later
  return (const char*)presets_meta_json;
}

// Date Modified: 12Dec25
#ifdef ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA

// Load metadata from /presets_meta.json
bool mAnimatorLight::LoadPresetFileMeta(PresetFileMeta &meta)
{
  if (!tkr_jsona->requestJSONBufferLock(21)) {
    ALOG_WRN(PSTR("LoadPresetFileMeta: failed to get JSON buffer lock"));
    return false;
  }

  tkr_jsona->pDoc->clear();

  char fname[33];
  strncpy_P(fname, presets_meta_json, 32);
  fname[32] = '\0';

  if (!FILE_SYSTEM.exists(fname)) {
    // No meta file yet → report "no meta", but fill sane defaults in RAM
    meta.enablePsn     = true;
    meta.parserVersion = kPresetMetaParserVersion;
    meta.lastScanMs    = 0;
    tkr_jsona->releaseJSONBufferLock();
    return false;
  }

  File f = FILE_SYSTEM.open(fname, "r");
  if (!f) {
    ALOG_WRN(PSTR("LoadPresetFileMeta: failed to open %s"), fname);
    tkr_jsona->releaseJSONBufferLock();
    return false;
  }

  DeserializationError err = deserializeJson(*tkr_jsona->pDoc, f);
  f.close();

  if (err) {
    ALOG_WRN(PSTR("LoadPresetFileMeta: JSON parse error (%d)"), (int)err.code());
    tkr_jsona->releaseJSONBufferLock();
    return false;
  }

  JsonObject m = tkr_jsona->pDoc->as<JsonObject>();

  meta.enablePsn              = (bool)(m["EnablePSN"]              | 1);
  // meta.enablePlaylistTimeLocks= (bool)(m["EnablePlaylistTimeLocks"]| 0); // default OFF
  meta.parserVersion          = (uint8_t)(m["ParserVersion"]       | kPresetMetaParserVersion);
  meta.lastScanMs             = (uint32_t)(m["LastScanMs"]         | 0U);

  tkr_jsona->releaseJSONBufferLock();
  return true;
}

// Save metadata into /presets_meta.json
bool mAnimatorLight::SavePresetFileMeta(const PresetFileMeta &meta)
{
  if (!tkr_jsona->requestJSONBufferLock(22)) {
    ALOG_WRN(PSTR("SavePresetFileMeta: failed to get JSON buffer lock"));
    return false;
  }

  tkr_jsona->pDoc->clear();
  JsonObject m = tkr_jsona->pDoc->to<JsonObject>();

  m["EnablePSN"]              = meta.enablePsn ? 1 : 0;
  // m["EnablePlaylistTimeLocks"]= meta.enablePlaylistTimeLocks ? 1 : 0;
  m["ParserVersion"]          = meta.parserVersion;
  m["LastScanMs"]             = meta.lastScanMs;

  char fname[33];
  strncpy_P(fname, presets_meta_json, 32);
  fname[32] = '\0';

  File f = FILE_SYSTEM.open(fname, "w");
  if (!f) {
    ALOG_WRN(PSTR("SavePresetFileMeta: failed to open %s for write"), fname);
    tkr_jsona->releaseJSONBufferLock();
    return false;
  }

  size_t written = serializeJson(*tkr_jsona->pDoc, f);
  f.close();

  if (written == 0) {
    ALOG_WRN(PSTR("SavePresetFileMeta: serializeJson wrote 0 bytes"));
    tkr_jsona->releaseJSONBufferLock();
    return false;
  }

  tkr_mfile->updateFSInfo();
  tkr_jsona->releaseJSONBufferLock();
  return true;
}

// // Date Modified: 13Dec25
// bool mAnimatorLight::IsPlaylistTimeLocksEnabled()
// {
// #ifdef ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA
//   PresetFileMeta meta;
//   if (!LoadPresetFileMeta(meta)) {
//     // If meta missing/unreadable, choose your default:
//     return false; // or true if you want it on by default
//   }
//   return meta.enablePlaylistTimeLocks;
// #else
//   return false;
// #endif
// }

// // Date Modified: 13Dec25
// #ifdef ENABLE_FEATURE_LIGHTING__PLAYLIST_TIMELOCKS
// uint8_t mAnimatorLight::Playlist_SelectAllowedIndexByTime(JsonObject playlist, uint8_t currentIndex, uint16_t nowHHMM)
// {
//   if (!IsPlaylistTimeLocksEnabled()) return currentIndex;

//   JsonArray ps   = playlist["ps"];
//   if (ps.isNull()) return currentIndex;

//   uint8_t count = ps.size();
//   if (count == 0) return currentIndex;

//   JsonArray todS = playlist["todS"];
//   JsonArray todE = playlist["todE"];

//   // If no time arrays, nothing to do
//   if (todS.isNull() || todE.isNull()) return currentIndex;

//   uint8_t idx       = currentIndex;
//   uint8_t attempts  = 0;

//   while (attempts < count) {
//     int16_t s = 0;
//     int16_t e = 0;

//     if (idx < todS.size()) s = todS[idx] | 0;
//     if (idx < todE.size()) e = todE[idx] | 0;

//     if (playlistEntryAllowedAtTime(s, e, nowHHMM)) {
//       return idx; // allowed
//     }

//     // Skip this entry, move to next
//     idx = (idx + 1) % count;
//     attempts++;
//   }

//   // All entries locked out at this time. Options:
//   //  - return currentIndex (hold)
//   //  - or return some sentinel to pause playlist
//   return currentIndex;
// }


// #endif


#endif // ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA


void mAnimatorLight::doSaveState() 
{

  #ifdef ENABLE_FEATURE_LIGHTING__PRESETS__DEBUG
  ALOG_INF(PSTR("doSaveState() START"));
  // CommandSet_ReadFile("/presets.json");
  #endif
  
  unsigned long start = millis();
  while (isUpdating() && millis()-start < (2*FRAMETIME)+1) yield(); // wait 2 frames

  bool persist = (presetToSave != PRESET_ID_TEMP);
  const char *filename = getPresetsFileName(persist);
  
  if (!tkr_jsona->requestJSONBufferLock(10)) return; // will set gDoc

  initPresetsFile(); // just in case if someone deleted presets.json using /edit

  JsonObject sObj = tkr_jsona->pDoc->to<JsonObject>(); //needs done

  DEBUG_PRINTLN(F("Serialize current state"));
    

  #ifdef ENABLE_FEATURE_LIGHTING__PLAYLISTS__AUTOGENERATE_ID_LIST


  #else


  if (playlistSave) 
  {
  
    #ifdef ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
    serializePlaylist(sObj);
    #endif
  
    if (includeBri) sObj["on"] = true;
  
  } 
  else 
  {
  
    serializeState(sObj, true, includeBri, segBounds, selectedOnly);
  
  }
  #endif

  sObj["n"] = saveName;
  if (quickLoad[0]) sObj[F("ql")] = quickLoad;
  if (saveLedmap >= 0) sObj[F("ledmap")] = saveLedmap;

  #ifdef ENABLE_FEATURE_LIGHTS__PRESETS_DEBUG_LINES
  DEBUG_LINE_HERE;
  DEBUG_PRINTLN(F("Serialized preset"));
  serializeJson(doc,Serial);
  DEBUG_PRINTLN();
  #endif

  #if defined(ARDUINO_ARCH_ESP32)
  if (!persist) 
  {

    if (tmpRAMbuffer!=nullptr) free(tmpRAMbuffer);

    size_t len = measureJson(*tkr_jsona->pDoc) + 1;

    ALOG_INF(PSTR("JSON Len=%d"),len);
  
    // if possible use SPI RAM on ESP32
    #if defined(BOARD_HAS_PSRAM) && defined(WLED_USE_PSRAM)
    if (psramFound())
      tmpRAMbuffer = (char*) ps_malloc(len);
    else
    #endif
  
    tmpRAMbuffer = (char*) malloc(len);
     
    if (tmpRAMbuffer!=nullptr) 
    {
        
      serializeJson(*tkr_jsona->pDoc, tmpRAMbuffer, len);
      
    }
    else
    {
  
      tkr_mfile->writeObjectToFileUsingId(filename, presetToSave, tkr_jsona->pDoc);
  
    }
  } 
  else
  {
  
    tkr_mfile->writeObjectToFileUsingId(filename, presetToSave, tkr_jsona->pDoc);
  
  }
  #endif

  if (persist) tkr_anim->presetsModifiedTime = toki.second(); //unix time
  
  

  tkr_jsona->releaseJSONBufferLock();

  tkr_mfile->updateFSInfo();

  // clean up
  saveLedmap   = -1;
  presetToSave = PRESET_ID_NONE;
  saveName[0]  = '\0';
  quickLoad[0] = '\0';
  playlistSave = false;

  #ifdef ENABLE_FEATURE_LIGHTING__PRESETS__DEBUG
  ALOG_INF(PSTR("doSaveState() END"));
  // CommandSet_ReadFile("/presets.json");
  #endif

}


bool mAnimatorLight::getPresetName(uint16_t index, String& name)
{

  if (!tkr_jsona->requestJSONBufferLock(9))
  {
    ALOG_INF(PSTR("getPresetName() failed to get JSON buffer lock"));
    return false;  
  }  
  
  bool presetExists = false;
  if (tkr_mfile->readObjectFromFileUsingId(getPresetsFileName(), index, tkr_jsona->pDoc))
  {
    JsonObject fdo = tkr_jsona->pDoc->as<JsonObject>();
    if (fdo["n"]) {
      name = (const char*)(fdo["n"]);
      presetExists = true;
    }
  }
  tkr_jsona->releaseJSONBufferLock();
  return presetExists;

}


void mAnimatorLight::initPresetsFile(bool apply_template)
{
  char fileName[33];
  strncpy_P(fileName, getPresetsFileName(), 32);
  fileName[32] = 0;

  /**********************************************************************
   * Initialise presets.json from the compiled device template.
   *
   * USE_PRESETS_TEMPLATE
   *   Creates presets.json only if it does not already exist.
   *
   * USE_PRESETS_TEMPLATE__OVERRIDE
   *   Replaces presets.json during lighting startup.
   *
   * apply_template
   *   Prevents runtime preset-save operations from restoring the template.
   **********************************************************************/

  #ifdef USE_PRESETS_TEMPLATE

  if (apply_template)
  {
    bool write_template = !FILE_SYSTEM.exists(fileName);

    #ifdef USE_PRESETS_TEMPLATE__OVERRIDE
    write_template = true;
    #endif

    if (write_template)
    {
      const size_t template_length = strlen_P(PRESETS_TEMPLATE);

      ALOG_INF(PSTR("Presets: Loading PROGMEM template (%u bytes)"), (unsigned)template_length);

      File f = FILE_SYSTEM.open(fileName, "w");

      if (!f)
      {
        ALOG_ERR(PSTR("Presets: Failed to open %s"), fileName);
        tkr_mfile->errorFlag = ERR_FS_GENERAL;
        return;
      }

      uint8_t buffer[256];
      size_t offset = 0;

      while (offset < template_length)
      {
        const size_t bytes_to_write = min(sizeof(buffer), template_length - offset);

        memcpy_P(buffer, PRESETS_TEMPLATE + offset, bytes_to_write);

        if (f.write(buffer, bytes_to_write) != bytes_to_write)
        {
          f.close();

          ALOG_ERR(PSTR("Presets: Template write failed at byte %u"), (unsigned)offset);

          tkr_mfile->errorFlag = ERR_FS_GENERAL;
          return;
        }

        offset += bytes_to_write;
      }

      f.close();

      ALOG_INF(PSTR("Presets: Template loaded into %s (%u bytes)"), fileName, (unsigned)offset);

      return;
    }
  }

  #endif // USE_PRESETS_TEMPLATE

  /**********************************************************************
   * Existing presets file initialisation.
   **********************************************************************/

  if (FILE_SYSTEM.exists(fileName)) return;

  #ifdef ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA

    StaticJsonDocument<128> doc;
    JsonObject root = doc.to<JsonObject>();
    JsonObject meta = root.createNestedObject("0");

    meta["EnablePSN"] = 1;
    meta["ParserVersion"] = 1;
    meta["LastScanMs"] = 0;

    File f = FILE_SYSTEM.open(fileName, "w");

    if (!f)
    {
      tkr_mfile->errorFlag = ERR_FS_GENERAL;
      return;
    }

    serializeJson(doc, f);
    f.close();

  #else

    StaticJsonDocument<64> doc;
    JsonObject sObj = doc.to<JsonObject>();
    sObj.createNestedObject("0");

    File f = FILE_SYSTEM.open(fileName, "w");

    if (!f)
    {
      tkr_mfile->errorFlag = ERR_FS_GENERAL;
      return;
    }

    serializeJson(doc, f);
    f.close();

  #endif
}


bool mAnimatorLight::applyPreset(uint16_t index, byte callMode)
{
  ALOG_INF(PSTR("Request to apply preset: %d"), index);
  presetToApply = index;
  callModeToApply = callMode;
  return true;
}


// apply preset or fallback to a effect and palette if it doesn't exist
void mAnimatorLight::applyPresetWithFallback(uint16_t index, uint8_t callMode, uint16_t effectID, uint8_t paletteID)
{
  applyPreset(index, callMode);  
  effectCurrent = effectID; // these two will be overwritten if preset exists in SubTask_Presets()
  effectPalette = paletteID; // these two will be overwritten if preset exists in SubTask_Presets()
}



/**
 * @brief Reconcile the active segment layout with an incoming lighting preset.
 *
 * A standard root-level effect preset represents one full-length segment.
 * An explicit Segments array defines the complete incoming segment layout.
 *
 * Playlist containers do not modify segment geometry.
 * Ordinary JSON commands retain their existing behaviour.
 *
 * Initially restricted to 1D lighting.
 * Geometry changes terminate existing segment transitions.
 */
bool mAnimatorLight::Preset_ApplySegmentLayout(
  JsonObject preset,
  bool& layout_changed
)
{
  layout_changed = false;

  // Playlist containers do not represent a lighting state.
  if (!preset["playlist"].isNull()) return true;

  // Initially restrict development to 1D lighting.
  if (isMatrix) return true;

  // Preserve legacy WLED-style presets and HTTP API commands.
  if (!preset["seg"].isNull() || !preset["win"].isNull())
  {
    return true;
  }

  if (isServicing())
  {
    ALOG_ERR(PSTR("Preset Layout: Animator currently servicing"));
    return false;
  }

  const uint16_t full_length = getLengthTotal();

  struct SegmentRange
  {
    uint16_t start;
    uint16_t stop;
  };

  SegmentRange requested[MAX_NUM_SEGMENTS];

  size_t requested_count = 0;

  /******************************************************************
   * Resolve incoming segment layout
   ******************************************************************/

  if (preset.containsKey("Segments"))
  {
    JsonArray seg_array = preset["Segments"].as<JsonArray>();

    if (seg_array.isNull() ||
        seg_array.size() == 0 ||
        seg_array.size() > MAX_NUM_SEGMENTS)
    {
      ALOG_ERR(PSTR("Preset Layout: Invalid segment count"));
      return false;
    }

    for (JsonObject seg_obj : seg_array)
    {
      JsonArray range = seg_obj["PixelRange"].as<JsonArray>();

      if (range.isNull())
      {
        range = seg_obj["PR"].as<JsonArray>();
      }

      if (range.isNull() ||
          range.size() != 2 ||
          !range[0].is<int32_t>() ||
          !range[1].is<int32_t>())
      {
        ALOG_ERR(PSTR("Preset Layout: Invalid PixelRange"));
        return false;
      }

      const int32_t start = range[0].as<int32_t>();
      const int32_t stop  = range[1].as<int32_t>();

      if (start < 0 ||
          stop <= start ||
          stop > full_length)
      {
        ALOG_ERR(PSTR("Preset Layout: Invalid range [%ld,%ld)"),
          (long)start,
          (long)stop);

        return false;
      }

      requested[requested_count].start = start;
      requested[requested_count].stop  = stop;

      requested_count++;
    }
  }
  else
  {
    // Preserve existing explicitly addressed legacy segment commands.
    for (uint8_t i = 0; i < MAX_NUM_SEGMENTS; i++)
    {
      char key[24];
      snprintf(key, sizeof(key), "Segment%u", i);

      if (preset.containsKey(key)) return true;
    }

    // Only ordinary effect presets implicitly restore the entire tree.
    if (preset["Effects"].isNull() && preset["EF"].isNull())
    {
      return true;
    }

    if (full_length == 0) return false;

    requested_count = 1;

    requested[0].start = 0;
    requested[0].stop  = full_length;

    // Retain support for an explicitly supplied root-level range.
    if (preset.containsKey("PixelRange") ||
        preset.containsKey("PR"))
    {
      JsonArray range = preset["PixelRange"].as<JsonArray>();

      if (range.isNull())
      {
        range = preset["PR"].as<JsonArray>();
      }

      if (range.isNull() ||
          range.size() != 2 ||
          !range[0].is<int32_t>() ||
          !range[1].is<int32_t>())
      {
        return false;
      }

      const int32_t start = range[0].as<int32_t>();
      const int32_t stop  = range[1].as<int32_t>();

      if (start < 0 ||
          stop <= start ||
          stop > full_length)
      {
        return false;
      }

      requested[0].start = start;
      requested[0].stop  = stop;
    }
  }

  /******************************************************************
   * Determine whether geometry has actually changed
   ******************************************************************/

  layout_changed = segments.size() != requested_count;

  if (!layout_changed)
  {
    for (size_t i = 0; i < requested_count; i++)
    {
      const Segment& seg = segments[i];

      if (seg.start  != requested[i].start ||
          seg.stop   != requested[i].stop ||
          seg.startY != 0 ||
          seg.stopY  != 1)
      {
        layout_changed = true;
        break;
      }
    }
  }

  // Preserve animation state and normal transitions when possible.
  if (!layout_changed) return true;

  ALOG_INF(PSTR("Preset Layout: Changing from %u to %u segments"),
    (unsigned)segments.size(),
    (unsigned)requested_count);

  /******************************************************************
   * Terminate transitions associated with the outgoing geometry
   ******************************************************************/

  for (Segment& seg : segments)
  {
    seg.stopTransition();
  }

  /******************************************************************
   * Remove surplus segments
   ******************************************************************/

  while (segments.size() > requested_count)
  {
    segments.pop_back();
  }

  /******************************************************************
   * Create missing segments
   ******************************************************************/

  while (segments.size() < requested_count)
  {
    const size_t i = segments.size();

    Segment_AppendNew(
      requested[i].start,
      requested[i].stop,
      i
    );

    if (segments.size() <= i)
    {
      ALOG_ERR(PSTR("Preset Layout: Segment creation failed"));
      return false;
    }
  }

  /******************************************************************
   * Configure incoming geometry
   ******************************************************************/

  for (size_t i = 0; i < requested_count; i++)
  {
    Segment& seg = segments[i];

    seg.start  = requested[i].start;
    seg.stop   = requested[i].stop;
    seg.startY = 0;
    seg.stopY  = 1;

    seg.refreshGeometry();

    if (seg.stop != requested[i].stop)
    {
      ALOG_ERR(PSTR("Preset Layout: Pixel buffer allocation failed"));
      return false;
    }

    seg.refreshLightCapabilities();

    seg.markForReset();
    seg.call = 0;

    ALOG_INF(PSTR("Preset Layout: Segment %u [%u,%u) length=%u"),
      (unsigned)i,
      seg.start,
      seg.stop,
      seg.length());
  }

  setMainSegmentId(0);

  return true;
}



/**
 * @brief Gets called every loop, returns if none are waiting
 * 
 */
void mAnimatorLight::SubTask_Presets()
{

  if (presetToSave) 
  {
    // ALOG_INF(PSTR(" (presetToSave)()"));
    doSaveState();
    return;
  }

  if (presetToApply == 0 || !tkr_jsona->requestJSONBufferLock(9))
  {
    // ALOG_INF(PSTR("(presetToApply == 0 || gDoc)()"));    
    return; // no preset waiting to apply, or JSON buffer is already allocated, return to loop until free
  }

  ALOG_INF(PSTR("mAnimatorLight::SubTask_Presets presetToApply %d"), presetToApply);


  

  bool changePreset = false;

  bool preset_layout_changed = false;
  bool preset_skip_transition = false;
  uint16_t preset_transition_restore_ms = getTransition();


  uint16_t tmpPreset = presetToApply; // store temporary since deserializeState() may call applyPreset()
  uint8_t tmpMode   = callModeToApply;
 
  

  JsonObject fdo;
  const char *filename = getPresetsFileName(tmpPreset != PRESET_ID_TEMP);

  // allocate buffer
  // if (!requestJSONBufferLock(9)) return;  // will also assign gDoc

  presetToApply = PRESET_ID_NONE; //clear request for preset
  callModeToApply = 0;

  ALOG_INF(PSTR("Applying preset:%d"), tmpPreset);

  #if defined(ARDUINO_ARCH_ESP32S2) || defined(ARDUINO_ARCH_ESP32C3)
  unsigned long maxWait = millis() + tkr_lAni->getFrameTime();
  while (tkr_lAni->isUpdating() && millis() < maxWait) delay(1); // wait for strip to finish updating, accessing FS during sendout causes glitches
  #endif

  #ifdef ARDUINO_ARCH_ESP32
  if (tmpPreset==PRESET_ID_TEMP && tmpRAMbuffer!=nullptr) 
  { 
    deserializeJson(*tkr_jsona->pDoc,tmpRAMbuffer);
    tkr_mfile->errorFlag = ERR_NONE;
  } 
  else
  #endif
  { 
    tkr_mfile->errorFlag = tkr_mfile->readObjectFromFileUsingId(filename, tmpPreset, tkr_jsona->pDoc) ? ERR_NONE : ERR_FS_PLOAD;
  } 

  fdo = tkr_jsona->pDoc->as<JsonObject>();

  // ALOG_HGL(PSTR("mAnimatorLight::SubTask_Presets is now being read as gDoc and not compatable with my command structure"));

  /**
   * @brief Run through my command structure.
   * 
   */
  if(data_buffer.requestLock(GetModuleUniqueID()))
  {

    data_buffer.ClearSoft();

    // Serialise from ArduinoJson into buffer for parser to load
    serializeJson(*tkr_jsona->pDoc, data_buffer.payload.ctr, sizeof(data_buffer.payload.ctr));

    LoggingLevels level = LOG_LEVEL_INFO;
    #ifdef ENABLE_DEVFEATURE_SHOW_INCOMING_MQTT_COMMANDS
    level = LOG_LEVEL_DEV_TEST;
    #endif    
    #ifdef ENABLE_LOG_LEVEL_INFO
    AddLog(level, PSTR(D_LOG_LIGHT "My parser payload [len:%d] %s"), data_buffer.payload.length_used,data_buffer.payload.ctr);
    #endif// ENABLE_LOG_LEVEL_INFO


    if (tkr_mfile->errorFlag == ERR_NONE)
    {
      if (!Preset_ApplySegmentLayout(fdo, preset_layout_changed))
      {
        ALOG_ERR(PSTR("Preset Layout: Failed to apply preset %u"), tmpPreset);

        tkr_mfile->errorFlag = ERR_FS_PLOAD;

        data_buffer.releaseLock();

        #ifdef ARDUINO_ARCH_ESP32
        if (tmpPreset == PRESET_ID_TEMP && tmpRAMbuffer != nullptr)
        {
          free(tmpRAMbuffer);
          tmpRAMbuffer = nullptr;
        }
        #endif

        tkr_jsona->releaseJSONBufferLock();

        trigger();
        return;
      }

      // Explicit one-shot skip for frame-preserving effects such as Rotate Previous.
      preset_skip_transition = fdo["playlist"].isNull() && (fdo["SkipPresetTransition"] | false);

      if (preset_layout_changed || preset_skip_transition)
      {
        preset_transition_restore_ms =
          jsonTransitionOnce ? transitionDelay : getTransition();

        if (preset_skip_transition)
        {
          for (Segment& seg : segments) seg.stopTransition();
        }
        setTransition(0);

        if (preset_skip_transition) ALOG_INF(PSTR("Preset Transition: explicit one-shot skip"));
        else ALOG_INF(PSTR("Preset Layout: Transition disabled for geometry change"));
      }
    }


    /**
     * @brief Capture the previous segment state for a one-shot preset transition.
     *
     * Playlist entries and standby transitions can explicitly override the normal
     * transition duration using setTransition() and jsonTransitionOnce.
     *
     * Previously, setting the transition duration did not guarantee that a
     * transition would actually occur. In particular, loading consecutive presets
     * with the same effect ID, palette ID and brightness could instantly replace
     * the segment colours without capturing the previous rendered state.
     *
     * When an explicit transition override is pending, capture every active
     * segment BEFORE the incoming preset is parsed and applied.
     *
     * segmentCopy=true is required to preserve the previous effect, palette and
     * colour configuration, allowing transitions between completely different
     * presets rather than relying on individual property-change detection.
     *
     * This also supports transitions where:
     *   - Only the segment colours change.
     *   - The palette ID changes or remains the same.
     *   - The effect changes or remains the same.
     *   - Brightness changes or remains the same.
     *
     * Do not apply this forced capture to playlist-container presets, which only
     * define scheduling and do not themselves represent a lighting state.
     *
     * The existing transition engine is responsible for completing the transition,
     * restoring the default duration and clearing jsonTransitionOnce.
     */
    if (jsonTransitionOnce && tkr_anim->getTransition() > 0 && tkr_mfile->errorFlag == ERR_NONE && fdo["playlist"].isNull())
    {
      uint16_t transition_ms = tkr_anim->getTransition();
      uint8_t segments_captured = 0;

      for (Segment &seg : segments)
      {
        if (!seg.isActive()) continue;

        seg.startTransition(transition_ms, true);
        segments_captured++;
      }

      ALOG_INF(PSTR("Preset Transition: preset=%u duration=%u ms segments=%u"), tmpPreset, transition_ms, segments_captured);
    }

    tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

    data_buffer.releaseLock();

  }


  //HTTP API commands
  const char* httpwin = fdo["win"];
  if (httpwin) { 

    String apireq = "win"; // reduce flash string usage
    apireq += F("&IN&"); // internal call
    apireq += httpwin;
    #ifdef ENABLE_DEVFEATURE_LIGHTING__SETTINGS
    handle__HTTP__GET_QueryAPI(nullptr, apireq, false); // may call applyPreset() via PL=
    setValuesFromFirstSelectedSeg(); // fills legacy values
    #endif // ENABLE_DEVFEATURE_LIGHTING__SETTINGS
    changePreset = true;

  } 
  else
  { 


    ALOG_INF(PSTR("Here might be what resets the segments without my commands"));

    if (!fdo["seg"].isNull() || !fdo["on"].isNull() || !fdo["bri"].isNull() || !fdo["nl"].isNull() || !fdo["ps"].isNull() || !fdo[F("playlist")].isNull()) changePreset = true;
    if (!(tmpMode == CALL_MODE_BUTTON_PRESET && fdo["ps"].is<const char *>() && strchr(fdo["ps"].as<const char *>(),'~') != strrchr(fdo["ps"].as<const char *>(),'~')))
      fdo.remove("ps"); // remove load request for presets to prevent recursive crash (if not called by button and contains preset cycling string "1~5~")
    // deserializeState(fdo, CALL_MODE_NO_NOTIFY, tmpPreset); // may change presetToApply by calling applyPreset()

    if (!fdo[F("playlist")].isNull() ||
    !fdo["seg"].isNull() ||
    !fdo["on"].isNull() ||
    !fdo["bri"].isNull() ||
    !fdo["nl"].isNull())
    {
      deserializeState(fdo, CALL_MODE_NO_NOTIFY, tmpPreset);
    }

  }

  if (!tkr_mfile->errorFlag && tmpPreset != PRESET_ID_TEMP && changePreset)
  {
    presetCycCurr = currentPreset = tmpPreset;
  }
 
  

  #if defined(ARDUINO_ARCH_ESP32)
  //Aircoookie recommended not to delete buffer
  if (tmpPreset==PRESET_ID_TEMP && tmpRAMbuffer!=nullptr) {
    free(tmpRAMbuffer);
    tmpRAMbuffer = nullptr;
  }
  #endif

  

  tkr_jsona->releaseJSONBufferLock(); // will also clear gDoc

  if (changePreset) notify(tmpMode); // force UDP notification

  if (preset_layout_changed || preset_skip_transition)
  {
    for (Segment& seg : segments)
    {
      seg.stopTransition();
    }

    setTransition(0);
  }

  stateUpdated(tmpMode);

  if (preset_layout_changed || preset_skip_transition)
  {
    setTransition(preset_transition_restore_ms);
    trigger();
  }

  updateInterfaces(tmpMode);
  

}

#ifdef ENABLE_FEATURE_LIGHTING__DEMO_MODE
void mAnimatorLight::SubTask_Demo()
{

}
#endif


//called from handle__HTTP__GET_QueryAPI(PS=) [network callback (gDoc==nullptr), IR (irrational), deserializeState, UDP] and deserializeState() [network callback (filedoc!=nullptr)]
void mAnimatorLight::savePreset(uint16_t index, const char* pname, JsonObject sObj)
{

  ALOG_INF(PSTR(DEBUG_INSERT_PAGE_BREAK "savePreset()"));

  if (index == PRESET_ID_NONE) return;
  if (pname) strlcpy(saveName, pname, 33);
  else {
    if (sObj["n"].is<const char*>()) strlcpy(saveName, sObj["n"].as<const char*>(), 33);
    else                             sprintf_P(saveName, PSTR("Preset %u"), index);
  }

  DEBUG_PRINT(F("Saving preset (")); DEBUG_PRINT(index); DEBUG_PRINT(F(") ")); DEBUG_PRINTLN(saveName);

  presetToSave = index;
  playlistSave = false;
  if (sObj[F("ql")].is<const char*>())
  {
    strlcpy(quickLoad, sObj[F("ql")].as<const char*>(), 9); // client limits QL to 2 chars, buffer for 8 bytes to allow unicode
  } 
  
  if (sObj["o"].isNull()) 
  { // no "o" means not a playlist or custom API call, saving of state is async (not immediately)

    includeBri   = sObj["ib"].as<bool>() || index==PRESET_ID_TEMP; // temporary preset needs brightness
    segBounds    = sObj["sb"].as<bool>() || index==PRESET_ID_TEMP; // temporary preset needs bounds
    selectedOnly = sObj[F("sc")].as<bool>();
    saveLedmap   = sObj[F("ledmap")] | -1;

  } 
  else 
  {

    // this is a playlist or API call
    if (sObj[F("playlist")].isNull()) 
    {
      // we will save API call immediately (often causes presets.json corruption)
      presetToSave = PRESET_ID_NONE;
      if (index == PRESET_ID_TEMP || !tkr_jsona->pDoc) return; // cannot save API calls to temporary preset
      sObj.remove("o");
      sObj.remove("v");
      sObj.remove("time");
      sObj.remove(F("error"));
      sObj.remove(F("psave"));
      if (sObj["n"].isNull()) sObj["n"] = saveName;
      initPresetsFile(); // just in case if someone deleted presets.json using /edit
      tkr_mfile->writeObjectToFileUsingId(getPresetsFileName(index != PRESET_ID_TEMP), index, tkr_jsona->pDoc);    
      
      tkr_anim->presetsModifiedTime = toki.second(); //unix time  

      tkr_mfile->updateFSInfo();

    } 
    else 
    {
  
      // store playlist
      // WARNING: playlist will be loaded in json.cpp after this call and will have repeat counter increased by 1
      includeBri   = true; // !sObj["on"].isNull();
      playlistSave = true;

    }
  }
  
  

}


void mAnimatorLight::deletePreset(uint16_t index) 
{

  StaticJsonDocument<24> empty;
  tkr_mfile->writeObjectToFileUsingId(getPresetsFileName(), index, &empty);
  tkr_anim->presetsModifiedTime = toki.second(); //unix time
  tkr_mfile->updateFSInfo();

}


void mAnimatorLight::ScanPresetsFile_GeneratePlaylistIDsFromPSN_2()
{
  ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN_2() begin"));  Serial.flush();

  uint32_t t_start = millis();

  #ifdef ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA
  PresetFileMeta meta;
  bool haveMeta = LoadPresetFileMeta(meta);

  if (!haveMeta) {
    // No meta file yet or failed to read → defaults already set in Load
    ALOG_INF(PSTR("ScanPresetsFile...: no presets_meta.json, using defaults"));
  }

  if (!meta.enablePsn) {
    ALOG_INF(PSTR("PSN processing disabled via presets_meta.json.EnablePSN"));
    return;
  }
  #endif

  // Resolve persistent presets file name (PROGMEM-safe)
  char presetsFileName[33];
  strncpy_P(presetsFileName, getPresetsFileName(true), 32);
  presetsFileName[32] = '\0';

  ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN_2() %s"),presetsFileName);  Serial.flush();

  // Sanity: if presets.json doesn't exist, nothing to do
  if (!FILE_SYSTEM.exists(presetsFileName)) {
    ALOG_WRN(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: %s not found"), presetsFileName);
    return;
  }
  ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN_2() B"));  Serial.flush();

#ifdef ENABLE_DEBUGFEATURE_LIGHTING__PLAYLIST_PSN_TO_PS_CREATE_BACKUP_FILE
  // --- Create backup: presets_bu.json ---
  {
    const char *backupName = "/presets_bu.json";

    // Remove old backup if present
    if (FILE_SYSTEM.exists(backupName)) {
      FILE_SYSTEM.remove(backupName);
    }

    File src = FILE_SYSTEM.open(presetsFileName, "r");
    if (!src) {
      ALOG_WRN(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: failed to open %s for backup"), presetsFileName);
      return;
    }

    File dst = FILE_SYSTEM.open(backupName, "w");
    if (!dst) {
      ALOG_WRN(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: failed to open %s for backup"), backupName);
      src.close();
      return;
    }

    uint8_t buf[256];
    while (true) {
      size_t n = src.read(buf, sizeof(buf));
      if (!n) break;
      dst.write(buf, n);
    }

    src.close();
    dst.close();

    ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: backup created as %s"), backupName);
  }
#endif // ENABLE_DEBUGFEATURE_LIGHTING__PLAYLIST_PSN_TO_PS_CREATE_BACKUP_FILE

  const char *fname = getPresetsFileName(true); // used by tkr_mfile helpers

  // One doc reused for all JSON work (both passes).
  DynamicJsonDocument doc(2048);

  // Upper bound on how many entries we expect in a playlist psn[]
  static const uint8_t MAX_PSN_PER_PLAYLIST = 32;

  // --- PASS 0: build name->id table for all presets 1..250 (in RAM) ---

  struct PresetNameEntry {
    uint8_t id;
    char    name[33]; // match WLED default name length + NUL
  };

  // Static to keep it out of stack; 251 entries is ~8.5kB, fine in .bss.
  static PresetNameEntry nameTable[251];
  uint8_t nameCount = 0;

  for (uint8_t presetId = 1; presetId < 251; presetId++) {
    doc.clear();
    if (!tkr_mfile->readObjectFromFileUsingId(fname, presetId, &doc)) {
      continue; // unused / invalid preset index
    }

    JsonObject fdo   = doc.as<JsonObject>();
    const char* cname = fdo["n"];
    if (!cname || !cname[0]) {
      continue; // presets without a name are not candidates for psn resolution
    }

    if (nameCount >= 251) {
      // Shouldn't really happen, but guard anyway
      break;
    }

    nameTable[nameCount].id = presetId;
    strlcpy(nameTable[nameCount].name, cname, sizeof(nameTable[nameCount].name));
    nameCount++;
  }

  ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: built name table with %u entries"),
           (unsigned)nameCount);
  Serial.flush();

  auto findIdByName = [&](const char *targetName) -> uint8_t {
    if (!targetName || !targetName[0]) return 0;
    for (uint8_t i = 0; i < nameCount; i++) {
      if (strcasecmp(nameTable[i].name, targetName) == 0) {
        return nameTable[i].id;
      }
    }
    return 0;
  };

  // --- PASS 1: for each preset with playlist.psn, regenerate playlist.ps ---

  for (uint8_t playlistId = 1; playlistId < 251; playlistId++) {
    doc.clear();

    if (!tkr_mfile->readObjectFromFileUsingId(fname, playlistId, &doc)) {
      continue;  // preset index unused
    }

    JsonObject fdo      = doc.as<JsonObject>();
    JsonObject playlist = fdo["playlist"];
    if (playlist.isNull()) continue;

    JsonArray psn = playlist["psn"];
    if (psn.isNull() || psn.size() == 0) continue;

    // Copy psn names into a small local array to avoid dangling pointers
    char   psnNames[MAX_PSN_PER_PLAYLIST][33];
    uint8_t psnCount = 0;

    for (const char* name : psn) {
      if (psnCount >= MAX_PSN_PER_PLAYLIST) {
        ALOG_WRN(
          PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: preset %d psn truncated at %u entries"),
          playlistId, (unsigned)MAX_PSN_PER_PLAYLIST
        );
        break;
      }
      if (!name) {
        psnNames[psnCount][0] = '\0';
      } else {
        strlcpy(psnNames[psnCount], name, sizeof(psnNames[psnCount]));
      }
      psnCount++;
    }

    ALOG_INF(
      PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: preset %d has psn[%u], regenerating ps"),
      playlistId, (unsigned)psnCount
    );
    Serial.flush();

    // Resolve each psn name using the pre-built name table
    uint8_t psIds[MAX_PSN_PER_PLAYLIST];
    for (uint8_t i = 0; i < psnCount; i++) {
      const char* targetName = psnNames[i];
      uint8_t foundId = findIdByName(targetName);

      if (!foundId) {
        ALOG_WRN(
          PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN: name '%s' in preset %d not found, mapping to 0"),
          targetName ? targetName : "(null)", playlistId
        );
        Serial.flush();
      }

      psIds[i] = foundId;
    }

    // Re-read the playlist preset so we have its full JSON again
    doc.clear();
    if (!tkr_mfile->readObjectFromFileUsingId(fname, playlistId, &doc)) {
      continue; // something odd; skip writing
    }

    fdo      = doc.as<JsonObject>();
    playlist = fdo["playlist"];
    if (playlist.isNull()) continue;

    JsonArray ps = playlist["ps"];
    if (!ps.isNull()) {
      ps.clear();
    } else {
      ps = playlist.createNestedArray("ps");
    }

    for (uint8_t i = 0; i < psnCount; i++) {
      ps.add(psIds[i]);
    }

    // Write back updated preset
    tkr_mfile->writeObjectToFileUsingId(fname, playlistId, &doc);
  }


#ifdef ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA
  uint32_t t_elapsed = millis() - t_start;

  meta.parserVersion = kPresetMetaParserVersion;
  if (meta.lastScanMs != t_elapsed) {
    meta.lastScanMs = t_elapsed;
    SavePresetFileMeta(meta); // if FS is *really* full, this can still fail, but it's a tiny file
  }
#endif

ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN_2() end, took %u ms"),
         (unsigned)t_elapsed);


  ALOG_INF(PSTR("ScanPresetsFile_GeneratePlaylistIDsFromPSN_2() end"));
  Serial.flush();
}


#endif // ENABLE_FEATURE_LIGHTING__CORE__PRESETS