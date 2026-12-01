#ifndef _CONFIG_USER_FIRMWARE_CUSTOM_SECRET_COLORADO26_H
#define _CONFIG_USER_FIRMWARE_CUSTOM_SECRET_COLORADO26_H

#include "2_CoreSystem/mGlobalMacros.h"
#include "2_CoreSystem/11_Languages/mLanguageDefault.h"


/*******************************************************************************************************************************************************************************************************************
 * COLORADO 2026 — NOVEMBER CHRISTMAS LIGHTING DEVELOPMENT PLAN
 *
 * Goal: Develop and validate all Christmas 2026 presets/playlists during November,
 * using test hardware, ready for deployment on the full installations in December.
 *
 * TODO:
 * 1. OUTSIDE TREES: Run three ESP32 controllers with 100 LEDs each, testing presets
 *    intended for the full 2000–4000 LED installations. Maintain one presets.json
 *    for both TEST1 and DEPLOYED configurations.
 *
 * 2. PRESET MIGRATION: Review 2025 presets individually and update for the new
 *    effects, blending and transition architecture. Replace absolute grouping
 *    with GPB (GroupingBands) or GPP (GroupingPerc) where appropriate.
 *
 * 3. PLAYLIST NAME REFERENCES: Make playlist.psn[] the authoritative list of
 *    preset names, with playlist.ps[] generated as cached numeric IDs.
 *    Runtime playlist loading must prefer ps[] and retain entries in RAM.
 *
 * 4. MANUAL REINDEX: Improve the existing PSN-to-PS scanner with duplicate/missing
 *    name validation, safe file updates and a manual "Reindex Playlists" button
 *    in /lights/playlist_viewer. Avoid expensive automatic rescanning.
 *
 * 5. PYTHON PRESET LIBRARY: Develop a reusable collection of named presets and a
 *    Python generator to assemble device-specific presets.json files, assign IDs,
 *    resolve playlist names and validate references before deployment.
 *
 * 6. 2D ICICLES: Use one HUB75 panel configured as 120x10 (120 vertical drops of
 *    10 LEDs) to develop and test icicle effects and playlists for the physical
 *    house installation.
 *
 * 7. 2D HUB75: Use the second HUB75 panel to independently develop and test
 *    general 2D effects, presets and playlists.
 *
 * 8. NOVEMBER SOAK TESTING: Run independent playlists across all three device
 *    categories, monitoring crashes, MQTT responsiveness, effect performance,
 *    transitions and visual consistency.
 *
 * 9. DECEMBER DEPLOYMENT: Switch outside-tree firmware from TEST1 to DEPLOYED,
 *    retaining the validated preset files. Deploy physical icicles and finalize
 *    the production playlists.
 *
 * Preset directories:
 *   notes/PresetJsonFiles/November2026/xmas26_outside_trees/
 *   notes/PresetJsonFiles/November2026/2d_icicles/
 *   notes/PresetJsonFiles/November2026/2d_hub75/
 * 
 * right, so the "python library of presets/playlists to let me create presets.json file" will be a long term goal. I think a nice python script which actually creates a GUI (like I did for spectra) to design the playlists from the preset list read from the library, then have it able to create presets and playlists, to update the library, and to write out as /folder/presets.json where folder is the datetime so we easily have new presets made, later we can also target a device IP to upload the file directly, equally, load/read the presets.json from a esp32 into the gui over the IP?
This will be a nice way to centrally generate, and perhaps a nicer way to sidestep the long psn to ps on device creation. 





while the thought is in my head, can you also use the node discovery we did on the esp32, to find any esp32 with pulsar on it? and hence, have a tab on the gui which lets me find devices, and download (load into the UI), download their presets.json, upload new etc


*******************************************************************************************************************************************************************************************************************/


/***
 * Devices:
 * hollow1 -> xmas1  [100 leds as start of xmas whitehall]
 * hollow2 -> xmas2  [meadows front]
 * hollow3 -> xmas3  [meadows side]
 * meadows_icicle_2d (create as a 2d matrix, with 10 pixel drops) - virtual
 * meadows_icicle_hub75 (do matrix of 10 pixel drops, 20*5 = 1000 pixel total. ie emulate with top of matrix)
 * 100leds+pir: TV backlight (standby mode)
 * living radar
 * cam1: south facing top
 * cam2: outside bedroom socket
 * 
 */




// use playlists on both matrix panels, so they run over tests. Which at midnight to 7am should be using the black/solid


//maybe single radar by fire, to detect motion? add radar and PIR, or over by food


// pulsar_mapped_h_cone // ie make like whitehall 3d mapped, I want to get the santa hat rotation down it
        // needs a mode that aids this, eg pixel forge? with "save to fileystem" which creates the mapped file saved, also allow "load" in that mode. So have special file for it.


/**************************************************************************************************************************************************
***************************************************************************************************************************************************
****** Enable Defines*******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/


// #define DEVICE_COLORADO26__LIGHT01__HALLOWEEN
// #define DEVICE_COLORADO26__LIGHT02__HALLOWEEN
// #define DEVICE_COLORADO26__LIGHT03__HALLOWEEN
// #define DEVICE_COLORADO26__LIGHT01__WHITEHALL_FRONT
// #define DEVICE_COLORADO26__LIGHT02__MEADOWS_FRONT
// #define DEVICE_COLORADO26__LIGHT03__MEADOWS_SIDE
// #define DEVICE_COLORADO26__BEDROOM__HUB75E_ESP32S3_N16R8_01
// #define DEVICE_COLORADO26__BEDROOM__HUB75E_ESP32S3_N16R8_02
// #define DEVICE_COLORADO26__MEADOWS__ICICLE_HUB75

/**
 * String of 100 behind TV
 * Use: Nightlight only 
 * Status: On all the time
 * Will enter standby mode, as red, darkest.
 * Motion of PIR will turn them on for 1 minutes, then 1 minute fade to standby.
**/
// #define DEVICE_COLORADO26__MOTION_STANDBY_LED_STRING_01

/**
 * WEBCAM 1-3, other page
 * LOCATION: At fridge, facing stairs
 * LOCATION: Behind bed outside, facing mountains
 * LOCATION: ?
**/
// #define DEVICE_TESTBED_WEBCAM_ARDUINO

/***
 * GPS Devices: 
 * * GPS + 9axis, to nextion panel, just do multiline mode? or full UI.
 * Have it log to an SD card, which I can open on my computer later with a NDJSON->GPX conversion
 * LOCATION: Make for car, use my battery back.
 * 
 * 
 * GPS?
 * - Serial GPS to esp32
 * -- Create poll method
 * -- Create interrupt driven method (using uart module)
 * -- NMEA method
 * -- UBLOX method
 * -- TTL UART connectors so GUI can configure and sniff. Where is my GPS sniffer build (used to be in my room) */
// Yes, lets make a new board "GPS+Motion+SD Logger"
// Ie get my 2 9-axis DMOF boards, and have them write to an sd card. Make 2? 
// This would let me get the sd card file to google earth pro pipeline, and python reading working.
// Test in CO, but should be a new device.





