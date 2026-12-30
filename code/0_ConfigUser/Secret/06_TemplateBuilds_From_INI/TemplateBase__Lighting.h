#pragma once

/**********************************************************************************************************************
 * LIGHTING TEMPLATE BUILDS
 * Reusable hardware designs; each board has an independent device definition.
 * The PlatformIO environment supplies the device identity and firmware profile.
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * PulSar 2027 - Lighting Template Categories
 * The primary application determines the category, not the output hardware.
 * These are reusable examples, not installed development devices.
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

/**********************************************************************************************************************
 * 02 | DATA BUSES - REUSABLE CONTROLLER BOARDS
 * Independent reusable physical board designs.
 **********************************************************************************************************************/

// ESP32 Redboard 4CH; Pin and colour order from DEVICE_XMAS26__ROAMING__REDBOARD_VALIDATING_SHARED.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_REDBOARD_4CH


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


// 02 | DATA BUSES - GENERIC SERIAL PIXEL COMPILE TEMPLATES
// Choose one colour option and one bus-count option per build.
// One independent device definition per chipset; pin maps are not shared between device definitions.
// Generic serial bus row: 100 pixels, contiguous start positions, chipset-specific pins below.
#define LIGHTING_TEMPLATE__SERIAL_BUS(PIN, START) \
  "{\"Pin\":" #PIN ",\"ColourOrder\":\"" LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "\",\"BusType\":\"" LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "\",\"Start\":" #START ",\"Length\":100}"

