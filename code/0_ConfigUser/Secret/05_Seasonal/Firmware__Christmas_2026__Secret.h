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

#define DEVICE_XMAS26__MEADOWS__FRONT_TREE__ESP32_DOIT
// #define DEVICE_COLORADO26_XMAS26__MEADOWS__FRONT_TREE__ESP32S3_N16R8 // meadows front tree new S3 one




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

#endif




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
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

  // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
  // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

  // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
  // #define ENABLE_BUSCONFIG_16X_1800_200
  // #define ENABLE_BUSCONFIG_16X_TESTING
  // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
  // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
  #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE

  
  #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  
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
        "Function":"Static",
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
        "Function":"Static",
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
        "Function":"Static",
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
            "Function":"Static",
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
          "Function":"Static",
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
          "Function":"Static",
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






















/**************************************************************************************************************************************************
****************************************************************************************************************************************************************
**************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
****** DEVICE: TO SORT *******************************************************************************************************************************
****************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
***************************************************************************************************************************************************
*******************************************************************************************************************************************/



                                                            // /**
                                                            //  * @brief
                                                            //  *
                                                            //  * Xmas 2026 Meadows Front Tree
                                                            //  * ESP32-S3 N16R8
                                                            //  *
                                                            //  * 16 lighting outputs via 2x SN74HCT245
                                                            //  *
                                                            //  *          fH     -> Boot/config may fail if pin is pulled HIGH at reset
                                                            //  *          fL     -> Boot/config may fail if pin is pulled LOW at reset
                                                            //  *          STRAP  -> Boot/configuration strapping pin
                                                            //  *          BIL    -> Built-in LED / RGB LED
                                                            //  *          USB    -> Native USB D-/D+
                                                            //  *          UART0  -> Default UART0 TX/RX
                                                            //  *          JTAG   -> Default JTAG-capable pins
                                                            //  *          MEM    -> Flash / Octal PSRAM internal/module connections
                                                            //  *
                                                            //  *          USB-C "USB"
                                                            //  *            PC <-> ESP32-S3 native USB
                                                            //  *            uses GPIO19/20
                                                            //  *            supports native USB CDC/JTAG/device modes
                                                            //  *
                                                            //  *          USB-C "COM"
                                                            //  *            PC <-> USB-UART bridge <-> ESP32-S3 UART0
                                                            //  *            uses GPIO43/44
                                                            //  *            traditional serial flashing / serial monitor
                                                            //  *
                                                            //  *          OUT01 -> OUT16 = dedicated lighting data outputs
                                                            //  *
                                                            //  *
                                                            //  *                              ESP32-S3 N16R8
                                                            //  *
                                                            //  *                          _______________________
                                                            //  *                    3V3  |3V3                GND | GND
                                                            //  *                    3V3  |3V3              GPIO43| UART0 TX
                                                            //  *                    RST  |RST              GPIO44| UART0 RX
                                                            //  *             OUT01 GPIO4 |4                 GPIO1| spare
                                                            //  *             OUT02 GPIO5 |5                 GPIO2| spare
                                                            //  *             OUT03 GPIO6 |6                GPIO42| JTAG / spare
                                                            //  *             OUT04 GPIO7 |7                GPIO41| JTAG / spare
                                                            //  *             OUT05 GPIO15|15               GPIO40| JTAG / spare
                                                            //  *             OUT06 GPIO16|16               GPIO39| JTAG / spare
                                                            //  *             OUT07 GPIO17|17               GPIO38| spare
                                                            //  *             OUT08 GPIO18|18               GPIO37| MEM / unavailable
                                                            //  *             OUT09 GPIO8 |8                GPIO36| MEM / unavailable
                                                            //  *             OUT10 GPIO3 |3                GPIO35| MEM / unavailable
                                                            //  *          STRAP fH GPIO46|46                GPIO0| STRAP fL / BOOT
                                                            //  *             OUT11 GPIO9 |9                GPIO45| STRAP fH
                                                            //  *             OUT12 GPIO10|10               GPIO48| spare
                                                            //  *             OUT13 GPIO11|11               GPIO47| BIL RGB LED / spare
                                                            //  *             OUT14 GPIO12|12               GPIO21| spare
                                                            //  *             OUT15 GPIO13|13               GPIO20| USB D+
                                                            //  *             OUT16 GPIO14|14               GPIO19| USB D-
                                                            //  *         5V INPUT ONLY   |5V0          ^     GND | GND
                                                            //  *                    GND  |GND  |USB| |COM|   GND | GND
                                                            //  *                          _______________________
                                                            //  *
                                                            //  *
                                                            //  * Lighting output allocation
                                                            //  *
                                                            //  * SN74HCT245 #1
                                                            //  *
                                                            //  *   OUT01 -> GPIO4
                                                            //  *   OUT02 -> GPIO5
                                                            //  *   OUT03 -> GPIO6
                                                            //  *   OUT04 -> GPIO7
                                                            //  *   OUT05 -> GPIO15
                                                            //  *   OUT06 -> GPIO16
                                                            //  *   OUT07 -> GPIO17
                                                            //  *   OUT08 -> GPIO18
                                                            //  *
                                                            //  * SN74HCT245 #2
                                                            //  *
                                                            //  *   OUT09 -> GPIO8
                                                            //  *   OUT10 -> GPIO3
                                                            //  *   OUT11 -> GPIO9
                                                            //  *   OUT12 -> GPIO10
                                                            //  *   OUT13 -> GPIO11
                                                            //  *   OUT14 -> GPIO12
                                                            //  *   OUT15 -> GPIO13
                                                            //  *   OUT16 -> GPIO14
                                                            //  *
                                                            //  *
                                                            //  * Reserved / deliberately avoided
                                                            //  *
                                                            //  *   GPIO0  -> STRAP fL / BOOT
                                                            //  *   GPIO45 -> STRAP fH
                                                            //  *   GPIO46 -> STRAP fH
                                                            //  *
                                                            //  *   GPIO19, GPIO20 -> Native USB
                                                            //  *   GPIO35, GPIO36, GPIO37 -> Octal PSRAM / unavailable on N16R8
                                                            //  *   GPIO39..GPIO42 -> Leave available for JTAG/debug
                                                            //  *   GPIO43, GPIO44 -> UART0
                                                            //  *
                                                            //  * GPIO3 note
                                                            //  *
                                                            //  *   GPIO3 -> STRAP / JTAG configuration
                                                            //  *            deliberately used as OUT10
                                                            //  *            do not externally bias during reset
                                                            //  *
                                                            //  *
                                                            //  * Octal PSRAM pins exposed on this header
                                                            //  *
                                                            //  *   GPIO35 -> MEM / unavailable
                                                            //  *   GPIO36 -> MEM / unavailable
                                                            //  *   GPIO37 -> MEM / unavailable
                                                            //  *
                                                            //  *   GPIO38 -> usable
                                                            //  *   GPIO39 -> usable
                                                            //  *   GPIO40 -> usable
                                                            //  *   GPIO41 -> usable
                                                            //  *   GPIO42 -> usable
                                                            //  *
                                                            //  *
                                                            //  * Useful spare GPIO
                                                            //  *
                                                            //  *   GPIO1
                                                            //  *   GPIO2
                                                            //  *   GPIO21
                                                            //  *   GPIO38
                                                            //  *   GPIO48
                                                            //  *
                                                            //  *   GPIO39..GPIO42 -> usable, but deliberately kept free for JTAG/debug
                                                            //  *   GPIO47 -> Built-in RGB LED; usable if onboard LED is not required
                                                            //  *
                                                            //  *
                                                            //  * Power
                                                            //  *
                                                            //  *   3V3 -> 3.3 V rail
                                                            //  *   5V0 -> 5 V INPUT ONLY
                                                            //  *   GND -> Ground
                                                            //  *
                                                            //  */


                                                            // #ifdef DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8
                                                            //   #ifndef DEVICENAME_CTR
                                                            //   #define DEVICENAME_CTR          "coxmas24__redboard_01"
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_FRIENDLY_CTR
                                                            //   #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_DESCRIPTION_CTR
                                                            //   #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
                                                            //   #endif
                                                            //   #define DEVICENAME_ROOMHINT_CTR "testgroup"


                                                            //  /***********************************
                                                            //   * SECTION: Enable with one line (to make it easier to switch on and off for debugging)
                                                            //  ************************************/
                                                            //   // #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

                                                            // //  /***********************************
                                                            // //   * SECTION: Sensor Configs
                                                            // //  ************************************/

                                                            // //   #if defined(ENABLE_TEMPLATE_SECTION__SENSORS__MOTION) || defined(ENABLE_TEMPLATE_SECTION__SENSORS__RADAR_3p18GHZ)
                                                            // //   #define USE_MODULE_SENSORS_INTERFACE
                                                            // //   #define USE_MODULE_SENSORS_PIR
                                                            // //   // #define USE_TEMPLATED_DEFAULT_MOTION_RULE_TEMPLATE_FIRST_SWITCH_IS_MOTION_SENSOR_EVENT
                                                            // //   #endif


                                                            //   /***********************************
                                                            //    * SECTION: Lighting Configs
                                                            //   ************************************/


                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BETA
                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

                                                            //   // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
                                                            //   // #define ENABLE_BUSCONFIG_16X_1800_200
                                                            //   // #define ENABLE_BUSCONFIG_16X_TESTING
                                                            //   // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
                                                            //   // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
                                                            //   // #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE
                                                            //   #define ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW

                                                            //   // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

                                                            //   #ifdef ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   /**
                                                            //    * @brief tree physical wiring connections
                                                            //    *
                                                            //    * 16-port PCB:
                                                            //    *
                                                            //    *   OUT01 GPIO4
                                                            //    *   OUT02 GPIO5
                                                            //    *   OUT03 GPIO6
                                                            //    *   OUT04 GPIO7
                                                            //    *   OUT05 GPIO15
                                                            //    *   OUT06 GPIO16
                                                            //    *   OUT07 GPIO17
                                                            //    *   OUT08 GPIO18
                                                            //    *
                                                            //    *   OUT09 GPIO8
                                                            //    *   OUT10 GPIO3
                                                            //    *   GPIO46 UNUSED
                                                            //    *   OUT11 GPIO9
                                                            //    *   OUT12 GPIO10
                                                            //    *   OUT13 GPIO11
                                                            //    *   OUT14 GPIO12
                                                            //    *   OUT15 GPIO13
                                                            //    *   OUT16 GPIO14
                                                            //    *
                                                            //    * All 16 lighting outputs are on the left-side GPIO header block.
                                                            //    *
                                                            //    * GPIO3 is a strapping pin and is deliberately used as OUT10.
                                                            //    * Do not externally bias GPIO3 during reset.
                                                            //    *
                                                            //    * GPIO46 is deliberately skipped.
                                                            //    *
                                                            //    * Spare GPIO:
                                                            //    *   GPIO1
                                                            //    *   GPIO2
                                                            //    *   GPIO21
                                                            //    *   GPIO38
                                                            //    *   GPIO48
                                                            //    *
                                                            //    * GPIO47 is used by the onboard RGB LED.
                                                            //    */

                                                            //   #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO

                                                            //   // #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
                                                            //   #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
                                                            //   #define MAX_LED_MEMORY 64000*5

                                                            //   #define USE_LIGHTING_TEMPLATE
                                                            //   DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
                                                            //   R"=====(
                                                            //   {
                                                            //     "BusConfig":[
                                                            //       {
                                                            //         "n":"L1",
                                                            //         "Pin":4,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":0,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L2",
                                                            //         "Pin":5,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":250,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L3",
                                                            //         "Pin":6,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":500,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L4",
                                                            //         "Pin":7,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":750,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L5",
                                                            //         "Pin":15,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L6",
                                                            //         "Pin":16,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L7",
                                                            //         "Pin":17,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L8",
                                                            //         "Pin":18,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L9",
                                                            //         "Pin":8,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1800,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L10",
                                                            //         "Pin":3,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L11",
                                                            //         "Pin":9,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L12",
                                                            //         "Pin":10,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L13",
                                                            //         "Pin":11,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L14",
                                                            //         "Pin":12,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2800,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L15",
                                                            //         "Pin":13,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":3000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L16",
                                                            //         "Pin":14,
                                                            //         "ColourOrder":"GRB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":3200,
                                                            //         "Length":200
                                                            //       }
                                                            //     ],
                                                            //     "Segments":[
                                                            //       {
                                                            //         "PixelRange":[
                                                            //           0,
                                                            //           3400
                                                            //         ],
                                                            //         "ColourPalette":"Snowy 02",
                                                            //         "Palette2":"Cold White",
                                                            //         "Effects":{
                                                            //           "Function":"Colour Waves",
                                                            //           "Intensity":200,
                                                            //           "Speed":200,
                                                            //           "Grouping":1,
                                                            //           "Decimate":1,
                                                            //           "Custom1":255,
                                                            //           "Custom2":220,
                                                            //           "RateMs":1000
                                                            //         },
                                                            //         "BrightnessRGB":100
                                                            //       }
                                                            //     ],
                                                            //     "BrightnessRGB":100
                                                            //   }
                                                            //   )=====";

                                                            //   #define USE_MODULE_TEMPLATE
                                                            //   DEFINE_PGM_CTR(MODULE_TEMPLATE)
                                                            //   "{"
                                                            //     "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
                                                            //     "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
                                                            //     "\"" D_GPIO_NUMBER "\":{"
                                                            //       #ifdef USE_MODULE_SENSORS_BUTTONS
                                                            //       "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
                                                            //       #endif
                                                            //     "},"
                                                            //     "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
                                                            //     "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
                                                            //   "}";

                                                            //   #endif // ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            // #endif // DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8


                                                            // #ifdef DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8_02
                                                            //   #ifndef DEVICENAME_CTR
                                                            //   #define DEVICENAME_CTR          "coxmas24__redboard_01"
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_FRIENDLY_CTR
                                                            //   #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_DESCRIPTION_CTR
                                                            //   #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
                                                            //   #endif
                                                            //   #define DEVICENAME_ROOMHINT_CTR "testgroup"


                                                            //  /***********************************
                                                            //   * SECTION: Enable with one line (to make it easier to switch on and off for debugging)
                                                            //  ************************************/
                                                            //   // #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

                                                            // //  /***********************************
                                                            // //   * SECTION: Sensor Configs
                                                            // //  ************************************/

                                                            // //   #if defined(ENABLE_TEMPLATE_SECTION__SENSORS__MOTION) || defined(ENABLE_TEMPLATE_SECTION__SENSORS__RADAR_3p18GHZ)
                                                            // //   #define USE_MODULE_SENSORS_INTERFACE
                                                            // //   #define USE_MODULE_SENSORS_PIR
                                                            // //   // #define USE_TEMPLATED_DEFAULT_MOTION_RULE_TEMPLATE_FIRST_SWITCH_IS_MOTION_SENSOR_EVENT
                                                            // //   #endif


                                                            //   /***********************************
                                                            //    * SECTION: Lighting Configs
                                                            //   ************************************/


                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BETA
                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

                                                            //   // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
                                                            //   // #define ENABLE_BUSCONFIG_16X_1800_200
                                                            //   // #define ENABLE_BUSCONFIG_16X_TESTING
                                                            //   // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
                                                            //   // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
                                                            //   // #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE
                                                            //   #define ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW

                                                            //   // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16


                                                            //   #ifdef ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   // // #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
                                                            //   // #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
                                                            //   // #define MAX_LED_MEMORY 64000*5
                                                            //   // #define MAX_NUM_SEGMENTS 16

                                                            //   /**
                                                            //    * @brief tree physical wiring connections
                                                            //    *
                                                            //    * 16-port PCB:
                                                            //    *
                                                            //    *   OUT01 GPIO1
                                                            //    *   OUT02 GPIO2
                                                            //    *   OUT03 GPIO4
                                                            //    *   OUT04 GPIO5
                                                            //    *   OUT05 GPIO6
                                                            //    *   OUT06 GPIO7
                                                            //    *   OUT07 GPIO8
                                                            //    *   OUT08 GPIO9
                                                            //    *
                                                            //    *   OUT09 GPIO10
                                                            //    *   OUT10 GPIO11
                                                            //    *   OUT11 GPIO12
                                                            //    *   OUT12 GPIO13
                                                            //    *   OUT13 GPIO14
                                                            //    *   OUT14 GPIO15
                                                            //    *   OUT15 GPIO16
                                                            //    *   OUT16 GPIO17
                                                            //    *
                                                            //    * Current tree uses outputs 1-14.
                                                            //    * Outputs 15-16 remain available.
                                                            //    */

                                                            //   #define USE_LIGHTING_TEMPLATE
                                                            //   DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
                                                            //   R"=====(
                                                            //   {
                                                            //     "BusConfig":[
                                                            //       {
                                                            //         "n":"L1",
                                                            //         "Pin":1,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":0,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L2",
                                                            //         "Pin":2,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":250,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L3",
                                                            //         "Pin":4,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":500,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L4",
                                                            //         "Pin":5,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":750,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L5",
                                                            //         "Pin":6,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L6",
                                                            //         "Pin":7,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L7",
                                                            //         "Pin":8,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L8",
                                                            //         "Pin":9,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L9",
                                                            //         "Pin":10,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1800,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L10",
                                                            //         "Pin":11,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L11",
                                                            //         "Pin":12,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L12",
                                                            //         "Pin":13,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L13",
                                                            //         "Pin":14,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L14",
                                                            //         "Pin":15,
                                                            //         "ColourOrder":"RGB",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2800,
                                                            //         "Length":200
                                                            //       }
                                                            //     ],
                                                            //     "Segments":[
                                                            //       {
                                                            //         "PixelRange":[
                                                            //           0,
                                                            //           3000
                                                            //         ],
                                                            //         "ColourPalette":"Snowy 02",
                                                            //         "Palette2":"Cold White",
                                                            //         "Effects":{
                                                            //           "Function":"Static",
                                                            //           "Intensity":1,
                                                            //           "Speed":255,
                                                            //           "Grouping":1,
                                                            //           "Decimate":1,
                                                            //           "Custom1":255,
                                                            //           "Custom2":220,
                                                            //           "RateMs":1000
                                                            //         },
                                                            //         "BrightnessRGB":100
                                                            //       }
                                                            //     ],
                                                            //     "BrightnessRGB":100
                                                            //   }
                                                            //   )=====";


                                                            //   #define USE_MODULE_TEMPLATE
                                                            //   DEFINE_PGM_CTR(MODULE_TEMPLATE)
                                                            //   "{"
                                                            //     "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
                                                            //     "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
                                                            //     "\"" D_GPIO_NUMBER "\":{"
                                                            //       #ifdef USE_MODULE_SENSORS_BUTTONS
                                                            //       "\"18\":\"" D_GPIO_KEY1_INV_CTR  "\","
                                                            //       "\"21\":\"" D_GPIO_KEY2_INV_CTR  "\","
                                                            //       "\"47\":\"" D_GPIO_KEY3_INV_CTR  "\""
                                                            //       #endif
                                                            //     "},"
                                                            //     "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
                                                            //     "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
                                                            //   "}";

                                                            //   #endif // ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE

                                                            // #endif // DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8



                                                            // /**
                                                            //  * @brief
                                                            //  *
                                                            //  * Xmas 2026 Meadows Front Tree
                                                            //  * ESP32-S3 N16R8
                                                            //  *
                                                            //  * 16 lighting outputs via 2x SN74HCT245
                                                            //  *
                                                            //  *          fH     -> Boot/config may fail if pin is pulled HIGH at reset
                                                            //  *          fL     -> Boot/config may fail if pin is pulled LOW at reset
                                                            //  *          STRAP  -> Boot/configuration strapping pin
                                                            //  *          BIL    -> Built-in LED / RGB LED
                                                            //  *          USB    -> Native USB D-/D+
                                                            //  *          UART0  -> Default UART0 TX/RX
                                                            //  *          JTAG   -> Default JTAG-capable pins
                                                            //  *          MEM    -> Flash / Octal PSRAM internal/module connections
                                                            //  *
                                                            //  *          USB-C "USB"
                                                            //  *            PC <-> ESP32-S3 native USB
                                                            //  *            uses GPIO19/20
                                                            //  *            supports native USB CDC/JTAG/device modes
                                                            //  *
                                                            //  *          USB-C "COM"
                                                            //  *            PC <-> USB-UART bridge <-> ESP32-S3 UART0
                                                            //  *            uses GPIO43/44
                                                            //  *            traditional serial flashing / serial monitor
                                                            //  *
                                                            //  *          OUT01 -> OUT16 = dedicated lighting data outputs
                                                            //  *
                                                            //  *
                                                            //  *                              ESP32-S3 N16R8
                                                            //  *
                                                            //  *                          _______________________
                                                            //  *                    3V3  |3V3                GND | GND
                                                            //  *                    3V3  |3V3              GPIO43| UART0 TX
                                                            //  *                    RST  |RST              GPIO44| UART0 RX
                                                            //  *             OUT01 GPIO4 |4                 GPIO1| spare
                                                            //  *             OUT02 GPIO5 |5                 GPIO2| spare
                                                            //  *             OUT03 GPIO6 |6                GPIO42| JTAG / spare
                                                            //  *             OUT04 GPIO7 |7                GPIO41| JTAG / spare
                                                            //  *             OUT05 GPIO15|15               GPIO40| JTAG / spare
                                                            //  *             OUT06 GPIO16|16               GPIO39| JTAG / spare
                                                            //  *             OUT07 GPIO17|17               GPIO38| spare
                                                            //  *             OUT08 GPIO18|18               GPIO37| MEM / unavailable
                                                            //  *             OUT09 GPIO8 |8                GPIO36| MEM / unavailable
                                                            //  *             OUT10 GPIO3 |3                GPIO35| MEM / unavailable
                                                            //  *          STRAP fH GPIO46|46                GPIO0| STRAP fL / BOOT
                                                            //  *             OUT11 GPIO9 |9                GPIO45| STRAP fH
                                                            //  *             OUT12 GPIO10|10               GPIO48| spare
                                                            //  *             OUT13 GPIO11|11               GPIO47| BIL RGB LED / spare
                                                            //  *             OUT14 GPIO12|12               GPIO21| spare
                                                            //  *             OUT15 GPIO13|13               GPIO20| USB D+
                                                            //  *             OUT16 GPIO14|14               GPIO19| USB D-
                                                            //  *         5V INPUT ONLY   |5V0          ^     GND | GND
                                                            //  *                    GND  |GND  |USB| |COM|   GND | GND
                                                            //  *                          _______________________
                                                            //  *
                                                            //  *
                                                            //  * Lighting output allocation
                                                            //  *
                                                            //  * SN74HCT245 #1
                                                            //  *
                                                            //  *   OUT01 -> GPIO4
                                                            //  *   OUT02 -> GPIO5
                                                            //  *   OUT03 -> GPIO6
                                                            //  *   OUT04 -> GPIO7
                                                            //  *   OUT05 -> GPIO15
                                                            //  *   OUT06 -> GPIO16
                                                            //  *   OUT07 -> GPIO17
                                                            //  *   OUT08 -> GPIO18
                                                            //  *
                                                            //  * SN74HCT245 #2
                                                            //  *
                                                            //  *   OUT09 -> GPIO8
                                                            //  *   OUT10 -> GPIO3
                                                            //  *   OUT11 -> GPIO9
                                                            //  *   OUT12 -> GPIO10
                                                            //  *   OUT13 -> GPIO11
                                                            //  *   OUT14 -> GPIO12
                                                            //  *   OUT15 -> GPIO13
                                                            //  *   OUT16 -> GPIO14
                                                            //  *
                                                            //  *
                                                            //  * Reserved / deliberately avoided
                                                            //  *
                                                            //  *   GPIO0  -> STRAP fL / BOOT
                                                            //  *   GPIO45 -> STRAP fH
                                                            //  *   GPIO46 -> STRAP fH
                                                            //  *
                                                            //  *   GPIO19, GPIO20 -> Native USB
                                                            //  *   GPIO35, GPIO36, GPIO37 -> Octal PSRAM / unavailable on N16R8
                                                            //  *   GPIO39..GPIO42 -> Leave available for JTAG/debug
                                                            //  *   GPIO43, GPIO44 -> UART0
                                                            //  *
                                                            //  * GPIO3 note
                                                            //  *
                                                            //  *   GPIO3 -> STRAP / JTAG configuration
                                                            //  *            deliberately used as OUT10
                                                            //  *            do not externally bias during reset
                                                            //  *
                                                            //  *
                                                            //  * Octal PSRAM pins exposed on this header
                                                            //  *
                                                            //  *   GPIO35 -> MEM / unavailable
                                                            //  *   GPIO36 -> MEM / unavailable
                                                            //  *   GPIO37 -> MEM / unavailable
                                                            //  *
                                                            //  *   GPIO38 -> usable
                                                            //  *   GPIO39 -> usable
                                                            //  *   GPIO40 -> usable
                                                            //  *   GPIO41 -> usable
                                                            //  *   GPIO42 -> usable
                                                            //  *
                                                            //  *
                                                            //  * Useful spare GPIO
                                                            //  *
                                                            //  *   GPIO1
                                                            //  *   GPIO2
                                                            //  *   GPIO21
                                                            //  *   GPIO38
                                                            //  *   GPIO48
                                                            //  *
                                                            //  *   GPIO39..GPIO42 -> usable, but deliberately kept free for JTAG/debug
                                                            //  *   GPIO47 -> Built-in RGB LED; usable if onboard LED is not required
                                                            //  *
                                                            //  *
                                                            //  * Power
                                                            //  *
                                                            //  *   3V3 -> 3.3 V rail
                                                            //  *   5V0 -> 5 V INPUT ONLY
                                                            //  *   GND -> Ground
                                                            //  *
                                                            //  */


                                                            // #ifdef DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8_03 // 5v protoboard
                                                            //   #ifndef DEVICENAME_CTR
                                                            //   #define DEVICENAME_CTR          "coxmas24__redboard_01"
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_FRIENDLY_CTR
                                                            //   #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
                                                            //   #endif
                                                            //   #ifndef DEVICENAME_DESCRIPTION_CTR
                                                            //   #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
                                                            //   #endif
                                                            //   #define DEVICENAME_ROOMHINT_CTR "testgroup"


                                                            //  /***********************************
                                                            //   * SECTION: Enable with one line (to make it easier to switch on and off for debugging)
                                                            //  ************************************/
                                                            //   // #define ENABLE_TEMPLATE_SECTION__SENSORS__MOTION

                                                            // //  /***********************************
                                                            // //   * SECTION: Sensor Configs
                                                            // //  ************************************/

                                                            // //   #if defined(ENABLE_TEMPLATE_SECTION__SENSORS__MOTION) || defined(ENABLE_TEMPLATE_SECTION__SENSORS__RADAR_3p18GHZ)
                                                            // //   #define USE_MODULE_SENSORS_INTERFACE
                                                            // //   #define USE_MODULE_SENSORS_PIR
                                                            // //   // #define USE_TEMPLATED_DEFAULT_MOTION_RULE_TEMPLATE_FIRST_SWITCH_IS_MOTION_SENSOR_EVENT
                                                            // //   #endif


                                                            //   /***********************************
                                                            //    * SECTION: Lighting Configs
                                                            //   ************************************/


                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BETA
                                                            //   // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

                                                            //   // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
                                                            //   // #define ENABLE_BUSCONFIG_16X_1800_200
                                                            //   // #define ENABLE_BUSCONFIG_16X_TESTING
                                                            //   // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
                                                            //   // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
                                                            //   // #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE
                                                            //   #define ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   // #define ENABLE_DEBUGFEATURE_LIGHTING__VIRTUALVIEW

                                                            //   // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

                                                            //   #ifdef ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            //   /**
                                                            //    * @brief tree physical wiring connections
                                                            //    *
                                                            //    * 16-port PCB:
                                                            //    *
                                                            //    *   OUT01 GPIO4
                                                            //    *   OUT02 GPIO5
                                                            //    *   OUT03 GPIO6
                                                            //    *   OUT04 GPIO7
                                                            //    *   OUT05 GPIO15
                                                            //    *   OUT06 GPIO16
                                                            //    *   OUT07 GPIO17
                                                            //    *   OUT08 GPIO18
                                                            //    *
                                                            //    *   OUT09 GPIO8
                                                            //    *   OUT10 GPIO3
                                                            //    *   GPIO46 UNUSED
                                                            //    *   OUT11 GPIO9
                                                            //    *   OUT12 GPIO10
                                                            //    *   OUT13 GPIO11
                                                            //    *   OUT14 GPIO12
                                                            //    *   OUT15 GPIO13
                                                            //    *   OUT16 GPIO14
                                                            //    *
                                                            //    * All 16 lighting outputs are on the left-side GPIO header block.
                                                            //    *
                                                            //    * GPIO3 is a strapping pin and is deliberately used as OUT10.
                                                            //    * Do not externally bias GPIO3 during reset.
                                                            //    *
                                                            //    * GPIO46 is deliberately skipped.
                                                            //    *
                                                            //    * Spare GPIO:
                                                            //    *   GPIO1
                                                            //    *   GPIO2
                                                            //    *   GPIO21
                                                            //    *   GPIO38
                                                            //    *   GPIO48
                                                            //    *
                                                            //    * GPIO47 is used by the onboard RGB LED.
                                                            //    * 
                                                            //    * 5V Green Pebbles 1.3A
                                                            //    * 100 LEDS / 1.3A 
                                                            //    * So lets say = 16x100 = 16*1.3 = 20.8A
                                                            //    * also add wire gauge/amount to calculator
                                                            //    */

                                                            //   #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO

                                                            //   // #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
                                                            //   #define BUSCONFIG_MAX_PINS_FOR_PARALLEL_I2S 1000
                                                            //   #define MAX_LED_MEMORY 64000*5

                                                            //   #define USE_LIGHTING_TEMPLATE
                                                            //   DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
                                                            //   R"=====(
                                                            //   {
                                                            //     "BusConfig":[
                                                            //       {
                                                            //         "n":"L1",
                                                            //         "Pin":4,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":0,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L2",
                                                            //         "Pin":5,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":250,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L3",
                                                            //         "Pin":6,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":500,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L4",
                                                            //         "Pin":7,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":750,
                                                            //         "Length":250
                                                            //       },
                                                            //       {
                                                            //         "n":"L5",
                                                            //         "Pin":15,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L6",
                                                            //         "Pin":16,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L7",
                                                            //         "Pin":17,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L8",
                                                            //         "Pin":18,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L9",
                                                            //         "Pin":8,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":1800,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L10",
                                                            //         "Pin":3,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L11",
                                                            //         "Pin":9,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2200,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L12",
                                                            //         "Pin":10,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2400,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L13",
                                                            //         "Pin":11,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2600,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L14",
                                                            //         "Pin":12,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":2800,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L15",
                                                            //         "Pin":13,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":3000,
                                                            //         "Length":200
                                                            //       },
                                                            //       {
                                                            //         "n":"L16",
                                                            //         "Pin":14,
                                                            //         "ColourOrder":"GBR",
                                                            //         "BusType":"WS2812_RGB",
                                                            //         "Start":3200,
                                                            //         "Length":200
                                                            //       }
                                                            //     ],
                                                            //     "Segments":[
                                                            //       {
                                                            //         "PixelRange":[
                                                            //           0,
                                                            //           3400
                                                            //         ],
                                                            //         "ColourPalette":"Snowy 02",
                                                            //         "Palette2":"Cold White",
                                                            //         "Effects":{
                                                            //           "Function":"Colour Waves",
                                                            //           "Intensity":200,
                                                            //           "Speed":200,
                                                            //           "Grouping":1,
                                                            //           "Decimate":1,
                                                            //           "Custom1":255,
                                                            //           "Custom2":220,
                                                            //           "RateMs":1000
                                                            //         },
                                                            //         "BrightnessRGB":100
                                                            //       }
                                                            //     ],
                                                            //     "BrightnessRGB":100
                                                            //   }
                                                            //   )=====";

                                                            //   #define USE_MODULE_TEMPLATE
                                                            //   DEFINE_PGM_CTR(MODULE_TEMPLATE)
                                                            //   "{"
                                                            //     "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
                                                            //     "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
                                                            //     "\"" D_GPIO_NUMBER "\":{"
                                                            //       #ifdef USE_MODULE_SENSORS_BUTTONS
                                                            //       "\"0\":\"" D_GPIO_KEY1_INV_CTR "\""
                                                            //       #endif
                                                            //     "},"
                                                            //     "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
                                                            //     "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
                                                            //   "}";

                                                            //   #endif // ENABLE_BUSCONFG__OUTPUTS_TESTING_FOR_S3_BUILD

                                                            // #endif // DEVICE_XMAS26__MEADOWS__FRONT_TREE_ESP32S3_N16R8