/**************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE Defines*******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/



#ifdef DEVICE_COLORADO26__LIGHT01__HALLOWEEN

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light01__halloween"
  #endif

  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif

  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif

  #define DEVICENAME_ROOMHINT_CTR "Colorado"

  // =========================================================
  // Network
  // =========================================================

  #define USE_NETWORK_TEMPLATE
  #define USE_NETWORK_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(NETWORK_TEMPLATE)
  "{"
    "\"Version\":1,"

    "\"Interface\":{"
      "\"Policy\":{"
        "\"PreferOrder\":[\"Ethernet\",\"WiFi\",\"Cellular\"],"
        "\"AllowMultipleActive\":true,"
        "\"BlockRemoteMqttWhenLocalAvailable\":true"
      "}"
    "},"

    "\"WiFi\":{"
      "\"EN\":true,"
      "\"Backoff\":[5,60,600],"

      "\"Mode\":{"
        "\"STA\":true,"
        "\"AP\":true,"
        "\"STA_AP\":true,"
        "\"APBootMins\":10,"
        "\"APOnSTAFail\":true,"
        "\"APFailDelayMins\":0,"
        "\"APAlwaysOn\":true"
      "},"

      "\"Station\":{"
        "\"Profiles\":["
          "{"
            "\"SSID\":\"" STA_SSID1 "\","
            "\"Password\":\"" STA_PASS1 "\""
          "}"
        "],"

        "\"IPv4\":{"
          "\"Static\":false,"
          "\"IP\":\"0.0.0.0\","
          "\"Gateway\":\"0.0.0.0\","
          "\"Subnet\":\"0.0.0.0\","
          "\"DNS1\":\"0.0.0.0\","
          "\"DNS2\":\"0.0.0.0\""
        "}"
      "},"

      "\"SoftAP\":{"
        "\"SSID\":\"" DEVICENAME_CTR "\","
        "\"Password\":\"Michael26\","
        "\"Channel\":1"
      "}"
    "},"

    "\"Ethernet\":{"
      "\"EN\":false"
    "},"

    "\"MQTT\":{"
      "\"EN\":true,"

      "\"UpdateSeconds\":{"
        "\"IfChanged\":1,"
        "\"TelePeriod\":60,"
        "\"ConfigPeriod\":60"
      "},"

      "\"Brokers\":["
        "{"
          "\"Id\":\"home\","
          "\"EN\":true,"
          "\"Host\":\"" MQTT_HOST "\","
          "\"Port\":" STR(MQTT_PORT) ","
          "\"User\":\"\","
          "\"Password\":\"\","
          "\"TopicPrefix\":\"" DEVICENAME_CTR "\","
          "\"ClientName\":\"" DEVICENAME_CTR "\","
          "\"Backoff\":[5,10,60],"
          "\"Transport\":[\"WiFi\"],"
          "\"PrefTransport\":[\"WiFi\"],"
          "\"OutgoingLevel\":3,"
          "\"OutgoingLimiterMs\":0"
        "}"
      "]"
    "}"
  "}";

  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":13,
        "ColourOrder":"GBR",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":100
      }
    ],
    "Segments":[
      {
        "Name":"Halloween",
        "PixelRange":[0,100],
        "ColourPalette":"Holloween OPY",
        "ColourType":3,
        "Effects":{
          "Function":"Candles",
          "Speed":88,
          "Intensity":255,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":100
  }
  )=====";

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif


#ifdef DEVICE_COLORADO26__LIGHT02__HALLOWEEN

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light02__halloween"
  #endif

  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif

  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif

  #define DEVICENAME_ROOMHINT_CTR "Colorado"

  // =========================================================
  // Network
  // =========================================================

  #define USE_NETWORK_TEMPLATE
  #define USE_NETWORK_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(NETWORK_TEMPLATE)
  "{"
    "\"Version\":1,"

    "\"Interface\":{"
      "\"Policy\":{"
        "\"PreferOrder\":[\"Ethernet\",\"WiFi\",\"Cellular\"],"
        "\"AllowMultipleActive\":true,"
        "\"BlockRemoteMqttWhenLocalAvailable\":true"
      "}"
    "},"

    "\"WiFi\":{"
      "\"EN\":true,"
      "\"Backoff\":[5,60,600],"

      "\"Mode\":{"
        "\"STA\":true,"
        "\"AP\":true,"
        "\"STA_AP\":true,"
        "\"APBootMins\":10,"
        "\"APOnSTAFail\":true,"
        "\"APFailDelayMins\":0,"
        "\"APAlwaysOn\":true"
      "},"

      "\"Station\":{"
        "\"Profiles\":["
          "{"
            "\"SSID\":\"" STA_SSID1 "\","
            "\"Password\":\"" STA_PASS1 "\""
          "}"
        "],"

        "\"IPv4\":{"
          "\"Static\":false,"
          "\"IP\":\"0.0.0.0\","
          "\"Gateway\":\"0.0.0.0\","
          "\"Subnet\":\"0.0.0.0\","
          "\"DNS1\":\"0.0.0.0\","
          "\"DNS2\":\"0.0.0.0\""
        "}"
      "},"

      "\"SoftAP\":{"
        "\"SSID\":\"" DEVICENAME_CTR "\","
        "\"Password\":\"Michael26\","
        "\"Channel\":1"
      "}"
    "},"

    "\"Ethernet\":{"
      "\"EN\":false"
    "},"

    "\"MQTT\":{"
      "\"EN\":true,"

      "\"UpdateSeconds\":{"
        "\"IfChanged\":1,"
        "\"TelePeriod\":60,"
        "\"ConfigPeriod\":60"
      "},"

      "\"Brokers\":["
        "{"
          "\"Id\":\"home\","
          "\"EN\":true,"
          "\"Host\":\"" MQTT_HOST "\","
          "\"Port\":" STR(MQTT_PORT) ","
          "\"User\":\"\","
          "\"Password\":\"\","
          "\"TopicPrefix\":\"" DEVICENAME_CTR "\","
          "\"ClientName\":\"" DEVICENAME_CTR "\","
          "\"Backoff\":[5,10,60],"
          "\"Transport\":[\"WiFi\"],"
          "\"PrefTransport\":[\"WiFi\"],"
          "\"OutgoingLevel\":3,"
          "\"OutgoingLimiterMs\":0"
        "}"
      "]"
    "}"
  "}";

  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":13,
        "ColourOrder":"GBR",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":100
      }
    ],
    "Segments":[
      {
        "Name":"Halloween",
        "PixelRange":[0,100],
        "ColourPalette":"Holloween OP",
        "ColourType":3,
        "Effects":{
          "Function":"Candles",
          "Speed":88,
          "Intensity":255,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":100
  }
  )=====";


  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif




#ifdef DEVICE_COLORADO26__LIGHT03__HALLOWEEN

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light03__halloween"
  #endif

  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif

  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif

  #define DEVICENAME_ROOMHINT_CTR "Colorado"

  // =========================================================
  // Network
  // =========================================================

  #define USE_NETWORK_TEMPLATE
  #define USE_NETWORK_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(NETWORK_TEMPLATE)
  "{"
    "\"Version\":1,"

    "\"Interface\":{"
      "\"Policy\":{"
        "\"PreferOrder\":[\"Ethernet\",\"WiFi\",\"Cellular\"],"
        "\"AllowMultipleActive\":true,"
        "\"BlockRemoteMqttWhenLocalAvailable\":true"
      "}"
    "},"

    "\"WiFi\":{"
      "\"EN\":true,"
      "\"Backoff\":[5,60,600],"

      "\"Mode\":{"
        "\"STA\":true,"
        "\"AP\":true,"
        "\"STA_AP\":true,"
        "\"APBootMins\":10,"
        "\"APOnSTAFail\":true,"
        "\"APFailDelayMins\":0,"
        "\"APAlwaysOn\":true"
      "},"

      "\"Station\":{"
        "\"Profiles\":["
          "{"
            "\"SSID\":\"" STA_SSID1 "\","
            "\"Password\":\"" STA_PASS1 "\""
          "}"
        "],"

        "\"IPv4\":{"
          "\"Static\":false,"
          "\"IP\":\"0.0.0.0\","
          "\"Gateway\":\"0.0.0.0\","
          "\"Subnet\":\"0.0.0.0\","
          "\"DNS1\":\"0.0.0.0\","
          "\"DNS2\":\"0.0.0.0\""
        "}"
      "},"

      "\"SoftAP\":{"
        "\"SSID\":\"" DEVICENAME_CTR "\","
        "\"Password\":\"Michael26\","
        "\"Channel\":1"
      "}"
    "},"

    "\"Ethernet\":{"
      "\"EN\":false"
    "},"

    "\"MQTT\":{"
      "\"EN\":true,"

      "\"UpdateSeconds\":{"
        "\"IfChanged\":1,"
        "\"TelePeriod\":60,"
        "\"ConfigPeriod\":60"
      "},"

      "\"Brokers\":["
        "{"
          "\"Id\":\"home\","
          "\"EN\":true,"
          "\"Host\":\"" MQTT_HOST "\","
          "\"Port\":" STR(MQTT_PORT) ","
          "\"User\":\"\","
          "\"Password\":\"\","
          "\"TopicPrefix\":\"" DEVICENAME_CTR "\","
          "\"ClientName\":\"" DEVICENAME_CTR "\","
          "\"Backoff\":[5,10,60],"
          "\"Transport\":[\"WiFi\"],"
          "\"PrefTransport\":[\"WiFi\"],"
          "\"OutgoingLevel\":3,"
          "\"OutgoingLimiterMs\":0"
        "}"
      "]"
    "}"
  "}";

  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":13,
        "ColourOrder":"GBR",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":100
      }
    ],
    "Segments":[
      {
        "Name":"Halloween",
        "PixelRange":[0,100],
        "ColourPalette":"Holloween OPY",
        "ColourType":3,
        "Effects":{
          "Function":"Candles",
          "Speed":88,
          "Intensity":255,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":100
  }
  )=====";


  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif


/////////////////////////////////////////////////////////////////////// xmas testers now




#ifdef DEVICE_COLORADO26__LIGHT01__WHITEHALL_FRONT
  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light01__halloween"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif

  #define DEVICENAME_ROOMHINT_CTR "Colorado"

// making show as physically there, or, in test in full compile method
  // #define FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED
  // #define FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS

  
  // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  // #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  // #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  // #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE



  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================


  #ifdef FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[
          {
            "real_pin":4,
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":300
          },
          {
            "Pin":18,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":300,
            "Length":300
          },
          {
            "Pin":19,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":600,
            "Length":300
          },
          {
            "Pin":21,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":900,
            "Length":300
          },
          {
            "Pin":16,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":1200,
            "Length":300
          },
          {
            "Pin":17,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":1500,
            "Length":300
          },
          {
            "Pin":22,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":1800,
            "Length":300
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,2100],
            "ColourPalette":"Snowy 02",
            "Effects": {
              "Function":"Static",
              "Speed":127,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 1000
            },
            "BrightnessRGB": 100,
            "Preset":{"Load":208}
          }
        ],
        "BrightnessRGB": 100
      }
      )=====";

      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"    
          // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"25\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"33\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
          #ifdef USE_MODULE_SENSORS_BUTTONS
          "\"35\":\"" D_GPIO_KEY1_INV_CTR  "\","
          "\"34\":\"" D_GPIO_KEY2_INV_CTR  "\","
          "\"0\":\"" D_GPIO_KEY3_INV_CTR  "\""
          #endif
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";

  #endif

  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
      R"=====(
      {
        "BusConfig":[
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":100
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,100],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects":{
              "Function":"Candles",
              "Speed":88,
              "Intensity":255,
              "Grouping":1,
              "RateMs":20
            },
            "BrightnessRGB":100
          }
        ],
        "BrightnessRGB":100
      }
      )=====";

      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";


  #endif

  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_1000LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[      
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":1000
          }
        ],
        "Segments":[
          {
            "Name":"Bus 1",
            "PixelRange": [
              0,
              1000
            ],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects": {
              "Function":"Static",
              "Speed":255,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 20
            },
            "BrightnessRGB": 100,
            "Preset":{"Load":20207}
          }
        ],
        "BrightnessRGB": 100
      }
      )=====";
      
      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";

  #endif

#endif


#ifdef DEVICE_COLORADO26__LIGHT02__MEADOWS_FRONT
  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light02__halloween"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Colorado"


  


  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================


  #ifdef FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED

      #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
      #define MAX_LED_MEMORY 64000*5
      
      #define MAX_NUM_SEGMENTS 16

      /**
       * @brief tree physical wiring connections
       * 16 outputs
       * 
       * C1L1 
       * 
       * 13g,12g,14g,27g,26g,25g,33g,32g
       * 4g,16g,17g,-,1,18g,19g,21g,-,-,22g,23g
       * 
       * 17T
       * 16R
       * 
       * 
       * Grouped by shifter clusters
       * 1  3         9   11
       * 2  4         10  12
       * -  -  ESP32  -    -
       * 5  7         13  15
       * 6  8         14  16
       * 
       * Grouped by shifter clusters (PINS)
       * 4   16R      13  14
       * 18  17T      12  27
       * -  -  ESP32  -    -
       * 19  22       26  25*
       * 21  23       32  33*
       * * are not being used on this tree
       */

      /**
       * @brief tree physical wiring connections
       * 16 outputs
       */
      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[
          {
            "n":"L1",
            "Pin":4,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":250
          },
          {
            "n":"L1",
            "Pin":18,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":250,
            "Length":250
          },
          {
            "n":"L1",
            "Pin":16,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":500,
            "Length":250
          },
          {
            "n":"L1",
            "Pin":17,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":750,
            "Length":250
          },
          {
            "n":"L1",
            "Pin":19,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1000,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":21,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1200,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":22,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1400,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":23,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1600,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":13,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1800,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":12,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":2000,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":14,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":2200,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":27,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":2400,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":26,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":2600,
            "Length":200
          },
          {
            "n":"L1",
            "Pin":32,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":2800,
            "Length":200
          }
        ],
        "Segment0": {
          "PixelRange": [
            0,
            3000
          ],
          "ColourPalette":"Snowy 02",
          "Palette2":"Cold White",
          "Effects": {
            "Function":"Static",
            "Intensity":1,
            "Speed":255,
            "Grouping":1,
            "Decimate":4,
            "Custom1":255,
            "Custom2":220,
            "RateMs": 1000
          },
          "BrightnessRGB": 100,
          "BrightnessCCT": 0
        },
        "BrightnessRGB": 100,
        "BrightnessCCT": 0,
        "Preset":{"Load":20207}
      }
      )=====";

      
      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"    
          // "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
          // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"25\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          "\"33\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          #ifdef USE_MODULE_SENSORS_BUTTONS
          "\"35\":\"" D_GPIO_KEY1_INV_CTR  "\","
          "\"34\":\"" D_GPIO_KEY2_INV_CTR  "\","
          "\"0\":\"" D_GPIO_KEY3_INV_CTR  "\""
          #endif
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";

  #endif

  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE

      DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
      R"=====(
      {
        "BusConfig":[
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":100
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,100],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects":{
              "Function":"Candles",
              "Speed":88,
              "Intensity":255,
              "Grouping":1,
              "RateMs":20
            },
            "BrightnessRGB":100
          }
        ],
        "BrightnessRGB":100,
        "Preset":{"Load":20207}
      }
      )=====";

      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";


  #endif

