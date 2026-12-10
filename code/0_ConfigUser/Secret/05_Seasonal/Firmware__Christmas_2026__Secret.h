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
****** Enable Defines: Whitehall *******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/


// #define DEVICE_XMAS26__MEADOWS__FRONT_TREE


// #define DEVICE_XMAS26__DININGROOM__TREE

// #define DEVICE_XMAS26__MEADOWS__FRONT_TREE__ESP32_DOIT
// #define DEVICE_COLORADO26_XMAS26__MEADOWS__FRONT_TREE__ESP32S3_N16R8 // meadows front tree new S3 one
// #define DEVICE_COLORADO26_XMAS26__MEADOWS__SIDE_TREE__ESP32S3_N16R8


// #define DEVICE_XMAS26__MEADOWS__ICICLE_HOUSE_FRONT__ESP32_DOIT
// #define DEVICE_XMAS26__MEADOWS__REDBOARD_SPLITTING_NEW_REELS

/**************************************************************************************************************************************************
***************************************************************************************************************************************************
****** Enable Defines: Whitehall *******************************************************************************************************************************
****************************************************************************************************************************************************
*******************************************************************************************************************************************/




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
            "ColourPalette":"Rainbow",
            "Effects": {
              "Function":"Static Palette",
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

#endif
#ifdef DEVICE_COLORADO26_XMAS26__MEADOWS__SIDE_TREE__ESP32S3_N16R8
  #ifndef DEVICENAME_CTR
  #define DEVICENAME_CTR "xmas26__side_tree_esp32s3"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
  #define DEVICENAME_FRIENDLY_CTR "Meadows Side Tree ESP32S3#Outside"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
  #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Meadows"

  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
  #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
  #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
  #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
  #define BOARD_HAS_PSRAM

  // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE

  #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING

  // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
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

  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5

  /**
   * @brief Xmas 2026 Meadows Side Tree
   *
   * Original four-shifter ESP32 DOIT controller PCB,
   * converted to ESP32-S3 N16R8 with extended headers.
   *
   * Left Upper:  6, 17, 18, 8
   * Left Lower:  7, 15, 9, 10
   * Right Upper: 1, 2, 40, 47
   * Right Lower: 42, 41, 39, 38
   *
   * GPIO37 relocated to GPIO47 due to octal PSRAM.
   *
   * Individual output diagnostics:
   * L1 GPIO6  - PASS
   * L2 GPIO17 - CURRENT
   *
   * GPIO48: Onboard reference, 300 pixels.
   * GPIO17: L2 under test, 100 pixels.
   * Remaining 15 external GPIOs forced HIGH.
   *
   * Total: 400 logical pixels.
   */

  // #define USE_LIGHTING_TEMPLATE__OVERRIDE
  // #define USE_LIGHTING_TEMPLATE
  // DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  // R"=====(
  // {
  //   "BusConfig":[
  //     {"n":"Onboard","Pin":48,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":300},
  //     {"n":"L2","Pin":38,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":300,"Length":100}
  //   ],
  //   "Segments":[{
  //     "PixelRange":[0,400],
  //     "ColourPalette":"Rainbow",
  //     "Palette2":"Cold White",
  //     "Effects":{
  //       "Function":"Gradient",
  //       "Intensity":1,
  //       "Speed":255,
  //       "Grouping":1,
  //       "Decimate":1,
  //       "Custom1":255,
  //       "Custom2":220,
  //       "RateMs":1000
  //     },
  //     "BrightnessRGB":100
  //   }],
  //   "BrightnessRGB":100
  // }
  // )=====";

    #define USE_LIGHTING_TEMPLATE__OVERRIDE
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":6,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":300},
      {"n":"L2","Pin":17,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":300,"Length":300},
      {"n":"L3","Pin":18,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":600,"Length":300},
      {"n":"L4","Pin":8,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":900,"Length":300},
      {"n":"L5","Pin":7,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1200,"Length":300},
      {"n":"L6","Pin":15,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1500,"Length":300},
      {"n":"L7","Pin":9,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1800,"Length":300},
      {"n":"L8","Pin":10,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2100,"Length":300},
      {"n":"R1","Pin":1,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2400,"Length":300},
      {"n":"R2","Pin":2,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2700,"Length":300},
      {"n":"R3","Pin":40,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3000,"Length":300},
      {"n":"R4","Pin":48,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3300,"Length":300},
      {"n":"R5","Pin":42,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3600,"Length":300},
      {"n":"R6","Pin":41,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3900,"Length":300},
      {"n":"R7","Pin":39,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4200,"Length":300},
      {"n":"R8","Pin":38,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4500,"Length":300}
    ],
    "Segments":[{
      "PixelRange":[0,4800],
      "ColourPalette":"Rainbow",
      "Palette2":"Cold White",
      "Effects":{
        "Function":"Gradient",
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
    "BrightnessRGB":100
  }
  )=====";

  #define USE_MODULE_TEMPLATE
  #define USE_MODULE_TEMPLATE__OVERRIDE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"0\":\""  D_GPIO_KEY1_INV_CTR "\","

      // "\"6\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L1
      // "\"17\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L2 ACTIVE
      // "\"18\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L3
      // "\"8\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L4
      // "\"7\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L5
      // "\"15\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L6
      // "\"9\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L7
      // "\"10\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // L8

      // "\"1\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R1
      // "\"2\":\""  D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R2
      // "\"40\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R3
      // "\"48\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R4*  hardwired onboard led
      // "\"47\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R4 48 should be moved to 47
      // "\"42\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R5
      // "\"41\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R6
      // "\"39\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\"," // R7
      // "\"38\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\""  // R8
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
****** DEVICE: Front Tree ESP32 DOIT *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/





#ifdef DEVICE_XMAS26__MEADOWS__FRONT_TREE__ESP32_DOIT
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
  * SECTION: Enable with one line (to make it easier to switch on and off for debugging)
 ************************************/  
  // #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

//  /***********************************
//   * SECTION: Sensor Configs
//  ************************************/  

//   #if defined(ENABLE_TEMPLATE_SECTION__SENSORS__MOTION) || defined(ENABLE_TEMPLATE_SECTION__SENSORS__RADAR_3p18GHZ)
//    #define USE_MODULE_SENSORS_INTERFACE
//    #define USE_MODULE_SENSORS_PIR
//     //  #define USE_TEMPLATED_DEFAULT_MOTION_RULE_TEMPLATE_FIRST_SWITCH_IS_MOTION_SENSOR_EVENT
//  #endif


  /***********************************
   * SECTION: Lighting Configs
  ************************************/   


  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BETA
  // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

  // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
  // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

  // #define ENABLE_BUSCONFIG_1X_TEST_BUILD
  // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
  // #define ENABLE_BUSCONFIG_16X_1800_200
  // #define ENABLE_BUSCONFIG_16X_TESTING
  // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
  // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
  #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE
  // #define ENABLE_BUSCONFG__OUTPUTS_16X_10LEDS

  
  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16


  
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #ifdef ENABLE_BUSCONFIG_1X_TEST_BUILD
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
            "Length":100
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
            "ColourPalette":"Rainbow",
            "Effects": {
              "Function":"Static Palette",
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
  
  #ifdef ENABLE_BUSCONFIG_8X_TEST_OUTPUTS

  /**
   * @brief tree physical wiring connections
   * 16 outputs
   */
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":4,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":250
      },
      {
        "Pin":18,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":250,
        "Length":250
      },
      {
        "Pin":19,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":500,
        "Length":250
      },
      {
        "Pin":21,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":750,
        "Length":250
      },
      {
        "Pin":16,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1000,
        "Length":250
      },
      {
        "Pin":17,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1250,
        "Length":250
      },
      {
        "Pin":22,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1500,
        "Length":250
      },
      {
        "Pin":23,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1750,
        "Length":250
      },
      {
        "Pin":13,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2000,
        "Length":250
      }
    ],
    "Segment0": {
      "PixelRange": [
        0,
        2250
      ],
      "ColourPalette":"Snowy 02",
      "Effects": {
        "Function":"Static Palette",
        "Speed":127,
        "Intensity":127,
        "Grouping":1,
        "RateMs": 25
      },
      "BrightnessRGB": 100,
      "BrightnessCCT": 0
    },
    "BrightnessRGB": 0,
    "BrightnessCCT": 0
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
  #ifdef ENABLE_BUSCONFIG_16X_1800_200

  /**
   * @brief tree physical wiring connections
   * 16 outputs
   */
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":4,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":250
      },
      {
        "Pin":18,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":250,
        "Length":250
      },
      {
        "Pin":19,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":500,
        "Length":250
      },
      {
        "Pin":21,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":750,
        "Length":250
      },
      {
        "Pin":16,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1000,
        "Length":250
      },
      {
        "Pin":17,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1250,
        "Length":250
      },
      {
        "Pin":22,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1500,
        "Length":250
      },
      {
        "Pin":23,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1750,
        "Length":250
      },
      {
        "Pin":13,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2000,
        "Length":250
      },
      {
        "Pin":12,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2250,
        "Length":250
      },
      {
        "Pin":26,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2500,
        "Length":250
      },
      {
        "Pin":32,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2750,
        "Length":250
      },
      {
        "Pin":14,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3000,
        "Length":250
      },
      {
        "Pin":27,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3250,
        "Length":250
      }
    ],
    "Segment0": {
      "PixelRange": [
        0,
        3500
      ],
      "ColourPalette":"Snowy 02",
      "Effects": {
        "Function":"Static Palette",
        "Speed":255,
        "Intensity":127,
        "Grouping":1,
        "RateMs": 1000
      },
      "BrightnessRGB": 100,
      "BrightnessCCT": 0
    },
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
  }
  )=====";

 
  //     {
  //       "Pin":25,
  //       "ColourOrder":"RGB",
  //       "BusType":"WS2812_RGB",
  //       "Start":3500,
  //       "Length":250
  //     },
  //     {
  //       "Pin":33,
  //       "ColourOrder":"RGB",
  //       "BusType":"WS2812_RGB",
  //       "Start":3750,
  //       "Length":250
  //     }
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


  #ifdef ENABLE_BUSCONFIG_16X_TESTING

  /**
   * @brief tree physical wiring connections
   * 16 outputs
   */
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":4,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":250
      },
      {
        "Pin":18,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":250,
        "Length":250
      },
      {
        "Pin":19,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":500,
        "Length":250
      },
      {
        "Pin":21,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":750,
        "Length":250
      },
      {
        "Pin":16,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1000,
        "Length":250
      },
      {
        "Pin":17,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1250,
        "Length":250
      },
      {
        "Pin":22,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1500,
        "Length":250
      },
      {
        "Pin":23,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1750,
        "Length":250
      },
      {
        "Pin":13,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2000,
        "Length":250
      },
      {
        "Pin":12,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2250,
        "Length":250
      },
      {
        "Pin":26,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2500,
        "Length":250
      },
      {
        "Pin":32,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":2750,
        "Length":250
      },
      {
        "Pin":14,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3000,
        "Length":250
      },
      {
        "Pin":27,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3250,
        "Length":250
      },
      {
        "n":"16",
        "Pin":25,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3500,
        "Length":250
      },
      {
        "n":"16",
        "Pin":33,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3750,
        "Length":250
      }
    ],
    "Segment0": {
      "PixelRange": [
        0,
        4000
      ],
      "ColourPalette":"Snowy 02",
      "Effects": {
        "Function":"Static Palette",
        "Speed":255,
        "Intensity":127,
        "Grouping":1,
        "RateMs": 1000
      },
      "BrightnessRGB": 100,
      "BrightnessCCT": 0
    },
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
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

  

  #ifdef ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE

