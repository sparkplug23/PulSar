#pragma once

/**********************************************************************************************************************
 * 08 | CHIPSETS
 * Independent chipset lighting smoke tests. Each device has its own full template.
 **********************************************************************************************************************/

// ESP32 DOIT; Single GPIO4 bus, 100 pixels.
#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32_DOIT

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "testbed__lgt__chipset__esp32_doit"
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


// ESP32-C3; Single GPIO4 bus, 100 pixels.
#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32C3

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "testbed__lgt__chipset__esp32c3"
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


// ESP32-S3; Single GPIO4 bus, 100 pixels.
#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32S3

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "testbed__lgt__chipset__esp32s3"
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


// ESP32-S3 N16R8; Single GPIO4 bus, 100 pixels.
#ifdef DEVICE_TESTBED__LGT__CHIPSET__ESP32S3_N16R8

  #ifndef DEVICENAME_CTR
    #define DEVICENAME_CTR "testbed__lgt__chipset__esp32s3_n16r8"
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
