#ifndef _CONFIG_USER_FIRMWARE_CUSTOM_SECRET_CHRISTMAS26_H
#define _CONFIG_USER_FIRMWARE_CUSTOM_SECRET_CHRISTMAS26_H

#include "2_CoreSystem/mGlobalMacros.h"
#include "2_CoreSystem/11_Languages/mLanguageDefault.h"


/*****
 * Things to do:
 * 1. [Meadows] Front tree needs new controller
 * 2. [Whitehall] Snow tree needs new controller
 * 3. [Meadows] Need to test pebble lights, specifically issues with power, flicker, and gamma
 * 4. [Meadows] Possible icicle lights, would need another set of lights
 * 5. [Whitehall] Put snow tree up in garage attic, so I can control it. This needs a camera (2nd roaming one)
 * 6. [Meadows] Install front controller lights onto wall for testing while in colorado?
 *               - Hang wood from ceiling using rope
 *               - Then light I did before, wire them all up
 *               - Use my energy_socket for control and power
 *               - If hung high enough, I could have 2m drops, and make a test curtain of sorts
 * - Without garage tree/fence lights, I should use the 5cm lights or similar to add the others needed. 
 * - Plan on 3000 lights again, perhaps test up to 4000 for FPS but expect not going to work. This is where more 20cm spaced lights would be ideal.
 * 
 * x [Meadows] Icicle lights in 2d view, use another computer to liveview (virtualview) the 2d effects
 *  
 *  * 
 * https://github.com/sparkplug23/WLED-3D-Locator
 * bring pixel 4xl for this task
 * bring glasses sock + smarttag!
 * 
 */