#endif




#ifdef DEVICE_COLORADO26__LIGHT03__MEADOWS_SIDE
  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light03__halloween"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Halloween 100 LEDs#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Halloween;Optional SoftAP"
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Colorado"

// #define FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED
  // #define FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS


  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================


  #ifdef FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[      
          {
            "Pin":16,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":300
          },
          {
            "Pin":17,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":300,
            "Length":300
          },
          {
            "Pin":2,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":600,
            "Length":300
          },
          {
            "Pin":4,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":900,
            "Length":300
          },
          {
            "Pin":5,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1200,
            "Length":300
          },
          {
            "Pin":12,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1500,
            "Length":300
          },
          {
            "Pin":14,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1800,
            "Length":200
          }
        ],
        "Segments":[
          {
            "Name":"Bus 1",
            "PixelRange": [
              0,
              2000
            ],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects": {
              "Function":"Static",
              "Speed":255,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 20
            },
            "BrightnessRGB": 100
          }
        ],
        "BrightnessRGB": 100
      }
      )=====";

  #endif

  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
      R"=====(
      {
        "BusConfig":[
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":100
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,100],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects":{
              "Function":"Candles",
              "Speed":88,
              "Intensity":255,
              "Grouping":1,
              "RateMs":20
            },
            "BrightnessRGB":100
          }
        ],
        "BrightnessRGB":100,
        "Preset":{"Load":20207}
      }
      )=====";

      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";


  #endif