//   #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  // #define MAX_LED_MEMORY 64000*5
  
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
        "n":"L2",
        "Pin":18,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":250,
        "Length":250
      },
      {
        "n":"L3",
        "Pin":16,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":500,
        "Length":250
      },
      {
        "n":"L4",
        "Pin":17,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":750,
        "Length":250
      },
      {
        "n":"L5",
        "Pin":19,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1000,
        "Length":200
      },
      {
        "n":"L6",
        "Pin":21,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1200,
        "Length":200
      },
      {
        "n":"L7",
        "Pin":22,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":1400,
        "Length":200
      },
      {
        "n":"L8",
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
    "Segments":[
      {
        "PixelRange": [
            0,
            3000
        ],
        "ColourPalette":"Snowy 02",
        "Palette2":"Cold White",
        "Effects": {
            "Function":"Static Palette",
            "Intensity":1,
            "Speed":255,
            "Grouping":1,
            "Decimate":1,
            "Custom1":255,
            "Custom2":220,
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
      // "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
      // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"25\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"33\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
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

  
  #ifdef ENABLE_BUSCONFG__OUTPUTS_16X_10LEDS

//   #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  // #define MAX_LED_MEMORY 64000*5
  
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
        "Length":10
      },
      {
        "n":"L2",
        "Pin":18,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":10,
        "Length":10
      },
      {
        "n":"L3",
        "Pin":16,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":20,
        "Length":10
      },
      {
        "n":"L4",
        "Pin":17,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":30,
        "Length":10
      },
      {
        "n":"L5",
        "Pin":19,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":40,
        "Length":10
      },
      {
        "n":"L6",
        "Pin":21,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":50,
        "Length":10
      },
      {
        "n":"L7",
        "Pin":22,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":60,
        "Length":10
      },
      {
        "n":"L8",
        "Pin":23,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":70,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":13,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":80,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":12,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":900,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":14,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":100,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":27,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":110,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":26,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":120,
        "Length":10
      },
      {
        "n":"L1",
        "Pin":32,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":130,
        "Length":10
      }
    ],
    "Segments":[
      {
        "PixelRange": [
            0,
            140
        ],
        "ColourPalette":"Snowy 02",
        "Palette2":"Cold White",
        "Effects": {
            "Function":"Static Palette",
            "Intensity":1,
            "Speed":255,
            "Grouping":1,
            "Decimate":1,
            "Custom1":255,
            "Custom2":220,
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
      // "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
      // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"25\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
    //   "\"33\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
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


  #ifdef ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT

  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5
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
   * 19  22       26  25
   * 21  23       32  33
   * 
   */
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
      },
      {
        "n":"L1",
        "Pin":25,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3500,
        "Length":250
      },
      {
        "n":"L1",
        "Pin":33,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":3750,
        "Length":250
      }
    ],
    "Segments":[
      {
        "PixelRange":"MatchBus",
        "ColourPalette":"RGPBY",
        "Effects": {
          "Function":"Static Palette",
          "Speed":255,
          "Intensity":127,
          "Grouping":50,
          "RateMs": 1000
        },
        "BrightnessRGB": 100,
        "BrightnessCCT": 0
      }      
    ],
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
  }
  )=====";

  //27 not working, or bottom right R3R4

  #define MAX_NUM_SEGMENTS 16

  
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"    
      // "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
      // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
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


  
  

  #ifdef ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS

  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
  #define MAX_LED_MEMORY 64000*5
  /**
   * @brief tree physical wiring connections
   * 16 outputs
   * 
   * C1L1 
   * 
   * UNK: 
   * Good: 27,4, 18, 19, 21, 16, 
   * 
   * 
   * 
   */
  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE) 
  R"=====(
  {
    "BusConfig":[
      {
        "Pin":32,
        "ColourOrder":"RGB",
        "BusType":"WS2812_RGB",
        "Start":0,
        "Length":250
      }
    ],
    "Segments":[
      {
        "PixelRange":"MatchBus",
        "ColourPalette":"RGPBO",
        "Effects": {
          "Function":"Static Palette",
          "Speed":255,
          "Intensity":127,
          "Grouping":50,
          "RateMs": 1000
        },
        "BrightnessRGB": 100,
        "BrightnessCCT": 0
      }      
    ],
    "BrightnessRGB": 100,
    "BrightnessCCT": 0
  }
  )=====";

  //27 not working, or bottom right R3R4

  #define MAX_NUM_SEGMENTS 16

  
  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"    
      // "\"28\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\"," // Bus8
      // "\"13\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"12\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"26\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"32\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"14\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
          // "\"27\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR   "\","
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