/**************************************************************************************************************************************************
***************************************************************************************************************************************************
****** Enable Defines: Meadows *******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/

// DEVICE_OFFICE__CONE_HORIZONTAL_ESP32S3_N16R8
// DEVICE_XMAS26__MEADOWS__FRONTDOOR_WREATH
// DEVICE_COLORADO26_XMAS26__MEADOWS__FRONT_TREE__ESP32S3_N16R8
// #define DEVICE_XMAS26__MEADOWS__SIDE_TREE__ESP32S3_N16R8
// DEVICE_XMAS26__MEADOWS__ICICLE_HOUSE_FRONT__ESP32_DOIT
// DEVICE_XMAS26__DININGROOM__TREE
// #define DEVICE_XMAS26__MEADOWS__REDBOARD_SPLITTING_NEW_REELS
// green window tree - maybe place behind curtain to see outside? or, in the window upstairs! no, would need matching.


/**************************************************************************************************************************************************
***************************************************************************************************************************************************
****** Enable Defines: Whitehall *******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/

// #define DEVICE_XMAS26__WHITEHALL__SNOW_TREE_ESP32S3_N16R8
// DEVICE_XMAS26__WHITEHALL__SHELF_VILLAGE
// DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED
// DEVICE_XMAS26__MEADOWS__BUS_CONTROLS__ESP32S3_N16R8


/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: Front Tree ESP32 S3 *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/



#ifdef DEVICE_XMAS26__WHITEHALL__FRONT_TREE__ESP32S3_N16R8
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

  // #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM


  // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE

  
  #define ENABLE_DEVFEATURE_LIGHTS__MULTIPLE_SEGMENT_PLAYLISTS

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

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5

  #define ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026

  #ifdef ENABLE_TEMPLATE_LIGHTING__ALL_BUS_OUTPUT

    #define USE_LIGHTING_TEMPLATE__OVERRIDE
    #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":300}, 
        {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":300,"Length":300},
        {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":600,"Length":300},
        {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":900,"Length":300},
        {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1200,"Length":300},
        {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":300},
        {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1800,"Length":300},
        {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2100,"Length":300},
        {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2400,"Length":300},
        {"n":"R2","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2700,"Length":300},
        {"n":"R3","Pin":42,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":300},
        {"n":"R4","Pin":41,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3300,"Length":300},
        {"n":"R5","Pin":40,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3600,"Length":300},
        {"n":"R6","Pin":39,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3900,"Length":300},
        {"n":"R7","Pin":38,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4200,"Length":300},
        {"n":"R8","Pin":47,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4500,"Length":300}
      ],
      "Segments":[{
        "PixelRange":[0,4800],
        "ColourPalette":"Rainbow",
        "Palette2":"Cold White",
        "Effects":{
          "Function":"Candles",
          "Intensity":1,
          "Speed":255,
          "Grouping":30,
          "Decimate":1,
          "Custom1":255,
          "Custom2":220,
          "RateMs":23
        },
        "BrightnessRGB":100
      }],
      "Preset":{"Load":20400},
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

  #endif // ENABLE_TEMPLATE_LIGHTING__ALL_BUS_OUTPUT


  #ifdef ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026

    #define USE_LIGHTING_TEMPLATE__OVERRIDE
    #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":300},
        {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":300,"Length":300},
        {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":600,"Length":300},
        {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":900,"Length":300},
        {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1200,"Length":300},
        {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":300},
        {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1800,"Length":300},
        {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2100,"Length":200},
        {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2300,"Length":100}
      ],
      "Segments":[{
        "PixelRange":[0,2400],
        "ColourPalette":"Snowy 02",
        "Palette2":"Cold White",
        "Effects":{
          "Function":"Static Palette",
          "Intensity":1,
          "Speed":255,
          "Grouping":1,
          "Decimate":1,
          "Custom1":255,
          "Custom2":220,
          "RateMs":1000
        },
        "BrightnessRGB":100
      }],
      "Preset":{"Load":20400},
      "BrightnessRGB":100
    }
    )=====";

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

  #endif // ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026

#endif // END DEVICE




#ifdef DEVICE_OFFICE__CONE_HORIZONTAL_ESP32S3_N16R8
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

  // #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM

  #define ENABLE_DEVFEATURE_LIGHTS__MULTIPLE_SEGMENT_PLAYLISTS


  // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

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

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8

  // #define ENABLE_DEBUGFEATURE_LIGHTS__JSON_COMMANDS

  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5


#define USE_LIGHTING_TEMPLATE__OVERRIDE
#define USE_LIGHTING_TEMPLATE
DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
R"=====(
{
  "BusConfig":[
    {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1000},
    {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":1000},
    {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":1000},
    {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":1000}
  ],
  "Segments":[{
    "PixelRange":[0,4000],
    "ColourPalette":"Rainbow",
    "Palette2":"Cold White",
    "Effects":{
      "Function":"Candles",
      "Intensity":1,
      "Speed":255,
      "Grouping":1,
      "Decimate":1,
      "Custom1":255,
      "Custom2":220
    },
    "BrightnessRGB":100
  }],
  "Preset":{"Load":20000},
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



/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__MEADOWS__FRONTDOOR_WREATH *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/





#ifdef DEVICE_XMAS26__MEADOWS__FRONTDOOR_WREATH

  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__frontdoor_wreath"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  /***********************************
   * SECTION: Sensor Configs
   ************************************/

  #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

  /***********************************
   * SECTION: Lighting Configs
   ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BETA
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100},
      {"n":"L2","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":100,"Length":100},
      {"n":"L3","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":200,"Length":100}
    ],
    "Segments":[{
      "PixelRange":[0,266],
      "ColourPalette":"Snowy 02",
      "Effects":{
        "Function":"Candles",
        "Speed":26,
        "Intensity":255,
        "Decimate":0,
        "Grouping":1,
        "RateMs":25
      },
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20300},
    "BrightnessRGB":100,
    "BrightnessCCT":0
  }
  )=====";

  /***********************************
   * SECTION: Module Template
   ************************************/

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"15\":\"" D_GPIO_PIR_1_CTR "\""
      #ifdef USE_MODULE_SENSORS_BUTTONS
      ",\"35\":\"" D_GPIO_KEY1_INV_CTR "\","
      "\"34\":\"" D_GPIO_KEY2_INV_CTR "\","
      "\"0\":\"" D_GPIO_KEY3_INV_CTR "\""
      #endif
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // DEVICE_XMAS26__MEADOWS__FRONTDOOR_WREATH