#endif



#ifdef DEVICE_COLORADO26__LIGHT04__MEADOWS_SERIAL
  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__light04__meadows_serial"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Colorado Meadows 04 Serial LEDs#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR "Colorado Meadows;Optional SoftAP"
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Colorado"

// #define FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED
  // #define FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS


  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================


  #ifdef FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[      
          {
            "Pin":16,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":300
          },
          {
            "Pin":17,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":300,
            "Length":300
          },
          {
            "Pin":2,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":600,
            "Length":300
          },
          {
            "Pin":4,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":900,
            "Length":300
          },
          {
            "Pin":5,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1200,
            "Length":300
          },
          {
            "Pin":12,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1500,
            "Length":300
          },
          {
            "Pin":14,
            "ColourOrder":"RGB",
            "BusType":"WS2812_RGB",
            "Start":1800,
            "Length":200
          }
        ],
        "Segments":[
          {
            "Name":"Bus 1",
            "PixelRange": [
              0,
              2000
            ],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects": {
              "Function":"Static",
              "Speed":255,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 20
            },
            "BrightnessRGB": 100
          }
        ],
        "BrightnessRGB": 100
      }
      )=====";

  #endif

  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_100LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE

      DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
      R"=====(
      {
        "BusConfig":[
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":100
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,100],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects":{
              "Function":"Candles",
              "Speed":88,
              "Intensity":255,
              "Grouping":1,
              "RateMs":20
            },
            "BrightnessRGB":100
          }
        ],
        "BrightnessRGB":100
      }
      )=====";

      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";


  #endif
  
  #ifdef FIRMWARE_DEVBUILD___LIGHTING_TEST_1000LEDS

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[      
          {
            "Pin":13,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "Length":1000
          }
        ],
        "Segments":[
          {
            "Name":"Bus 1",
            "PixelRange": [
              0,
              1000
            ],
            "ColourPalette":"Snowy 02",
            "ColourType":3,
            "Effects": {
              "Function":"Static",
              "Speed":255,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 20
            },
            "BrightnessRGB": 100
          }
        ],
        "BrightnessRGB": 100
      }
      )=====";
      
      #define USE_MODULE_TEMPLATE
      DEFINE_PGM_CTR(MODULE_TEMPLATE) 
      "{"
        "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
        "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
        "\"" D_GPIO_NUMBER "\":{"
          "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
        "},"
        "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
        "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
      "}";

  #endif

#endif


//////////////////////////