// ESP32 DOIT: WROOM DOIT board; final GPIO5 is a boot strapping pin, avoid external bias at reset.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__RGB
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "WS2812_RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "3"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__RGBW
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "SK6812_RGBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "GRBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "4"
  #endif

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__1CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 1
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "100"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__2CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 2
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "200"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__8CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 8
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "800"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS__OPTION__16CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 16
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "1600"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16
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
  "{\"BusConfig\":["
    LIGHTING_TEMPLATE__SERIAL_BUS(4, 0)
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 2
    "," LIGHTING_TEMPLATE__SERIAL_BUS(13, 100)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 8
    "," LIGHTING_TEMPLATE__SERIAL_BUS(14, 200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(16, 300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(17, 400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(18, 500)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(19, 600)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(21, 700)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 16
    "," LIGHTING_TEMPLATE__SERIAL_BUS(22, 800)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(23, 900)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(25, 1000)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(26, 1100)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(27, 1200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(32, 1300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(33, 1400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(5, 1500)
    #endif
  "],\"Segments\":[{\"PixelRange\":[0," LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "],"
    "\"ColourType\":" LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE ",\"ColourPalette\":\"Rainbow\","
    "\"Effects\":{\"Function\":\"Gradient\",\"Speed\":127,\"Intensity\":127,\"Grouping\":1,\"RateMs\":20},"
    "\"BrightnessRGB\":100}],\"BrightnessRGB\":10}"
  ;

  #undef LIGHTING_TEMPLATE__SERIAL_BUS_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_BUS_COUNT
  #undef LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_SERIAL_PIXELS


// ESP32-C3: Two RMT TX channels; no X8/X16 output on C3.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS__OPTION__RGB
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "WS2812_RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "3"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS__OPTION__RGBW
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "SK6812_RGBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "GRBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "4"
  #endif

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS__OPTION__1CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 1
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "100"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS__OPTION__2CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 2
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "200"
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
  "{\"BusConfig\":["
    LIGHTING_TEMPLATE__SERIAL_BUS(4, 0)
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 2
    "," LIGHTING_TEMPLATE__SERIAL_BUS(5, 100)
    #endif
  "],\"Segments\":[{\"PixelRange\":[0," LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "],"
    "\"ColourType\":" LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE ",\"ColourPalette\":\"Rainbow\","
    "\"Effects\":{\"Function\":\"Gradient\",\"Speed\":127,\"Intensity\":127,\"Grouping\":1,\"RateMs\":20},"
    "\"BrightnessRGB\":100}],\"BrightnessRGB\":10}"
  ;

  #undef LIGHTING_TEMPLATE__SERIAL_BUS_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_BUS_COUNT
  #undef LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32C3_SERIAL_PIXELS


// ESP32-S3: Full-size S3 DevKitC; known Meadows parallel bus pin order, not the XIAO/Mini pinout.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__RGB
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "WS2812_RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "3"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__RGBW
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "SK6812_RGBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "GRBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "4"
  #endif

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__1CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 1
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "100"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__2CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 2
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "200"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__8CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 8
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "800"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS__OPTION__16CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 16
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "1600"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16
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
  "{\"BusConfig\":["
    LIGHTING_TEMPLATE__SERIAL_BUS(4, 0)
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 2
    "," LIGHTING_TEMPLATE__SERIAL_BUS(5, 100)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 8
    "," LIGHTING_TEMPLATE__SERIAL_BUS(6, 200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(7, 300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(15, 400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(16, 500)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(17, 600)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(18, 700)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 16
    "," LIGHTING_TEMPLATE__SERIAL_BUS(1, 800)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(2, 900)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(42, 1000)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(41, 1100)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(40, 1200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(39, 1300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(38, 1400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(47, 1500)
    #endif
  "],\"Segments\":[{\"PixelRange\":[0," LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "],"
    "\"ColourType\":" LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE ",\"ColourPalette\":\"Rainbow\","
    "\"Effects\":{\"Function\":\"Gradient\",\"Speed\":127,\"Intensity\":127,\"Grouping\":1,\"RateMs\":20},"
    "\"BrightnessRGB\":100}],\"BrightnessRGB\":10}"
  ;

  #undef LIGHTING_TEMPLATE__SERIAL_BUS_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_BUS_COUNT
  #undef LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32S3_SERIAL_PIXELS


// ESP32-S3 N16R8: Full-size N16R8 board; avoid flash/PSRAM GPIOs.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__RGB
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "WS2812_RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "RGB"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "3"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__RGBW
    #define LIGHTING_TEMPLATE__SERIAL_BUS_TYPE "SK6812_RGBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER "GRBW"
    #define LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE "4"
  #endif

  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__1CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 1
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "100"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__2CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 2
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "200"
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__8CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 8
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "800"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  #endif
  #ifdef DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS__OPTION__16CH
    #define LIGHTING_TEMPLATE__SERIAL_BUS_COUNT 16
    #define LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "1600"
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16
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
  "{\"BusConfig\":["
    LIGHTING_TEMPLATE__SERIAL_BUS(4, 0)
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 2
    "," LIGHTING_TEMPLATE__SERIAL_BUS(5, 100)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 8
    "," LIGHTING_TEMPLATE__SERIAL_BUS(6, 200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(7, 300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(15, 400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(16, 500)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(17, 600)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(18, 700)
    #endif
    #if LIGHTING_TEMPLATE__SERIAL_BUS_COUNT >= 16
    "," LIGHTING_TEMPLATE__SERIAL_BUS(1, 800)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(2, 900)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(42, 1000)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(41, 1100)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(40, 1200)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(39, 1300)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(38, 1400)
    "," LIGHTING_TEMPLATE__SERIAL_BUS(47, 1500)
    #endif
  "],\"Segments\":[{\"PixelRange\":[0," LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT "],"
    "\"ColourType\":" LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE ",\"ColourPalette\":\"Rainbow\","
    "\"Effects\":{\"Function\":\"Gradient\",\"Speed\":127,\"Intensity\":127,\"Grouping\":1,\"RateMs\":20},"
    "\"BrightnessRGB\":100}],\"BrightnessRGB\":10}"
  ;

  #undef LIGHTING_TEMPLATE__SERIAL_BUS_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_ORDER
  #undef LIGHTING_TEMPLATE__SERIAL_COLOUR_TYPE
  #undef LIGHTING_TEMPLATE__SERIAL_BUS_COUNT
  #undef LIGHTING_TEMPLATE__SERIAL_PIXEL_COUNT

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32S3_N16R8_SERIAL_PIXELS

#undef LIGHTING_TEMPLATE__SERIAL_BUS


/**********************************************************************************************************************
 * 03 | MATRIX DISPLAYS - WS2812 5050
 * Retired shelf configurations preserved as independent ESP32 DOIT examples.
 **********************************************************************************************************************/

// General 2D effects; 16x16 vertical serpentine 5050 matrix.
// Former shelf environment: tg_lgt__esp32_matrix_16x16.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_16W16H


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
      {"Pin":13,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":256}
    ],
    "MatrixConfig":[
      {"Width":16,"Height":16,"BottomStart":0,"RightStart":0,"Vertical":1,"Serpentine":1,"xOffset":0,"yOffset":0}
    ],
    "Segment0":{
      "PixelRange":[0,16,0,16],
      "ColourPalette":"Rainbow",
      "PaletteMappingValues":[10,15,20],
      "SegColour0":{"Hue":0,"Sat":0,"BrightnessRGB":100},
      "SegColour1":{"Hue":120,"Sat":0,"BrightnessRGB":100},
      "SegColour2":{"Hue":240,"Sat":100,"BrightnessRGB":100},
      "Effects":{"Function":"Squared Swirl","Speed":141,"Intensity":203,"Custom1":255,"Custom2":128,"Custom3":128,"Grouping":1,"Decimate":0,"RateMs":25},
      "BrightnessRGB":100,
      "BrightnessCCT":0
    },
    "BrightnessRGB":20,
    "BrightnessCCT":0
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_16W16H


// Vertical drip / 2D effects; bottom-start horizontal serpentine.
// Former shelf environment: tg_lgt__esp32_matrix_8w32h.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_8W32H_TALL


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
      {"Pin":32,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":256}
    ],
    "MatrixConfig":[
      {"Width":8,"Height":32,"BottomStart":1,"RightStart":0,"Vertical":0,"Serpentine":1,"xOffset":0,"yOffset":0}
    ],
    "Segment0":{
      "PixelRange":[0,8,0,32],
      "ColourType":3,
      "ColourPalette":"Orange & Teal",
      "SegColour0":{"Hue":180,"Sat":100,"BrightnessRGB":10,"BrightnessCCT":0,"CCT_TempPercentage":0},
      "SegColour1":{"Hue":25,"Sat":100,"BrightnessRGB":20,"BrightnessCCT":100,"CCT_TempPercentage":100},
      "Effects":{"Function":"Matrix","Speed":6,"Intensity":127,"Decimate":0,"Grouping":1,"RateMs":5000,"Custom1":163,"Custom2":127,"Custom3":15,"Check1":1,"Check2":0,"Check3":1},
      "BrightnessRGB":100,
      "BrightnessCCT":0
    },
    "BrightnessRGB":25,
    "BrightnessCCT":0
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_8W32H_TALL


// Digital Text Clock example; vertical serpentine.
// Former shelf environment: tg_lgt__esp32_matrix_32w8h.
#ifdef DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_32W8H_WIDE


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
      {"Pin":13,"ColourOrder":"GRB","BusType":"WS2812_RGB","Start":0,"Length":256}
    ],
    "MatrixConfig":[
      {"Width":32,"Height":8,"BottomStart":0,"RightStart":0,"Vertical":1,"Serpentine":1,"xOffset":0,"yOffset":0}
    ],
    "Segment0":{
      "PixelRange":[0,32,0,8],
      "ColourType":3,
      "ColourPalette":"IceCream Floats",
      "SegColour0":{"Hue":180,"Sat":100,"BrightnessRGB":10,"BrightnessCCT":0,"CCT_TempPercentage":0},
      "SegColour1":{"RGBWC":[0,0,0,0,0]},
      "Effects":{"Function":"Digital Text Clock","Speed":6,"Intensity":136,"Decimate":0,"Grouping":1,"RateMs":1000,"Custom1":1,"Custom2":133,"Custom3":19,"Check1":1,"Check2":0,"Check3":1},
      "BrightnessRGB":100,
      "BrightnessCCT":0
    },
    "BrightnessRGB":13,
    "BrightnessCCT":0
  }
  )=====";

#endif // DEVICE_TEMPLATE__LIGHTING__ESP32_DOIT_MATRIX_32W8H_WIDE
