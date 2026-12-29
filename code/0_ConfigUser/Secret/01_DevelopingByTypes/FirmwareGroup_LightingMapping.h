#pragma once

/**********************************************************************************************************************
 * 04 | PIXEL MAPPING - CONE TESTBEDS
 * Each mapping target is a separate device. Do not combine 1D and 2D selectors.
 * Physical bus pinout remains independent from each device's logical MatrixConfig.
 **********************************************************************************************************************/

#ifdef DEVICE_TESTBED__LGT__MAPPING__CONE_V_1D

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "tg_lgt__pebble_cone_v"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Vertical#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "tg_lgt__pebble_cone_v"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Vertical#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "tg_lgt__pebble_cone_h"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Horizontal#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "tg_lgt__pebble_cone_h"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Horizontal#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "cm_lgt__coneH_1D_esp32s3"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Horizontal ESP32-S3#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "cm_lgt__coneH_1D_esp32s3"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR "Cone Horizontal ESP32-S3#Office"
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #define DEVICENAME_ROOMHINT_CTR "Office"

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