/**
 * @brief
 *
 * Office HUB75E Test Panel
 * ESP32-S3 N16R8
 *
 * HUB75E 128x64 panel
 * 1/32 scan
 * 8192 logical pixels
 *
 * Physical HUB75 signals are hard-coded in BusHub75Matrix.
 * The lighting BusConfig "Pin" array is NOT GPIO numbering for HUB75.
 *
 * BusConfig Pin[] semantics:
 *
 *   Pin[0] -> Panel width
 *   Pin[1] -> Panel height
 *   Pin[2] -> Chain length
 *   Pin[3] -> Panel rows
 *   Pin[4] -> Panel columns
 *
 * For this panel:
 *
 *   "Pin":[128,64,1,1,1]
 *
 *
 * HUB75_I2S_CFG::i2s_pins order
 *
 *   R1, G1, B1,
 *   R2, G2, B2,
 *   A, B, C, D, E,
 *   LAT, OE, CLK
 *
 *
 *                              ESP32-S3 N16R8
 *
 *                          _______________________
 *                    3V3  |3V3                GND | GND
 *                    3V3  |3V3              GPIO43| UART0 TX
 *                    RST  |RST              GPIO44| UART0 RX
 *                      E  GPIO4             GPIO1 | spare
 *                      B  GPIO5             GPIO2 | spare
 *                      D  GPIO6            GPIO42 | JTAG / spare
 *                    LAT  GPIO7            GPIO41 | JTAG / spare
 *                     B2  GPIO8            GPIO40 | JTAG / spare
 *                     R2  GPIO9            GPIO39 | JTAG / spare
 *                     B1 GPIO10            GPIO38 | spare
 *                     R1 GPIO11            GPIO37 | MEM / unavailable
 *                     G1 GPIO12            GPIO36 | MEM / unavailable
 *                     G2 GPIO13            GPIO35 | MEM / unavailable
 *                  spare GPIO14             GPIO0 | STRAP fL / BOOT
 *                     OE GPIO15            GPIO45 | STRAP fH
 *                    CLK GPIO16            GPIO48 | spare
 *                      C GPIO17            GPIO47 | BIL RGB LED / spare
 *                      A GPIO18            GPIO21 | spare
 *         5V INPUT ONLY   |5V0          ^     GND | GND
 *                    GND  |GND  |USB| |COM|   GND | GND
 *                          _______________________
 *
 *
 * HUB75 signal allocation
 *
 * Colour data
 *
 *   R1  -> GPIO11
 *   G1  -> GPIO12
 *   B1  -> GPIO10
 *
 *   R2  -> GPIO9
 *   G2  -> GPIO13
 *   B2  -> GPIO8
 *
 * Row address
 *
 *   A   -> GPIO18
 *   B   -> GPIO5
 *   C   -> GPIO17
 *   D   -> GPIO6
 *   E   -> GPIO4
 *
 * Control
 *
 *   LAT -> GPIO7
 *   OE  -> GPIO15
 *   CLK -> GPIO16
 *
 *
 * Driver GPIO order
 *
 *   mxconfig.gpio = {
 *     11, 12, 10,       // R1, G1, B1
 *      9, 13,  8,       // R2, G2, B2
 *     18,  5, 17, 6, 4, // A, B, C, D, E
 *      7, 15, 16        // LAT, OE, CLK
 *   };
 *
 *
 * HUB75 connector mapping
 *
 *   R1  -> GPIO11
 *   G1  -> GPIO12
 *   B1  -> GPIO10
 *   GND -> GND
 *
 *   R2  -> GPIO9
 *   G2  -> GPIO13
 *   B2  -> GPIO8
 *   E   -> GPIO4
 *
 *   A   -> GPIO18
 *   B   -> GPIO5
 *   C   -> GPIO17
 *   D   -> GPIO6
 *
 *   CLK -> GPIO16
 *   LAT -> GPIO7
 *   OE  -> GPIO15
 *   GND -> GND
 *
 *
 * Reserved / deliberately avoided
 *
 *   GPIO0  -> STRAP fL / BOOT
 *   GPIO45 -> STRAP fH
 *   GPIO46 -> STRAP fH
 *
 *   GPIO19, GPIO20 -> Native USB
 *   GPIO35, GPIO36, GPIO37 -> Octal PSRAM / unavailable on N16R8
 *   GPIO39..GPIO42 -> Leave available for JTAG/debug
 *   GPIO43, GPIO44 -> UART0
 *
 *
 * Octal PSRAM pins exposed on this header
 *
 *   GPIO35 -> MEM / unavailable
 *   GPIO36 -> MEM / unavailable
 *   GPIO37 -> MEM / unavailable
 *
 *   GPIO38 -> usable
 *   GPIO39 -> usable
 *   GPIO40 -> usable
 *   GPIO41 -> usable
 *   GPIO42 -> usable
 *
 *
 * Useful spare GPIO
 *
 *   GPIO1
 *   GPIO2
 *   GPIO14
 *   GPIO21
 *   GPIO38
 *   GPIO48
 *
 *   GPIO39..GPIO42 -> usable, but deliberately kept free for JTAG/debug
 *   GPIO47 -> Built-in RGB LED; usable if onboard LED is not required
 *
 *
 * Power
 *
 *   Panel power is supplied separately at 5 V.
 *   ESP32 and panel grounds MUST be common.
 *
 *   Do not power the HUB75 panel through the ESP32 board 5 V pin.
 *
 *
 * Panel configuration
 *
 *   Resolution     -> 128 x 64
 *   Logical pixels -> 8192
 *   Scan rate      -> 1/32
 *   Interface      -> HUB75E
 * 
 * 01 is denser panel, so should use for 2d effects
 * 02 is on fridge, use for xmas26 testing. Both should use playlists for multiple testing
 *
 */
#ifdef DEVICE_COLORADO26__BEDROOM__HUB75E_ESP32S3_N16R8_01
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR          "coxmas24__redboard_01"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "testgroup"

  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM




  #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE


  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__RAY_TRACING

  /***********************************
  * SECTION: Enable Grouped
  ************************************/  

  /***********************************
  * SECTION: Network Configs
  ************************************/  

  /***********************************
   * SECTION: Lighting Configs
  ************************************/   


    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW


#define RT_COVERAGE_DEBUG

#define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
#define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_SM16208S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75E P2.5 CHIP",
        "BusType":"HUB75E",
        "ColourOrder":"GBR",
        "Start":0,
        "Length":8192
      }
    ],
    "MatrixConfig":[
      {
        "Width":128,
        "Height":64,
        "BottomStart":0,
        "RightStart":0,
        "Vertical":0,
        "Serpentine":0,
        "xOffset":0,
        "yOffset":0
      }
    ],
    "Segments":[
      {
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "ColourType":3,
        "Effects":{
          "Function":"Spaceships",
          "Speed":127,
          "Intensity":127,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":100
  }
  )=====";
      
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // END DEVICE


#ifdef DEVICE_COLORADO26__ROAMING__HUB75EP2_ESP32S3_AS_2D

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "co26_roaming__hub75e_esp32s3__as_2d"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Roaming HUB75 2D"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Roaming"

  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define BOARD_HAS_PSRAM

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_SM16208S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75E P2.5",
        "BusType":"HUB75E",
        "ColourOrder":"GBR",
        "Start":0,
        "Length":8192
      }
    ],
    "MatrixConfig":[
      {
        "Width":128,
        "Height":64,
        "BottomStart":0,
        "RightStart":0,
        "Vertical":0,
        "Serpentine":0,
        "xOffset":0,
        "yOffset":0
      }
    ],
    "Segments":[
      {
        "Name":"Full Matrix 128x64",
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "ColourType":3,
        "Effects":{
          "Function":"Spaceships",
          "Speed":127,
          "Intensity":127,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":30
  }
  )=====";

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif
#ifdef DEVICE_COLORADO26__ROAMING__HUB75EP2_ESP32S3_AS_1D

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "co26_roaming__hub75e_esp32s3__as_1d"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Roaming HUB75 1D"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Roaming"

  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define BOARD_HAS_PSRAM

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_SM16208S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75E P2.5 Linear",
        "BusType":"HUB75E",
        "ColourOrder":"GBR",
        "Start":0,
        "Length":8192
      }
    ],
    "Segments":[
      {
        "Name":"Linear 8192",
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "ColourType":3,
        "Effects":{
          "Function":"Static",
          "Speed":127,
          "Intensity":127,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":30
  }
  )=====";

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif
#ifdef DEVICE_COLORADO26__ROAMING__HUB75EP2_ESP32S3_AS_2D_ICICLE

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "co26_roaming__hub75e_esp32s3__as_2d_icicle"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Roaming HUB75 Icicle 2D"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Roaming"

  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define BOARD_HAS_PSRAM

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS
  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20

  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75E P2 Icicle",
        "BusType":"HUB75E",
        "ColourOrder":"BGR",
        "Start":0,
        "Length":8192
      }
    ],
    "MatrixConfig":[
      {
        "Width":128,
        "Height":64,
        "BottomStart":0,
        "RightStart":0,
        "Vertical":0,
        "Serpentine":0,
        "xOffset":0,
        "yOffset":0
      }
    ],
    "Segments":[
      {
        "Name":"Icicles 120x10",
        "PixelRange":[0,120,0,10],
        "ColourPalette":"Rainbow",
        "ColourType":3,
        "Effects":{
          "Function":"Snow Fall",
          "Speed":127,
          "Intensity":127,
          "Grouping":1,
          "RateMs":20
        },
        "BrightnessRGB":100
      },
      {
        "Name":"Unused Right",
        "PixelRange":[120,128,0,10],
        "ColourPalette":"Black",
        "Effects":{
          "Function":"Static",
          "Speed":127,
          "Intensity":0,
          "RateMs":10000
        },
        "BrightnessRGB":0
      },
      {
        "Name":"Unused Bottom",
        "PixelRange":[0,128,10,64],
        "ColourPalette":"Black",
        "Effects":{
          "Function":"Static",
          "Speed":127,
          "Intensity":0,
          "RateMs":10000
        },
        "BrightnessRGB":0
      }
    ],
    "BrightnessRGB":30
  }
  )=====";

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif














/**
 * @brief
 *
 * Office HUB75E Test Panel
 * ESP32-S3 N16R8
 *
 * HUB75E 128x64 panel
 * 1/32 scan
 * 8192 logical pixels
 *
 * Physical HUB75 signals are hard-coded in BusHub75Matrix.
 * The lighting BusConfig "Pin" array is NOT GPIO numbering for HUB75.
 *
 * BusConfig Pin[] semantics:
 *
 *   Pin[0] -> Panel width
 *   Pin[1] -> Panel height
 *   Pin[2] -> Chain length
 *   Pin[3] -> Panel rows
 *   Pin[4] -> Panel columns
 *
 * For this panel:
 *
 *   "Pin":[128,64,1,1,1]
 *
 *
 * HUB75_I2S_CFG::i2s_pins order
 *
 *   R1, G1, B1,
 *   R2, G2, B2,
 *   A, B, C, D, E,
 *   LAT, OE, CLK
 *
 *
 *                              ESP32-S3 N16R8
 *
 *                          _______________________
 *                    3V3  |3V3                GND | GND
 *                    3V3  |3V3              GPIO43| UART0 TX
 *                    RST  |RST              GPIO44| UART0 RX
 *                      E  GPIO4             GPIO1 | spare
 *                      B  GPIO5             GPIO2 | spare
 *                      D  GPIO6            GPIO42 | JTAG / spare
 *                    LAT  GPIO7            GPIO41 | JTAG / spare
 *                     B2  GPIO8            GPIO40 | JTAG / spare
 *                     R2  GPIO9            GPIO39 | JTAG / spare
 *                     B1 GPIO10            GPIO38 | spare
 *                     R1 GPIO11            GPIO37 | MEM / unavailable
 *                     G1 GPIO12            GPIO36 | MEM / unavailable
 *                     G2 GPIO13            GPIO35 | MEM / unavailable
 *                  spare GPIO14             GPIO0 | STRAP fL / BOOT
 *                     OE GPIO15            GPIO45 | STRAP fH
 *                    CLK GPIO16            GPIO48 | spare
 *                      C GPIO17            GPIO47 | BIL RGB LED / spare
 *                      A GPIO18            GPIO21 | spare
 *         5V INPUT ONLY   |5V0          ^     GND | GND
 *                    GND  |GND  |USB| |COM|   GND | GND
 *                          _______________________
 *
 *
 * HUB75 signal allocation
 *
 * Colour data
 *
 *   R1  -> GPIO11
 *   G1  -> GPIO12
 *   B1  -> GPIO10
 *
 *   R2  -> GPIO9
 *   G2  -> GPIO13
 *   B2  -> GPIO8
 *
 * Row address
 *
 *   A   -> GPIO18
 *   B   -> GPIO5
 *   C   -> GPIO17
 *   D   -> GPIO6
 *   E   -> GPIO4
 *
 * Control
 *
 *   LAT -> GPIO7
 *   OE  -> GPIO15
 *   CLK -> GPIO16
 *
 *
 * Driver GPIO order
 *
 *   mxconfig.gpio = {
 *     11, 12, 10,       // R1, G1, B1
 *      9, 13,  8,       // R2, G2, B2
 *     18,  5, 17, 6, 4, // A, B, C, D, E
 *      7, 15, 16        // LAT, OE, CLK
 *   };
 *
 *
 * HUB75 connector mapping
 *
 *   R1  -> GPIO11
 *   G1  -> GPIO12
 *   B1  -> GPIO10
 *   GND -> GND
 *
 *   R2  -> GPIO9
 *   G2  -> GPIO13
 *   B2  -> GPIO8
 *   E   -> GPIO4
 *
 *   A   -> GPIO18
 *   B   -> GPIO5
 *   C   -> GPIO17
 *   D   -> GPIO6
 *
 *   CLK -> GPIO16
 *   LAT -> GPIO7
 *   OE  -> GPIO15
 *   GND -> GND
 *
 *
 * Reserved / deliberately avoided
 *
 *   GPIO0  -> STRAP fL / BOOT
 *   GPIO45 -> STRAP fH
 *   GPIO46 -> STRAP fH
 *
 *   GPIO19, GPIO20 -> Native USB
 *   GPIO35, GPIO36, GPIO37 -> Octal PSRAM / unavailable on N16R8
 *   GPIO39..GPIO42 -> Leave available for JTAG/debug
 *   GPIO43, GPIO44 -> UART0
 *
 *
 * Octal PSRAM pins exposed on this header
 *
 *   GPIO35 -> MEM / unavailable
 *   GPIO36 -> MEM / unavailable
 *   GPIO37 -> MEM / unavailable
 *
 *   GPIO38 -> usable
 *   GPIO39 -> usable
 *   GPIO40 -> usable
 *   GPIO41 -> usable
 *   GPIO42 -> usable
 *
 *
 * Useful spare GPIO
 *
 *   GPIO1
 *   GPIO2
 *   GPIO14
 *   GPIO21
 *   GPIO38
 *   GPIO48
 *
 *   GPIO39..GPIO42 -> usable, but deliberately kept free for JTAG/debug
 *   GPIO47 -> Built-in RGB LED; usable if onboard LED is not required
 *
 *
 * Power
 *
 *   Panel power is supplied separately at 5 V.
 *   ESP32 and panel grounds MUST be common.
 *
 *   Do not power the HUB75 panel through the ESP32 board 5 V pin.
 *
 *
 * Panel configuration
 *
 *   Resolution     -> 128 x 64
 *   Logical pixels -> 8192
 *   Scan rate      -> 1/32
 *   Interface      -> HUB75E
 *
 */
