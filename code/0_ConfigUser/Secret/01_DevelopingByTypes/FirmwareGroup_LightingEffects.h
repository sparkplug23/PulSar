#ifndef _CONFIG__FIRMWARE_GROUP__LIGHTING_EFFECTS_H
#define _CONFIG__FIRMWARE_GROUP__LIGHTING_EFFECTS_H

/*********************************************************************************************\
 * Developing/Testbeds: 
 *  ** Only devices that are unique with lighting
 *  ** Any second versions of these devices should be placed into other files
 *  ** This list should track the ini file
\*********************************************************************************************/

/**********************************************************************************************************************
 * PulSar 2027 - Lighting Testbed Categories
 *
 * The primary development objective determines the category, not the output hardware.
 *
 * #  | Category             | Development focus                                                                       | Subcategories / examples
 * ---+----------------------+-----------------------------------------------------------------------------------------+----------------------------------------------------
 * 01 | Animation Engine     | Effects, transitions, blending, playlists, rendering performance and memory management  | High pixel count 1D testers, multi-segment effects
 * 02 | Data Buses           | Physical output drivers, communication, timing and electrical performance               | Serial Pixel, HUB75, Analog
 * 03 | Matrix Displays      | Regular matrix geometry, segment layouts, 2D effects and particle systems               | 8x32, 32x8, 16x16, HUB75
 * 04 | Pixel Mapping        | Irregular physical geometry, logical-to-physical mapping and camera-assisted 3D mapping | ConeH, ConeV, village windows, irregular matrices
 * 05 | Specialised Displays | Application-specific lighting arrangements                                              | Seven-segment clocks, indicators, progress displays
 * 06 | Colour Testing       | Gamma, palettes, colour accuracy, brightness and colour temperature                     | RGB, RGBW, RGBCCT comparisons
 * 07 | Mega Trees           | Dedicated large-scale tree development, spatial effects and external sequencing         | Garden mega tree, xLights integration
 * 08 | Chipsets             | Individual chipset lighting smoke tests and compile validation                          | ESP32 DOIT, C3, S3, S3 N16R8
 **********************************************************************************************************************/

#include "2_CoreSystem/mGlobalMacros.h"
#include "2_CoreSystem/11_Languages/mLanguageDefault.h"

/**********************************************************************************************************************
 * HUB75 P2.0 - OFFICE PLAYLIST TESTBED (COM67, new board design)
 * Physical 128x64 matrix. Dedicated, replaceable pin map (native HUB75 signal order).
 **********************************************************************************************************************/