#endif // DEVICE_END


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


      #define USE_LIGHTING_TEMPLATE__OVERRIDE
      #define USE_LIGHTING_TEMPLATE
      DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
      R"=====(
      {
        "BusConfig":[
          {"n":"L1","Pin":4,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":500},
          {"n":"L2","Pin":5,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":500,"Length":500},
          {"n":"L3","Pin":6,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1000,"Length":500},
          {"n":"L4","Pin":7,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1500,"Length":500},
          {"n":"L5","Pin":15,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2000,"Length":200},
          {"n":"L6","Pin":16,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2200,"Length":200},
          {"n":"L7","Pin":17,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2400,"Length":200},
          {"n":"L8","Pin":18,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2600,"Length":200},
          {"n":"R1","Pin":1,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2800,"Length":200},
          {"n":"R2","Pin":2,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3000,"Length":250},
          {"n":"R3","Pin":42,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3250,"Length":250},
          {"n":"R4","Pin":41,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3500,"Length":250},
          {"n":"R5","Pin":40,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3750,"Length":250},
          {"n":"R6","Pin":39,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4000,"Length":250},
          {"n":"R7","Pin":38,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4250,"Length":250},
          {"n":"R8","Pin":21,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4500,"Length":250}
        ],
        "Segments":[{
          "PixelRange":[0,4750],
          "ColourPalette":"Snowy 02",
          "Palette2":"Cold White",
          "Effects":{
            "Function":"Fairy",
            "Intensity":1,
            "Speed":255,
            "Grouping":100,
            "Decimate":1,
            "Custom1":255,
            "Custom2":220,
            "RateMs":1000
          },
          "BrightnessRGB":100
        }],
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



// #ifdef DEVICE_COLORADO26_XMAS26__MEADOWS__SIDE_TREE__ESP32S3_N16R8
//   #ifndef DEVICENAME_CTR
//   #define DEVICENAME_CTR "xmas26__side_tree_esp32s3"
//   #endif
//   #ifndef DEVICENAME_FRIENDLY_CTR
//   #define DEVICENAME_FRIENDLY_CTR "Meadows Side Tree ESP32S3#Outside"
//   #endif
//   #ifndef DEVICENAME_DESCRIPTION_CTR
//   #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
//   #endif
//   #define DEVICENAME_ROOMHINT_CTR "Meadows"

//   #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE
//   #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
//   #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
//   #define FIRMWARE_DEFAULT__LIGHTING_EFFECTS__ALL
//   #define BOARD_HAS_PSRAM

//   // #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
//   #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE

//   #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_FLASHING_EXTENDED
//   #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL4_FLASHING_COMPLETE

//   #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING

//   // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
//   // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__RAY_TRACING

//   /***********************************
//   * SECTION: Enable Grouped
//   ************************************/

//   /***********************************
//   * SECTION: Network Configs
//   ************************************/

//   /***********************************
//   * SECTION: Lighting Configs
//   ************************************/

//   #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

//   #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
//   #define MAX_LED_MEMORY 64000*5

//   /**
//    * @brief Xmas 2026 Meadows Side Tree
//    *
//    * Original four-shifter ESP32 DOIT controller PCB,
//    * converted to ESP32-S3 N16R8 with extended headers.
//    *
//    * Left Upper:   6, 17, 18, 8
//    * Left Lower:   7, 15, 9, 10
//    * Right Upper:  1, 2, 40, 47
//    * Right Lower: 42, 41, 39, 38
//    *
//    * GPIO37 relocated to GPIO47 due to octal PSRAM.
//    *
//    * 16 outputs x 300 pixels = 4800 pixels
//    */

//   #define USE_LIGHTING_TEMPLATE__OVERRIDE
//   #define USE_LIGHTING_TEMPLATE
//   DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
//   R"=====(
//   {
//     "BusConfig":[
//       {"n":"L1","Pin":6,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":300},
//       {"n":"L2","Pin":17,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":300,"Length":300},
//       {"n":"L3","Pin":18,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":600,"Length":300},
//       {"n":"L4","Pin":8,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":900,"Length":300},
//       {"n":"L5","Pin":7,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1200,"Length":300},
//       {"n":"L6","Pin":15,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1500,"Length":300},
//       {"n":"L7","Pin":9,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":1800,"Length":300},
//       {"n":"L8","Pin":10,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2100,"Length":300},
//       {"n":"R1","Pin":1,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2400,"Length":300},
//       {"n":"R2","Pin":2,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":2700,"Length":300},
//       {"n":"R3","Pin":40,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3000,"Length":300},
//       {"n":"R4","Pin":47,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3300,"Length":300},
//       {"n":"R5","Pin":42,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3600,"Length":300},
//       {"n":"R6","Pin":41,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":3900,"Length":300},
//       {"n":"R7","Pin":39,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4200,"Length":300},
//       {"n":"R8","Pin":38,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":4500,"Length":300}
//     ],
//     "Segments":[{
//       "PixelRange":[0,4800],
//       "ColourPalette":"RGPBY",
//       "Palette2":"Cold White",
//       "Effects":{
//         "Function":"Static Palette",
//         "Intensity":1,
//         "Speed":255,
//         "Grouping":100,
//         "Decimate":1,
//         "Custom1":255,
//         "Custom2":220,
//         "RateMs":1000
//       },
//       "BrightnessRGB":100
//     }],
//     "BrightnessRGB":100
//   }
//   )=====";

//   #define USE_MODULE_TEMPLATE
//   DEFINE_PGM_CTR(MODULE_TEMPLATE)
//   "{"
//     "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
//     "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
//     "\"" D_GPIO_NUMBER "\":{"
//       "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
//     "},"
//     "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
//     "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
//   "}";

// #endif // END DEVICE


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
        "ColourOrder":"GRB",
        "Start":0,
        "Length":200
      },
      {
        "Name":"L2",
        "Pin":4,
        "BusType":"WS2812_RGB",
        "ColourOrder":"GRB",
        "Start":200,
        "Length":200
      },
      {
        "Name":"L3",
        "Pin":18,
        "BusType":"WS2812_RGB",
        "ColourOrder":"GRB",
        "Start":400,
        "Length":200
      },
      {
        "Name":"L4",
        "Pin":19,
        "BusType":"WS2812_RGB",
        "ColourOrder":"GRB",
        "Start":600,
        "Length":400
      }
    ],
    "MatrixConfig":[
      {
        "Width":100,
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
        "Name":"House Front Icicles 100x10",
        "PixelRange":[0,100,0,10],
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








#endif