#ifdef DEVICE_COLORADO26__BEDROOM__HUB75E_ESP32S3_N16R8_02
  // #ifndef DEVICENAME_CTR
  // #define DEVICENAME_CTR          "coxmas24__redboard_01"
  // #endif
  // #ifndef DEVICENAME_FRIENDLY_CTR
  // #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  // #endif
  // #ifndef DEVICENAME_DESCRIPTION_CTR
  // #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  // #endif
  // #define DEVICENAME_ROOMHINT_CTR "testgroup"

  /***********************************
  * SECTION: Enable Grouped
  ************************************/  

  // #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D
  // #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_1D

  /***********************************
  * SECTION: Network Configs
  ************************************/  

  /***********************************
   * SECTION: Lighting Configs
  ************************************/   

  
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW


  #ifdef ENABLE_LIGHTING_TEMPLATE__HUB75_AS_1D

    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {
          "Name":"HUB75E P2 CHIP",
          "BusType":"HUB75E",
          "ColourOrder":"BGR",
          "Start":0,
          "Length":8192
        }
      ],
      "Segments":[
        {
          "PixelRange":[0,8192],
          "ColourPalette":"Rainbow",
          "ColourType":3,
          "Effects":{
            "Function":"PS Ballpit",
            "Speed":127,
            "Intensity":127,
            "Grouping":1,
            "RateMs":20
          },
          "BrightnessRGB":100,
          "BrightnessCCT":0
        }
      ],
      "BrightnessRGB":30,
      "BrightnessCCT":0
    }
    )=====";
  #endif // ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D

  #ifdef ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D



  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM




  #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE



    #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D

    
    #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
    #define BOARD_HAS_PSRAM

    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {
          "Name":"HUB75E P2 CHIP",
          "BusType":"HUB75E",
          "ColourOrder":"BGR",
          "Start":0,
          "Length":8192
        }
      ],
      "MatrixConfig":[
        {
          "Width":128,
          "Height":64,
          "BottomStart":0,
          "RightStart":0,
          "Vertical":0,
          "Serpentine":0,
          "xOffset":0,
          "yOffset":0
        }
      ],
      "Segments":[
        {
          "PixelRange":[0,8192],
          "ColourPalette":"Rainbow",
          "ColourType":3,
          "Effects":{
            "Function":"PS Ballpit",
            "Speed":100,
            "Intensity":220,
            "Custom1":70,
            "Custom2":180,
            "Custom3":31,
            "Check3":1,
            "Grouping":1,
            "RateMs":20
          },
          "BrightnessRGB":100,
          "BrightnessCCT":0
        }
      ],
      "BrightnessRGB":30,
      "BrightnessCCT":0
    }
    )=====";
  #endif // ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D
      
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  
  #ifdef ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D_TEST
  
  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM




  #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE


  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__RAY_TRACING

  /***********************************
  * SECTION: Enable Grouped
  ************************************/  

  /***********************************
  * SECTION: Network Configs
  ************************************/  

  /***********************************
   * SECTION: Lighting Configs
  ************************************/   


    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW


#define RT_COVERAGE_DEBUG


    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S


      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75E P2.5 CHIP",
        "BusType":"HUB75E",
        "ColourOrder":"RBG",
        "Start":0,
        "Length":8192
      }
    ],
    "MatrixConfig":[
      {
        "Width":128,
        "Height":64,
        "BottomStart":0,
        "RightStart":0,
        "Vertical":0,
        "Serpentine":0,
        "xOffset":0,
        "yOffset":0
      }
    ],
    "Segments":[
      {
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "ColourType":3,
        "Effects":{
            "Function":"PS Ballpit",
            "Speed":100,
            "Intensity":220,
            "Custom1":70,
            "Custom2":180,
            "Custom3":31,
            "Check3":1,
            "Grouping":1,
            "RateMs":20
          },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":100
  }
  )=====";
      
  #endif


#endif // END DEVICE


/**
 * @brief Colorado 2026 - Meadows Icicle HUB75 Development
 *
 * ESP32-S3 N16R8 with HUB75E 128x64 panel.
 *
 * Icicle layout:
 *   5 strings
 *   20 drops per string
 *   10 pixels per drop
 *   100 columns x 10 rows = 1000 pixels
 *
 * HUB75 is used as a development display for the final
 * WS2812 icicle installation, using 5 parallel outputs.
 *
 * Physical HUB75 matrix: 128x64
 * Logical icicle segment: 100x10
 */
#ifdef DEVICE_COLORADO26__MEADOWS__ICICLE_HUB75
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "co26_meadows_icicle_hub75"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  /***********************************
  * SECTION: Enable Grouped
  ************************************/
  // #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D__ICICLE_TYPE
  #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D__FULL_PANEL
  // #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_1D

  /***********************************
  * SECTION: Network Configs
  ************************************/

  /***********************************
  * SECTION: Lighting Configs
  ************************************/
  #ifdef ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D__ICICLE_TYPE

    #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
    #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
    #define BOARD_HAS_PSRAM

    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW

    #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20

    #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS

    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {
          "Name":"HUB75E Icicle Development",
          "BusType":"HUB75E",
          "ColourOrder":"BGR",
          "Start":0,
          "Length":8192
        }
      ],
      "MatrixConfig":[
        {
          "Width":128,
          "Height":64,
          "BottomStart":0,
          "RightStart":0,
          "Vertical":0,
          "Serpentine":0,
          "xOffset":0,
          "yOffset":0
        }
      ],
      
      "Segments":[
        {
          "Name":"Icicles 100x10",
          "PixelRange":[0,100,0,10],
          "ColourPalette":"Rainbow",
          "ColourType":3,
          "Effects":{
            "Function":"PS Ballpit",
            "Speed":127,
            "Intensity":127,
            "Grouping":1,
            "RateMs":20
          },
          "BrightnessRGB":100,
          "BrightnessCCT":0
        },
        {
          "Name":"Unused Right",
          "PixelRange":[100,128,0,10],
          "ColourPalette":"Black",
          "Effects":{
            "Function":"Static",
            "Speed":127,
            "Intensity":0,
            "Grouping":1,
            "RateMs":10000
          },
          "BrightnessRGB":0,
          "BrightnessCCT":0
        },
        {
          "Name":"Unused Bottom",
          "PixelRange":[0,128,10,64],
          "ColourPalette":"Rainbow",
          "Effects":{
            "Function":"Static",
            "Speed":127,
            "Intensity":0,
            "Grouping":1,
            "RateMs":10000
          },
          "BrightnessRGB":0,
          "BrightnessCCT":0
        }
      ],
      "BrightnessRGB":30,
      "BrightnessCCT":0
    }
    )=====";
  #endif // ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D
  
  #ifdef ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D__FULL_PANEL

    #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
    #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
    #define BOARD_HAS_PSRAM

    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW

    #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20

    #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS

    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
    #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {
          "Name":"HUB75E P2 CHIP",
          "BusType":"HUB75E",
          "ColourOrder":"BGR",
          "Start":0,
          "Length":8192
        }
      ],
      "MatrixConfig":[
        {
          "Width":128,
          "Height":64,
          "BottomStart":0,
          "RightStart":0,
          "Vertical":0,
          "Serpentine":0,
          "xOffset":0,
          "yOffset":0
        }
      ],
      "Segments":[
        {
          "PixelRange":[0,8192],
          "ColourPalette":"Rainbow",
          "ColourType":3,
          "Effects":{
            "Function":"PS Ballpit",
            "Speed":100,
            "Intensity":220,
            "Custom1":70,
            "Custom2":180,
            "Custom3":31,
            "Check3":1,
            "Grouping":1,
            "RateMs":20
          },
          "BrightnessRGB":100,
          "BrightnessCCT":0
        }
      ],
      "BrightnessRGB":30,
      "BrightnessCCT":0
    }
    )=====";
  #endif // ENABLE_LIGHTING_TEMPLATE__HUB75_AS_2D

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";
#endif // END DEVICE