/////////////////////////////////////////////////////////////////////// xmas testers now







#ifdef DEVICE_XMAS25__MEADOWS__FRONT_TREE__ESP32_DOIT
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
  #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__COMPLETE

  // #define ENABLE_DEBUGFEATURE_LIGHTING__SPLASH_FPS
  // #define ENABLE_DEBUGFEATURE_LIGHTING__EFFECT_LOOP_TIME_SERIAL

  // #define ENABLE_BUSCONFIG_8X_TEST_OUTPUTS
  // #define ENABLE_BUSCONFIG_16X_1800_200
  // #define ENABLE_BUSCONFIG_16X_TESTING
  // #define ENABLE_BUSCONFIG_16X_BUS_EACH_A_SEGMENT
  // #define ENABLE_BUSCONFIG_16X_TEST_MANUAL_BUS_PINS
  #define ENABLE_BUSCONFG__OUTPUTS_INSTALLED_ON_TREE

  
  #
  // #define MIN_SHOW_DELAY 25
  

  #


  #define ENABLE_NEOPIXELBUS_BUSMETHODS__I2S0_PARALLEL_16_CHANNELS_MODE

  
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
        "Function":"Static",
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
        "Function":"Static",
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
        "Function":"Static",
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

  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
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
          "Function":"Static",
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
          "Function":"Static",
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





#endif