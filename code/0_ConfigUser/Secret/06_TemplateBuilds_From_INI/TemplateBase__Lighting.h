#pragma once

/**********************************************************************************************************************
 * LIGHTING TEMPLATE BUILDS
 * Reusable hardware designs; each board has an independent device definition.
 * The PlatformIO environment supplies the device identity and firmware profile.
 **********************************************************************************************************************/

// ESP32 Redboard 4CH; Pin and colour order from DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_REDBOARD_4CH

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "template__lgt__redboard_4ch"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #ifndef DEVICENAME_ROOMHINT_CTR
    #define DEVICENAME_ROOMHINT_CTR "Testbed"
  #endif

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
      "PixelRange":[0,800],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":10
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32_REDBOARD_4CH


// ESP32-S3 Mini 12V 4CH; Original 12V generic controller; GPIO48 forced high.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_12V_4CH

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "tg_lgt__generic12v_01"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #ifndef DEVICENAME_ROOMHINT_CTR
    #define DEVICENAME_ROOMHINT_CTR "Testbed"
  #endif

  #define ENABLE_FEATURE_LIGHTING__REALTIME_MQTT_SETPIXEL
  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #ifndef MAX_LED_MEMORY
    #define MAX_LED_MEMORY 320000
  #endif

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE)
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"
      "\"48\":\"" D_GPIO_UNUSED_FORCED_HIGH_CTR "\""
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  #define USE_LIGHTING_TEMPLATE
  DEFINE_PGM_CTR(LIGHTING_TEMPLATE)
  R"=====(
  {
    "BusConfig":[
      {"n":"L1","Pin":9,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":0,"Length":200},
      {"n":"L2","Pin":10,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":200,"Length":200},
      {"n":"L3","Pin":11,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":400,"Length":200},
      {"n":"L4","Pin":12,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":600,"Length":200}
    ],
    "Segments":[{
      "PixelRange":[0,800],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":10
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32S3_12V_4CH


// ESP32-S3 N16R8 8CH; Meadows controller left bank; parallel X8.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_8CH

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "template__lgt__s3_8ch"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #ifndef DEVICENAME_ROOMHINT_CTR
    #define DEVICENAME_ROOMHINT_CTR "Testbed"
  #endif

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #ifndef MAX_LED_MEMORY
    #define MAX_LED_MEMORY 320000
  #endif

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
      {"n":"L8","Pin":18,"ColourOrder":"RGB","BusType":"WS2812_RGB","Start":2100,"Length":300}
    ],
    "Segments":[{
      "PixelRange":[0,2400],
      "ColourPalette":"Rainbow",
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":10
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32S3_8CH


// ESP32-S3 N16R8 16CH; Meadows controller left and right banks; parallel X16.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_16CH

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "template__lgt__s3_16ch"
  #endif
  #ifndef DEVICENAME_FRIENDLY_CTR
    #define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
  #endif
  #ifndef DEVICENAME_DESCRIPTION_CTR
    #define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
  #endif
  #ifndef DEVICENAME_ROOMHINT_CTR
    #define DEVICENAME_ROOMHINT_CTR "Testbed"
  #endif

  #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16
  #define ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS
  #ifndef MAX_LED_MEMORY
    #define MAX_LED_MEMORY 320000
  #endif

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
      "Effects":{"Function":"Gradient","Speed":127,"Intensity":127,"Grouping":1,"RateMs":20},
      "BrightnessRGB":100
    }],
    "BrightnessRGB":10
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32S3_16CH