#ifdef DEVICE_COLORADO26__MOTION_STANDBY_LED_STRING_01
  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "col26__motion_standby_01"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Colorado"

  /***********************************
   * SECTION: System Debug Options
  ************************************/
  // #define ENABLE_ADVANCED_DEBUGGING
  // #define ENABLE_FEATURE_EVERY_SECOND_SPLASH_UPTIME
  // #define ENABLE_DEBUG_FUNCTION_NAMES
  // #define ENABLE_DEBUG_LINE_HERE_TRACE
  // #define ENABLE_FREERAM_APPENDING_SERIAL
  // #define ENABLE_DEBUGFEATURE_TASKER__DEVELOPMENT_TASKS__ANIMATOR
  // #define ENABLE_DEBUGFEATURE_LIGHTING__STANDBY_STATE_SNAPSHOT_MIRROR_FILESYSTEM

  /***********************************
   * SECTION: Lighting Template
  ************************************/
      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":13,
        "ColourOrder":"GBR",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":100
      }
    ],
    "Segments":[
      {
        "Name":"Bus 1",
        "PixelRange":[0,100],
        "ColourPalette":"Warm White",
        "ColourType":3,
        "Effects":{
          "Function":"Static",
          "Speed":0,
          "Intensity":85,
          "Grouping":1,
          "RateMs":1000
        },
        "BrightnessRGB":100
      }
    ],
    "BrightnessRGB":1
  }
  )=====";

  /***********************************
   * SECTION: Standby Template
  ************************************/
  #define USE_STANDBY_TEMPLATE
  #define LIGHTING_STANDBY_TEMPLATE_ID 1
  DEFINE_PGM_CTR(STANDBY_TEMPLATE)
  R"=====(
  {
    "Version":3,
    "TemplateID":1,
    "Arm":true,
    "AwakeSecs":60,
    "StandbySecs":0,
    "WakeTransitionSecs":1,
    "StandbyTransitionSecs":2,
    "LeaveMode":"Target",
    "LeaveTargetID":10,
    "Targets":[
      {
        "Enabled":true,
        "Start":"00:00",
        "End":"00:00",
        "TargetID":5
      }
    ]
  }
  )=====";

  /***********************************
   * SECTION: Sensor Configs
  ************************************/
  #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

  #if defined(ENABLE_TEMPLATE_SECTION__SENSORS__MOTION)
    #define USE_MODULE_SENSORS_INTERFACE
    #define USE_MODULE_SENSORS_PIR
  #endif

  #define PIXEL_LIGHT_SENSOR__DIGITAL_PIN 16
  #define PIXEL_LIGHT_SENSOR__DIGITAL_ACTIVE_LOW

  /***********************************
   * SECTION: Module Template
  ************************************/
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"15\":\"" D_GPIO_PIR_1_CTR "\","
      "\"2\":\"" D_GPIO_LED1_CTR "\""
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  /***********************************
   * SECTION: Function Template
  ************************************/
  #define D_DEVICE_SENSOR_MOTION0_FRIENDLY_NAME_LONG "Hallway"

  #define USE_FUNCTION_TEMPLATE
  DEFINE_PGM_CTR(FUNCTION_TEMPLATE)
  "{"
    "\"" D_DEVICENAME "\":{"
      "\"" D_MODULE__SENSORS__SUN_TRACKING__CTR "\":["
        "\"Roaming\""
      "],"
      "\"" D_MODULE__SENSORS__PIR__CTR "\":["
        "\"" D_DEVICE_SENSOR_MOTION0_FRIENDLY_NAME_LONG "\""
      "]"
    "}"
  "}";

  /***********************************
   * SECTION: Rules Template
  ************************************/
  #define D_RULES_DELAY_LOAD_FROM_BOOT_TIME_SECOND 15
  // #define USE_RULES_TEMPLATE
  // DEFINE_PGM_CTR(RULES_TEMPLATE)
  // R"=====(
  // {
  //   "Rules":[
  //     {
  //       "Name":"PIR Wake Standby",
  //       "Trigger":{
  //         "Module":"motion",
  //         "Function":"MotionStarted",
  //         "DeviceName":0,
  //         "State":1
  //       },
  //       "Command":{
  //         "Module":"pixels",
  //         "Function":"SetPower",
  //         "DeviceName":0,
  //         "State":"Follow",
  //         "JsonCommands":"{\"Standby\":{\"Wake\":1}}"
  //       }
  //     }
  //   ]
  // }
  // )=====";

  #define ENABLE_DEVFEATURE_PIR__TRIGGERING_WITH_RULES

#endif // DEVICE_COLORADO26__MOTION_STANDBY_LED_STRING_01



#ifdef DEVICE_COLORADO26_XMAS26__MEADOWS__FRONT_TREE__ESP32S3_N16R8
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR          "coxmas24__redboard_01"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "testgroup"

  #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM




  #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE


  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__RAY_TRACING

  /***********************************
  * SECTION: Enable Grouped
  ************************************/  

  /***********************************
  * SECTION: Network Configs
  ************************************/  

  /***********************************
   * SECTION: Lighting Configs
  ************************************/   


    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW


#define RT_COVERAGE_DEBUG

#define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG
#define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_SM16208S

  // #define USE_LIGHTING_TEMPLATE
  // DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  // R"=====(
  // {
  //   "BusConfig":[
  //     {
  //       "Name":"HUB75E P2.5 CHIP",
  //       "BusType":"HUB75E",
  //       "ColourOrder":"GBR",
  //       "Start":0,
  //       "Length":8192
  //     }
  //   ],
  //   "MatrixConfig":[
  //     {
  //       "Width":128,
  //       "Height":64,
  //       "BottomStart":0,
  //       "RightStart":0,
  //       "Vertical":0,
  //       "Serpentine":0,
  //       "xOffset":0,
  //       "yOffset":0
  //     }
  //   ],
  //   "Segments":[
  //     {
  //       "PixelRange":[0,8192],
  //       "ColourPalette":"Rainbow",
  //       "ColourType":3,
  //       "Effects":{
  //         "Function":"Spaceships",
  //         "Speed":127,
  //         "Intensity":127,
  //         "Grouping":1,
  //         "RateMs":20
  //       },
  //       "BrightnessRGB":100
  //     }
  //   ],
  //   "BrightnessRGB":100
  // }
  // )=====";
  
  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO

  // #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5


      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
R"=====(
{
  "BusConfig":[
    {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":250},
    {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":250,"Length":250},
    {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":500,"Length":250},
    {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":750,"Length":250},
    {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":200},
    {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1200,"Length":200},
    {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1400,"Length":200},
    {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1600,"Length":200},
    {"n":"R1","Pin":8,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1800,"Length":200},
    {"n":"R2","Pin":3,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":200},
    {"n":"R3","Pin":9,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2200,"Length":200},
    {"n":"R4","Pin":10,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2400,"Length":200},
    {"n":"R5","Pin":11,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2600,"Length":200},
    {"n":"R6","Pin":12,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2800,"Length":200},
    {"n":"R7","Pin":13,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":500},
    {"n":"R8","Pin":14,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3500,"Length":500}
  ],
  "Segments":[{
    "PixelRange":[0,4000],
    "ColourPalette":"Snowy 02",
    "Palette2":"Cold White",
    "Effects":{
      "Function":"Static",
      "Intensity":1,
      "Speed":255,
      "Grouping":1,
      "Decimate":4,
      "Custom1":255,
      "Custom2":220,
      "RateMs":1000
    },
    "BrightnessRGB":100
  }],
  "Preset":{"Load":20207},
  "BrightnessRGB":100
}
)=====";

  // lets make the last 2 pins, be much larger out. 500 each? with power injection
  // Cut into 4 sections, then connect two, and power inject in between with T junctions.
      
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // END DEVICE




#endif // _CONFIG_USER_FIRMWARE_CUSTOM_SECRET_CHRISTMAS23_H