#ifdef DEVICE_TESTBED__LGT__HUB75__PLAYLISTS

  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_SM16208S
  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__DRIVER_SHIFTREG // SM16208SF P2.0 flicker diagnostic, test 4
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  // Pin order: R1,G1,B1,R2,G2,B2,A,B,C,D,E,LAT,OE,CLK.
  // New PCB wiring derived from old-to-new pin correspondence (verify on first flash).
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75 P2.0 Playlists",
        "BusType":"HUB75E",
        "Pin":[18,8,17,16,9,15,7,11,6,12,10,13,4,5],
        "PanelWidth":128,
        "PanelHeight":64,
        "ChainLength":1,
        "Rows":1,
        "Cols":1,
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
        "Name":"Matrix",
        "PixelRange":[0,128,0,64],
        "ColourPalette":"Rainbow",
        "Effects":{"Function":"Static Palette","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
        "BrightnessRGB":100,
        "BrightnessCCT":0
      }
    ],
    "BrightnessRGB":20,
    "BrightnessCCT":0,
    "Preset":{"Load":20000}
  }
  )=====";

  // Seed a small 1D/2D cycling playlist; retain subsequently uploaded presets.json.
  #define USE_PRESETS_TEMPLATE
  DEFINE_PGM_CTR(PRESETS_TEMPLATE)
  R"=====(
  {
    "0":{},
    "1":{"n":"1D Rainbow Gradient","Segments":[{"PixelRange":[0,128,0,64],"Pal":"Rainbow","Effects":{"FX":"Gradient","Map1D2D":0,"SX":127,"IX":127,"GP":1,"RA":20}}],"BrightnessRGB":20},
    "10000":{"n":"2D Ballpit","Segments":[{"PixelRange":[0,128,0,64],"Pal":"Rainbow","Effects":{"FX":"PS Ballpit","Map1D2D":0,"SX":100,"IX":220,"Custom1":70,"Custom2":180,"Custom3":31,"Check3":1,"GP":1,"RA":20}}],"BrightnessRGB":20},
    "20000":{"n":"HUB75 1D and 2D Loop","playlist":{"ps":[1,10000],"dur":[300,300],"transition":[0,0],"repeat":0,"end":0,"r":0}}
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__HUB75__PLAYLISTS

// 02 | DATA BUSES - HUB75 P2.5 TESTBEDS
// Shared ESP32-S3 N16R8 interface wiring (HUB75 RGB data / row address / control):
// R1/G1/B1 = 11/12/10; R2/G2/B2 = 9/13/8; A/B/C/D/E = 18/5/17/6/4; LAT/OE/CLK = 7/15/16.
// Panel: 128x64, 1/32 scan. Separate 5V panel power and common ground; do not feed panel power through ESP32.
// The three maintained testers supersede the legacy office HUB75 panel builds.

#ifdef DEVICE_TESTBED__LGT__HUB75__PEBBLE_TREE


  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  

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

  /***********************************
   * SECTION: Lighting Template
  ************************************/

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75 P2.5 Pebble Tree",
        "Pin":[11,12,10,9,13,8,18,5,17,6,4,7,15,16],
        "PanelWidth":128,
        "PanelHeight":64,
        "ChainLength":1,
        "Rows":1,
        "Cols":1,
        "BusType":"HUB75E",
        "ColourOrder":"BGR",
        "Start":0,
        "Length":8192
      }
    ],
    "Segments":[
      {
        "Name":"Main",
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "Effects":{
          "Function":"Static Palette",
          "Speed":127,
          "Intensity":127,
          "Grouping":1,
          "RateMs":20
        }
      }
    ],
    "BrightnessRGB":30
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__HUB75__PEBBLE_TREE