/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: Front Tree ESP32 S3 *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/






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

  // #define USE_MODULE_LIGHTS_HUB75
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM




  // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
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

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5

  
  #define ENABLE_DEVFEATURE_LIGHTS__MULTIPLE_SEGMENT_PLAYLISTS


  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":250},
      {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":250,"Length":250},
      {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":500,"Length":500},
      {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":500},
      {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":500},
      {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":500},
      {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2500,"Length":250},
      {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2750,"Length":200},
      {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2950,"Length":200},
      {"n":"R2","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3150,"Length":200},
      {"n":"R3","Pin":42,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3350,"Length":200},
      {"n":"R4","Pin":41,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3550,"Length":200},
      {"n":"R5","Pin":40,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3750,"Length":200},
      {"n":"R6","Pin":39,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3950,"Length":200},
      {"n":"R7","Pin":38,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4150,"Length":200},
      {"n":"R8","Pin":47,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4350,"Length":200}
    ],
    "Segments":[{
      "PixelRange":[0,4550],
      "ColourPalette":"Snowy 02",
      "Palette2":"Cold White",
      "Effects":{
        "Function":"Static Palette",
        "Intensity":1,
        "Speed":255,
        "Grouping":30,
        "Decimate":1,
        "Custom1":255,
        "Custom2":220,
        "RateMs":1000
      },
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20300},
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


/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: Side Tree ESP32 S3 *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/


#ifdef DEVICE_XMAS26__MEADOWS__SIDE_TREE__ESP32S3_N16R8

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

  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM

  // #define USE_MODULE_LIGHTS_HUB75
  // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE

  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
  // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__RAY_TRACING

  #define ENABLE_DEVFEATURE_LIGHTS__MULTIPLE_SEGMENT_PLAYLISTS

  // #define ENABLE_DEBUGFEATURE_LIGHTING__TRACE_PIXEL_SET_GET_SHOW_FIRST_NUMBER_LOGGED_WITH_VALUE 1

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5

  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":300},
      {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":300,"Length":300},
      {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":600,"Length":300},
      {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":900,"Length":300},
      {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1200,"Length":300},
      {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":300},
      {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1800,"Length":100},
      {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1900,"Length":200},
      {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2100,"Length":300},
      {"n":"R2","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2400,"Length":300}
    ],
    "Segments":[{
      "PixelRange":[0,2700],
      "ColourPalette":"Rainbow",
      "Palette2":"Cold White",
      "Effects":{
        "Function":"Candles",
        "Intensity":1,
        "Speed":255,
        "Grouping":30,
        "Decimate":1,
        "Custom1":255,
        "Custom2":220,
        "RateMs":1000
      },
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20300},
    "BrightnessRGB":100
  }
  )=====";

  /***********************************
   * SECTION: Module Template
  ************************************/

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



/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__MEADOWS__ICICLE_HOUSE_FRONT__ESP32_DOIT *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/


/**
 * @brief Xmas 2026 - Meadows House Front Icicle Lights
 *
 * ESP32 DOIT with 4 parallel WS2812 outputs.
 *
 * Icicle layout:
 *   5 strings of 200 pixels
 *   20 drops per string
 *   10 pixels per drop
 *   100 columns x 10 rows = 1000 pixels
 *
 * Physical outputs:
 *   GPIO 2  = 400 pixels (40 drops, 2 strings)
 *   GPIO 4  = 200 pixels (20 drops, 1 string)
 *   GPIO 18 = 200 pixels (20 drops, 1 string)
 *   GPIO 19 = 200 pixels (20 drops, 1 string)
 *
 * Logical matrix: 100x10
 */
#ifdef DEVICE_XMAS26__MEADOWS__ICICLE_HOUSE_FRONT__ESP32_DOIT
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__icicle_house_front_esp32doit"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "Meadows House Front Icicles ESP32Doit#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  /***********************************
  * SECTION: Enable Grouped
  ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL

  /***********************************
  * SECTION: Network Configs
  ************************************/

  /***********************************
  * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW

  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20

  #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS


  #define USE_LIGHTING_TEMPLATE__OVERRIDE
#define USE_LIGHTING_TEMPLATE
DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
R"=====(
{
  "BusConfig":[
    {
      "Name":"L1",
      "Pin":2,
      "BusType":"WS2812_RGB",
      "ColourOrder":"RGB",
      "Start":0,
      "Length":950
    }
  ],
  "MatrixConfig":[
    {
      "Width":95,
      "Height":10,
      "BottomStart":0,
      "RightStart":0,
      "Vertical":1,
      "Serpentine":0,
      "xOffset":0,
      "yOffset":0
    }
  ],
  "Segments":[
    {
      "Name":"House Front Icicles 95x10",
      "PixelRange":[0,95,0,10],
      "ColourPalette":"Colourful",
      "ColourType":3,
      "SegColour1":{
        "RGBWC":[0,0,0,0,0]
      },
      "Effects":{
        "Function":"Tetrix",
        "Map1D2D":1,
        "Speed":0,
        "Intensity":0,
        "Grouping":1,
        "RateMs":20,
        "Check1":0,
        "Check2":1,
        "Check3":1
      }
    }
  ],
  "Preset":{"Load":20300},
  "BrightnessRGB":20
}
)=====";



  // #define USE_LIGHTING_TEMPLATE__OVERRIDE
  // #define USE_LIGHTING_TEMPLATE
  // DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  // R"=====(
  // {
  //   "BusConfig":[
  //     {
  //       "Name":"L1",
  //       "Pin":2,
  //       "BusType":"WS2812_RGB",
  //       "ColourOrder":"RGB",
  //       "Start":0,
  //       "Length":1000
  //     }
  //   ],
  //   "MatrixConfig":[
  //     {
  //       "Width":100,
  //       "Height":10,
  //       "BottomStart":0,
  //       "RightStart":0,
  //       "Vertical":1,
  //       "Serpentine":0,
  //       "xOffset":0,
  //       "yOffset":0
  //     }
  //   ],
  //   "Segments":[
  //     {
  //       "Name":"House Front Icicles 100x10",
  //       "PixelRange":[0,100,0,10],
  //       "ColourPalette":"Rainbow",
  //       "ColourType":3,
  //       "Effects":{
  //         "Function":"Static Palette",
  //         "Speed":127,
  //         "Intensity":127,
  //         "Grouping":1,
  //         "RateMs":20
  //       }
  //     }
  //   ],
  //   "BrightnessRGB":30
  // }
  // )=====";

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

#endif // DEVICE_XMAS26__MEADOWS__ICICLE_HOUSE_FRONT__ESP32_DOIT



/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: Dining Room Tree 3ft *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/


#ifdef DEVICE_XMAS26__DININGROOM__TREE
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

  
  // =========================================================
  // Lighting: 100 WS2812 LEDs, GPIO13
  // =========================================================


  #ifdef FIRMWARE_DEVBUILD___LIGHTING_DEPLOYED

  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
      R"=====(
      {
        "BusConfig":[
          {
            "Pin":2,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":0,
            "`":100
          },
          {
            "Pin":4,
            "ColourOrder":"GBR",
            "BusType":"WS2812_RGB",
            "Start":100,
            "Length":100
          }
        ],
        "Segments":[
          {
            "PixelRange":[0,200],
            "ColourPalette":"Colours Warm",
            "Effects": {
              "Function":"Static Palette",
              "Speed":127,
              "Intensity":127,
              "Grouping":1,
              "RateMs": 1000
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

#endif




/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__MEADOWS__REDBOARD_SPLITTING_NEW_REELS *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/


/**
 * @brief Xmas 2026 - Meadows House Front Icicle Lights
 *
 * ESP32 DOIT with 4 parallel WS2812 outputs.
 *
 * Icicle layout:
 *   5 strings of 200 pixels
 *   20 drops per string
 *   10 pixels per drop
 *   100 columns x 10 rows = 1000 pixels
 *
 * Physical outputs:
 *   GPIO 2  = 400 pixels (40 drops, 2 strings)
 *   GPIO 4  = 200 pixels (20 drops, 1 string)
 *   GPIO 18 = 200 pixels (20 drops, 1 string)
 *   GPIO 19 = 200 pixels (20 drops, 1 string)
 *
 * Logical matrix: 100x10
 */
#ifdef DEVICE_XMAS26__MEADOWS__REDBOARD_SPLITTING_NEW_REELS
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__icicle_house_front_esp32doit"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "Meadows House Front Icicles ESP32Doit#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  /***********************************
  * SECTION: Enable Grouped
  ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
#define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING

  /***********************************
  * SECTION: Network Configs
  ************************************/

  /***********************************
  * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20

  #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS

  // #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  // #define MAX_LED_MEMORY 64000*5

  // #define USE_LIGHTING_TEMPLATE__OVERRIDE
  // #define USE_LIGHTING_TEMPLATE
  // DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  // R"=====(
  // {
  //   "BusConfig":[
  //     {
  //       "Name":"L1",
  //       "Pin":2,
  //       "BusType":"WS2812_RGB",
  //       "ColourOrder":"GRB",
  //       "Start":0,
  //       "Length":1000
  //     },
  //     {
  //       "Name":"L2",
  //       "Pin":4,
  //       "BusType":"WS2812_RGB",
  //       "ColourOrder":"GRB",
  //       "Start":1000,
  //       "Length":1000
  //     },
  //     {
  //       "Name":"L3",
  //       "Pin":18,
  //       "BusType":"WS2812_RGB",
  //       "ColourOrder":"GRB",
  //       "Start":2000,
  //       "Length":1000
  //     },
  //     {
  //       "Name":"L4",
  //       "Pin":19,
  //       "BusType":"WS2812_RGB",
  //       "ColourOrder":"GRB",
  //       "Start":3000,
  //       "Length":1000
  //     }
  //   ],
  //   "Segments":[
  //     {
  //       "Name":"Outputs",
  //       "PixelRange":[0,4000],
  //       "ColourPalette":"Rainbow",
  //       "ColourType":3,
  //       "Effects":{
  //         "Function":"Static Palette",
  //         "Speed":127,
  //         "Intensity":127,
  //         "Grouping":250,
  //         "RateMs":20
  //       },
  //       "BrightnessRGB":100
  //     }
  //   ],
  //   "BrightnessRGB":30
  // }
  // )=====";


  
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"L1",
        "Pin":2,
        "BusType":"WS2812_RGB",
        "ColourOrder":"GRB",
        "Start":0,
        "Length":500
      }
    ],
    "Segments":[
      {
        "Name":"Outputs",
        "PixelRange":[0,500],
        "ColourPalette":"RGPBY",
        "ColourType":3,
        "Effects":{
          "Function":"Static Palette",
          "Speed":127,
          "Intensity":127,
          "Grouping":100,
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
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // DEVICE_XMAS26__MEADOWS__REDBOARD_SPLITTING_NEW_REELS



/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__WHITEHALL__SNOW_TREE_ESP32S3_N16R8 *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/

#ifdef DEVICE_XMAS26__WHITEHALL__SNOW_TREE_ESP32S3_N16R8
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "wh_xmas26__snow_tree_esp32s3"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "WH 8ft Snow Tree 2026#DiningRoom"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Whitehall"

  /***********************************
   * SECTION: Enable Grouped
  ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE

  /***********************************
   * SECTION: Network Configs
  ************************************/

  // #ifndef MQTT_HOST
  // #define MQTT_HOST "192.168.1.70"
  // #endif

  // #ifndef MQTT_PORT
  // #define MQTT_PORT 1883
  // #endif

  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  // #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000

  #ifndef MAX_LED_MEMORY
  #define MAX_LED_MEMORY 320000
  #endif

  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":200},
      {"n":"L2","Pin":5,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":200,"Length":100},
      {"n":"L3","Pin":6,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":300,"Length":100},
      {"n":"L4","Pin":7,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":400,"Length":100},
      {"n":"L5","Pin":15,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":500,"Length":100},
      {"n":"L6","Pin":16,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":600,"Length":100},
      {"n":"L7","Pin":17,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":700,"Length":100},
      {"n":"L8","Pin":18,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":800,"Length":100},
      {"n":"R1","Pin":1,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":900,"Length":100},
      {"n":"R2","Pin":2,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1000,"Length":100},
      {"n":"R3","Pin":42,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1100,"Length":100},
      {"n":"R4","Pin":41,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1200,"Length":100},
      {"n":"R5","Pin":40,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1300,"Length":200},
      {"n":"R6","Pin":39,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1500,"Length":100},
      {"n":"R7","Pin":38,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1600,"Length":100},
      {"n":"R8","Pin":47,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1700,"Length":200}
    ],
    "Segments":[{
      "PixelRange":[0,1900],
      "ColourPalette":"Snowy 02",
      "Palette2":"Cold White",
      "Effects":{
        "Function":"Static Palette",
        "Speed":127,
        "Intensity":127,
        "Grouping":1,
        "RateMs":25
      },
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20000},
    "BrightnessRGB":100
  }
  )=====";

  /***********************************
   * SECTION: Template Configs
  ************************************/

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

#endif // DEVICE_XMAS26__WHITEHALL__SNOW_TREE_ESP32S3_N16R8


#ifdef DEVICE_XMAS26__WHITEHALL__SHELF_VILLAGE

  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "wh_xmas26__shelf_village"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "WH26 Shelf Village#DiningRoom"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Whitehall"

  /***********************************
   * SECTION: Lighting Configs
   ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8

  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":9,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100}
    ],
    "Segments":[{
      "Name":"Shelf Village",
      "PixelRange":[0,100],
      "ColourPalette":"Snowy 02",
      "Palette2":"Cold White",
      "Effects":{
        "Function":"Candles",
        "Speed":26,
        "Intensity":127,
        "Grouping":1,
        "Decimate":0,
        "RateMs":25
      },
      "BrightnessRGB":100
    }],
    "BrightnessRGB":100,
    "BrightnessCCT":0
  }
  )=====";


  
  /***********************************
   * SECTION: Presets Template
  ************************************/

  #define USE_PRESETS_TEMPLATE
  #define USE_PRESETS_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(PRESETS_TEMPLATE)
  R"=====(
  {
    "0":{},
    "1":{
      "n":"Village - Snow and Candles",
      "Segments":[
        {
          "Name":"Background",
          "PixelRange":[0,91],
          "Pal":"Snowy 02",
          "SegColour0":{"RGB":[0,0,0]},
          "Effects":{"FX":"Gradient","SX":30,"IX":127,"GP":1,"DC":0,"RA":23,"OP":100}
        },
        {
          "Name":"Windows",
          "PixelRange":[91,100],
          "Pal":"Golden",
          "Effects":{"FX":"Candles","SX":96,"IX":180,"GP":1,"DC":0,"RA":23,"OP":255}
        }
      ],
      "BrightnessRGB":100
    }
  }
  )=====";

  /***********************************
   * SECTION: LED Map Template
  ************************************/

  #define USE_LEDMAP_TEMPLATE
  #define USE_LEDMAP_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(LEDMAP_TEMPLATE)
  R"=====(
  {
    "map":[
      0,1,2,3,4,5,6,7,8,9,
      11,12,13,14,15,16,17,18,19,
      21,22,23,24,25,26,27,28,29,
      31,32,33,34,35,36,37,38,39,
      41,42,43,44,45,46,47,48,49,
      51,52,53,54,56,57,58,59,
      61,62,63,64,65,66,67,68,69,
      71,72,73,74,75,76,77,78,79,
      81,82,83,84,85,86,87,88,89,
      90,91,92,93,94,95,96,97,98,99,
      10,20,30,40,50,55,60,70,80
    ]
  }
  )=====";

  /***********************************
   * SECTION: Module Template
   ************************************/

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{},"
    "\"" D_BASE         "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT     "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // DEVICE_XMAS26__WHITEHALL__SHELF_VILLAGE

/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/


#ifdef DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED

  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__redboard_tester"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "Redboard Shared Lights Tester"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Roaming"

  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #ifndef ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
  #endif

  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20
  #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS

  /***********************************
   * SECTION: Lighting Template
  ************************************/

  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":2,"ColourOrder":"BGR","BusType":"WS2812_RGB","Start":0,"Length":200},
      {"n":"L2","Pin":4,"ColourOrder":"BGR","BusType":"WS2812_RGB","Start":200,"Length":200},
      {"n":"L3","Pin":18,"ColourOrder":"BGR","BusType":"WS2812_RGB","Start":400,"Length":200},
      {"n":"L4","Pin":19,"ColourOrder":"BGR","BusType":"WS2812_RGB","Start":600,"Length":200}
    ],
    "Segments":[{
      "Name":"Outputs",
      "PixelRange":[0,800],
      "ColourPalette":"RGPBY",
      "ColourType":3,
      "Effects":{
        "Function":"Static Palette",
        "Speed":255,
        "Intensity":127,
        "Grouping":10,
        "RateMs":1000
      },
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20000},
    "BrightnessRGB":100
  }
  )=====";

  /***********************************
   * SECTION: Presets Template
  ************************************/

  #define USE_PRESETS_TEMPLATE
  #define USE_PRESETS_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(PRESETS_TEMPLATE)
  R"=====(
  {
    "0":{},
    "1":{
      "n":"RGPBY Groups of 10",
      "Pal":"RGPBY",
      "Effects":{"FX":"Static Palette","IX":127,"SX":255,"GP":10,"DC":0,"RA":1000},
      "BrightnessRGB":100
    },
    "2":{
      "n":"Rainbow Per Bus",
      "Pal":"Rainbow",
      "Effects":{"FX":"Gradient","IX":127,"SX":255,"GP":1,"DC":0,"Custom1":54,"Check1":1,"RA":1000},
      "BrightnessRGB":100
    },
    "3":{
      "n":"Identify Busses Hue",
      "Pal":"Rainbow",
      "Effects":{"FX":"DB Visualize Busses (Hue)","IX":255,"SX":255,"GP":1,"DC":0,"Check1":1,"Check2":0,"RA":1000},
      "BrightnessRGB":100
    },
    "4":{
      "n":"Identify Busses Dotted",
      "Pal":"Rainbow",
      "Effects":{"FX":"DB VisBus Dotted","IX":255,"SX":255,"GP":1,"DC":0,"Check1":1,"Check2":0,"RA":1000},
      "BrightnessRGB":100
    },
    "5":{
      "n":"Pixel Counting",
      "Pal":"RGPBY",
      "Effects":{"FX":"DB Pixel Counting","IX":127,"SX":255,"GP":1,"DC":0,"Check3":0,"RA":100},
      "BrightnessRGB":100
    },
    "6":{
      "n":"Pixel Counting Blinking Hundreds",
      "Pal":"RGPBY",
      "Effects":{"FX":"DB Pixel Counting","IX":127,"SX":255,"GP":1,"DC":0,"Check3":1,"RA":50},
      "BrightnessRGB":100
    },
    "7":{
      "n":"RGPBY Groups of 100",
      "Pal":"RGPBY",
      "Effects":{"FX":"Static Palette","IX":127,"SX":255,"GP":100,"DC":0,"RA":1000},
      "BrightnessRGB":100
    },
    "20000":{
      "n":"Redboard Diagnostic Sequence",
      "playlist":{
        "ps":[1,2,3,4,5,6,7],
        "dur":[300,300,300,300,300,300,300],
        "transition":[0,0,0,0,0,0,0],
        "repeat":0,
        "end":0,
        "r":0
      }
    }
  }
  )=====";

  /***********************************
   * SECTION: Module Template
  ************************************/

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{},"
    "\"" D_BASE         "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT     "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif // DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED


/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: DEVICE_XMAS26__MEADOWS__BUS_CONTROLS__ESP32S3_N16R8 *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/




#ifdef DEVICE_XMAS26__MEADOWS__BUS_CONTROLS__ESP32S3_N16R8

  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__bus_controls"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "Meadows Tree Bus Controls ESP32S3#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_NUM_SEGMENTS 16

  #ifndef MAX_LED_MEMORY
  #define MAX_LED_MEMORY 320000
  #endif

  #ifndef ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #endif

  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW_INTERVAL_MS 20
  #define ENABLE_FEATURE_LIGHTING__WEBSOCKETS

  /***********************************
   * SECTION: Meadows Front Tree
   * Pebble LEDs - 500 pixels per bus
  ************************************/

  #ifdef ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026__MEADOWS_FRONT_TREE

    #define USE_LIGHTING_TEMPLATE__OVERRIDE
    #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":500},
        {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":500,"Length":500},
        {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":500},
        {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":500},
        {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":500},
        {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2500,"Length":500},
        {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":500},
        {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3500,"Length":500},
        {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4000,"Length":500},
        {"n":"R2","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4500,"Length":500},
        {"n":"R3","Pin":42,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":5000,"Length":500},
        {"n":"R4","Pin":41,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":5500,"Length":500},
        {"n":"R5","Pin":40,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":6000,"Length":500},
        {"n":"R6","Pin":39,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":6500,"Length":500},
        {"n":"R7","Pin":38,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":7000,"Length":500},
        {"n":"R8","Pin":47,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":7500,"Length":500}
      ],
      "Segments":[{
        "PixelRange":"MatchBus",
        "ColourPalette":"Snowy 02",
        "Effects":{
          "Function":"Static Palette",
          "Intensity":127,
          "Speed":255,
          "Grouping":1,
          "Opacity":255,
          "Decimate":0,
          "RateMs":1000
        },
        "BrightnessRGB":100
      }],
      "BrightnessRGB":100
    }
    )=====";

  #endif // ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026__MEADOWS_FRONT_TREE

  /***********************************
   * SECTION: Meadows Side Tree
   * Bullet LEDs - 300 pixels per bus
  ************************************/

  #ifdef ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026__MEADOWS_SIDE_TREE

    #define USE_LIGHTING_TEMPLATE__OVERRIDE
    #define USE_LIGHTING_TEMPLATE
    DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
    R"=====(
    {
      "BusConfig":[
        {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":300},
        {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":300,"Length":300},
        {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":600,"Length":300},
        {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":900,"Length":300},
        {"n":"L5","Pin":15,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1200,"Length":300},
        {"n":"L6","Pin":16,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1500,"Length":300},
        {"n":"L7","Pin":17,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1800,"Length":300},
        {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2100,"Length":300},
        {"n":"R1","Pin":1,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2400,"Length":300},
        {"n":"R2","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2700,"Length":300},
        {"n":"R3","Pin":42,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":300},
        {"n":"R4","Pin":41,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3300,"Length":300},
        {"n":"R5","Pin":40,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3600,"Length":300},
        {"n":"R6","Pin":39,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3900,"Length":300},
        {"n":"R7","Pin":38,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4200,"Length":300},
        {"n":"R8","Pin":47,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":4500,"Length":300}
      ],
      "Segments":[{
        "PixelRange":"MatchBus",
        "ColourPalette":"Snowy 02",
        "Effects":{
          "Function":"Static Palette",
          "Intensity":127,
          "Speed":255,
          "Grouping":1,
          "Decimate":0,
          "RateMs":1000
        },
        "BrightnessRGB":100
      }],
      "BrightnessRGB":100
    }
    )=====";

  #endif // ENABLE_TEMPLATE_LIGHTING__INSTALLED_2026__MEADOWS_SIDE_TREE

  /***********************************
   * SECTION: Module Template
  ************************************/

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

#endif // DEVICE_XMAS26__MEADOWS__BUS_CONTROLS__ESP32S3_N16R8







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
#ifdef DEVICE_XMAS26__OFFICE__HUB75E_1D_TESTER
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
  #define ENABLE_LIGHTING_TEMPLATE__HUB75_AS_1D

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
#ifdef DEVICE_XMAS26__OFFICE__HUB75E_2D_TESTER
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
          "Function":"Static Palette",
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
          "Function":"Static Palette",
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
          "Function":"Static Palette",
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








#endif