#ifdef DEVICE_TESTBED__LGT__HUB75__BULLET_TREE


  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  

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

  /***********************************
   * SECTION: Lighting Template
  ************************************/

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75 P2.5 Bullet Tree",
        "Pin":[11,12,10,9,13,8,18,5,17,6,4,7,15,16],
        "PanelWidth":128,
        "PanelHeight":64,
        "ChainLength":1,
        "Rows":1,
        "Cols":1,
        "BusType":"HUB75E",
        "ColourOrder":"BGR",
        "Start":0,
        "Length":8192
      }
    ],
    "Segments":[
      {
        "Name":"Main",
        "PixelRange":[0,8192],
        "ColourPalette":"Rainbow",
        "Effects":{
          "Function":"Static Palette",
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

#endif // DEVICE_TESTBED__LGT__HUB75__BULLET_TREE


#ifdef DEVICE_TESTBED__LGT__HUB75__ICICLES


  /***********************************
   * SECTION: Lighting Configs
  ************************************/

  #define ENABLE_DEVFEATURE_LIGHTS__HUB75_CONFIG__CHIP_ICN2038S

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
  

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

  /***********************************
   * SECTION: Lighting Template
  ************************************/

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE

  #ifdef DEVICE_TESTBED__LGT__HUB75__ICICLES__OPTION__MATCH_ICICLES_AS_PARTIAL_PANEL_AS_2D

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75 P2.5 Icicles",
        "Pin":[11,12,10,9,13,8,18,5,17,6,4,7,15,16],
        "PanelWidth":128,
        "PanelHeight":64,
        "ChainLength":1,
        "Rows":1,
        "Cols":1,
        "BusType":"HUB75E",
        "ColourOrder":"BGR",
        "Start":0,
        "Length":8192
      }
    ],
    "MatrixConfig":[
      {
        "Width":100,
        "Height":10,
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
        "Name":"Icicles",
        "PixelRange":[0,100,0,10],
        "ColourPalette":"Rainbow",
        "Effects":{
          "Function":"Static Palette",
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

  #endif // DEVICE_TESTBED__LGT__HUB75__ICICLES__OPTION__MATCH_ICICLES_AS_PARTIAL_PANEL_AS_2D

  #ifdef DEVICE_TESTBED__LGT__HUB75__ICICLES__OPTION__FULL_PANEL_AS_2D

  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {
        "Name":"HUB75 P2.5 Icicles",
        "Pin":[11,12,10,9,13,8,18,5,17,6,4,7,15,16],
        "PanelWidth":128,
        "PanelHeight":64,
        "ChainLength":1,
        "Rows":1,
        "Cols":1,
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
        "Name":"Icicles",
        "PixelRange":[0,128,0,64],
        "ColourPalette":"Rainbow",
        "Effects":{
          "Function":"Static Palette",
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

  #endif // DEVICE_TESTBED__LGT__HUB75__ICICLES__OPTION__FULL_PANEL_AS_2D


#endif // DEVICE_TESTBED__LGT__HUB75__ICICLES


// 03 | MATRIX DISPLAYS - ACTIVE WEIGHT DISPLAY

#ifdef DEVICE_TESTBED__LGT__MATRIX__WS2812_WEIGHT_DISPLAY

  #define ENABLE_DEVFEATURE_LIGHT__CUSTOM_PIXEL_DATA

/**
 * @brief 
 * 
 * 
 
 {
  "Segment0": {
    "Name":"Michael", 
    "CustomPixelData": {
      "Index": [
        223, 224, 225, 226, 227, 228, 229, 230, 231,
        232, 233, 234, 235, 236, 237, 238, 239, 240,
        241, 242, 243, 244, 245, 246, 247, 248, 249,
        250, 251, 252, 253, 254, 255
      ],
      "RGB": [
        [255,255,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255], [255,0,255], [255,255,0],
        [255,0,0], [0,255,0], [0,0,255]
      ]
    }
  }
}

 
 */

  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"Pin":2,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":256}
    ],
    "MatrixConfig":[
      {"Width":32,"Height":8,"BottomStart":0,"RightStart":0,"Vertical":1,"Serpentine":1,"xOffset":0,"yOffset":0}
    ],
    "Segment0":{
      "PixelRange":[0,32,0,8],
      "ColourType":3,
      "ColourPalette":"RGBO",
      "SegColour0":{"Hue":180,"Sat":100,"BrightnessRGB":10,"BrightnessCCT":0,"CCT_TempPercentage":0},
      "SegColour1":{"Hue":270,"Sat":100,"BrightnessRGB":5},
      "Effects":{"Function":"Scrolling Text with Baseline","Speed":6,"Intensity":136,"Decimate":0,"Grouping":1,"RateMs":5000,"Custom1":1,"Custom2":133,"Custom3":19,"Check1":1,"Check2":0,"Check3":1},
      "BrightnessRGB":100,
      "BrightnessCCT":0
    },
    "BrightnessRGB":25,
    "BrightnessCCT":0
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MATRIX__WS2812_WEIGHT_DISPLAY


// 04 | PIXEL MAPPING - CONE TESTBEDS

#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_V_1D


  #define ENABLE_DEBUG_FEATURE_MQTT_ANIMATOR_DEBUG_CUSTOM_MAPPING_TABLE

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1010}
    ],
    "Segments":[{
      "PixelRange":[0,1010],
      "ColourPalette":"Orange & Teal",
      "Effects":{"Function":"Static Palette","Speed":255,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":100
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_V_1D


#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_V_2D


  #define ENABLE_DEBUG_FEATURE_MQTT_ANIMATOR_DEBUG_CUSTOM_MAPPING_TABLE
  #define MAX_LED_MEMORY 320000
  #define ENABLE_FEATURE_LIGHTING__REALTIME_MQTT_SETPIXEL

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1010}
    ],
    "MatrixConfig":[
      {"Width":15,"Height":66,"BottomStart":1,"RightStart":0,"Vertical":1,"Serpentine":1,"xOffset":0,"yOffset":0}
    ],
    "Segments":[{
      "PixelRange":[0,15,0,66],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Static Palette","Speed":127,"Intensity":127,"Grouping":10,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":5
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_V_2D


#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_H_1D


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S
  #define MAX_LED_MEMORY 320000

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1000},
      {"n":"L2","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":1000},
      {"n":"L3","Pin":19,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":1000},
      {"n":"L4","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3002,"Length":1}
    ],
    "Segments":[{
      "PixelRange":[0,3003],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":255,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":100
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_H_1D


#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_H_2D


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S
  #define MAX_LED_MEMORY 320000

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1000},
      {"n":"L2","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":1000},
      {"n":"L3","Pin":19,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":1000},
      {"n":"L4","Pin":2,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3002,"Length":1}
    ],
    "MatrixConfig":[
      {"Width":30,"Height":100,"BottomStart":0,"RightStart":0,"Vertical":0,"Serpentine":0,"xOffset":0,"yOffset":0}
    ],
    "Segments":[{
      "PixelRange":[0,30,0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Static Palette","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":100
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_H_2D


#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_H_ESP32S3_1D


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #define MAX_LED_MEMORY 320000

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

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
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
      "Effects":{"Function":"Candles","Intensity":1,"Speed":255,"Grouping":1,"Decimate":1,"Custom1":255,"Custom2":220},
      "BrightnessRGB":100
    }],
    "Preset":{"Load":20000},
    "BrightnessRGB":100
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_H_ESP32S3_1D


#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_H_ESP32S3_2D


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #define MAX_LED_MEMORY 320000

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

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":1000},
      {"n":"L2","Pin":5,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":1000,"Length":1000},
      {"n":"L3","Pin":6,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2000,"Length":1000},
      {"n":"L4","Pin":7,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":3000,"Length":1000}
    ],
    "MatrixConfig":[
      {"Width":40,"Height":100,"BottomStart":0,"RightStart":0,"Vertical":0,"Serpentine":0,"xOffset":0,"yOffset":0}
    ],
    "Segments":[{
      "PixelRange":[0,40,0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Static Palette","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":100
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__MAPPING__CONE_H_ESP32S3_2D


// 05 | SPECIALISED DISPLAYS

#ifdef DEVICE_TESTBED__LGT__DISPLAY__7SEGMENT_CLOCK

  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":2,
        "ColourOrder":"GRBW",
        "BusType":"SK6812_RGBW",
        "Start":0,
        "Length":93
      }
    ],
    "Segment0": {
      "PixelRange": [
        0,
        93
      ],
      "ColourPalette":"RGPBO",
      "ColourType":3,
      "Effects": {
        "Function":"Clock Basic 01",
        "Speed":255,
        "Intensity":127,
        "Grouping":1,
        "RateMs": 20
      },
      "BrightnessRGB": 100,
      "BrightnessCCT": 0
    },
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__DISPLAY__7SEGMENT_CLOCK


#ifdef DEVICE_TESTGROUP__LIGHTING_EFFECTS__L10__ESP32__7SEGMENTCLOCK
  #define DEVICENAME_CTR            "rgbclock_testclock_01"
  #define DEVICENAME_FRIENDLY_CTR   "RGB Dell 32"
  #define DEVICENAME_ROOMHINT_CTR   "Temporary_Bedroom"
  #define MQTT_HOST   "192.168.1.70"
    #define MQTT_PORT     1883
  
  /***********************************
   * SECTION: System Configs
  ************************************/    
  #define ENABLE_FEATURE_WATCHDOG_TIMER
  
  

  // #define DISABLE_SERIAL
  // #define DISABLE_SERIAL0_CORE
  
  // #define ENABLE_ADVANCED_DEBUGGING
  // #define ENABLE_FEATURE_EVERY_SECOND_SPLASH_UPTIME
  // #define ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES
  // #define ENABLE_DEBUG_FEATURE__TASKER_INTERFACE_SPLASH_LONG_LOOPS_WITH_MS 50
  // #define ENABLE_DEBUG_FUNCTION_NAMES


  

  /***********************************
   * SECTION: Network Configs
  ************************************/    

  // 
  #define ENABLE_DEVFEATURE__MQTT_ENABLE_SENDING_LIMIT_MS 2
  // #define ENABLE_DEVFEATURE__MQTT_SHOW_SENDING_LIMIT_DEBUT_MESSAGES

  // #define DISABLE_NETWORK
  // #define DISABLE_NETWORK_WIFI
  #define USE_MODULE_NETWORK_WIFI
  

  
  

  
  
  /***********************************
   * SECTION: Lighting Configs
  ************************************/    

  #define ANIMATION_UPDATOR_TIME_MINIMUM 20
  #define ENABLE_DEVFEATURE_LIGHT__CREATE_VECTOR_RGBCCT_IN_HEADER_ONLY_NEVER_CLEAR
  #define ENABLE_DEBUG_MANUAL_DELAYS

  #define ENABLE_DEVFEATURE_PALETTE__CHANGE_MY_PALETTE_INDEXING_TO_255_RANGE

  #define USE_TEMPLATED_DEFAULT_LIGHTING_DEFINES__LATEST_LIGHTING_AUGUST_2023

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SEGMENT_CLOCK
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION

  #define USE_LIGHTING_TEMPLATE
  // #define USE_LIGHTING_TEMPLATE__BUSSES_MIXED_TWO_I2S_CHANNELS_WITH_TWO_SEGMENTS

  #define STRIP_SIZE_MAX 93 
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":4,
        "ColourOrder":"GRBW",
        "BusType":"SK6812_RGBW",
        "Start":0,
        "Length":93
      }
    ],
    "Segment0": {
      "PixelRange": [
        0,
        93
      ],
      "ColourPalette":97,
      "SegColour0": {
        "Hue": 330,
        "Sat":100,
        "BrightnessRGB":5
      },
      "Effects": {
        "Function":"Clock Basic 01",
        "Speed":1,
        "Intensity":255
      },
      "Transition": {
        "TimeMs": 0,
        "RateMs": 2000
      },
      "BrightnessRGB": 100,
      "BrightnessCCT": 0
    },
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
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
    "\"" D_GPIO_FUNCTION "\":{" 
      #ifdef USE_MODULE_LIGHTS_ADDRESSABLE
      "\"" D_GPIO_PIXELBUS_01_A_CTR "\":4,"                // Digital WS2812
      "\"" D_GPIO_PIXELBUS_02_A_CTR "\":13,"               // Digital WS2812
      "\"" D_GPIO_PIXELBUS_03_A_CTR "\":14,"               // Digital WS2812
      "\"" D_GPIO_PIXELBUS_04_A_CTR "\":27"               // Digital SK6812
      #endif
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  /***********************************
   * SECTION: Device Configs
  ************************************/    

  #define USE_FUNCTION_TEMPLATE
  DEFINE_PGM_CTR(FUNCTION_TEMPLATE)
  "{"    
    "\"" D_MODULE__NETWORK__MQTT__CTR "\":{"
      "\"IfChanged\":10,\"TelePeriod\":60,\"ConfigPeriod\":120,"
      "\"" D_REALTIME_SLOWDOWN "\":0"
    "},"
    "\"Logging\":{\"SerialLevel\":\"Info\"}"   // if changed needs to be reconfigured so its only sent teleperiod amount, but flag is set when needed (rather than ischanged variables)
  "}";

#endif


// 08 | CHIPSETS

#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32_DOIT


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100}
    ],
    "Segments":[{
      "PixelRange":[0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":20
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__CHIPSET__ESP32_DOIT


#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32C3


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100}
    ],
    "Segments":[{
      "PixelRange":[0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":20
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__CHIPSET__ESP32C3


#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32S3


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100}
    ],
    "Segments":[{
      "PixelRange":[0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":20
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__CHIPSET__ESP32S3


#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32S3_N16R8


  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  #define USE_LIGHTING_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":4,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":100}
    ],
    "Segments":[{
      "PixelRange":[0,100],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":20
  }
  )=====";

#endif // DEVICE_TESTBED__LGT__CHIPSET__ESP32S3_N16R8

#endif // _CONFIG__FIRMWARE_GROUP__LIGHTING_EFFECTS_H
