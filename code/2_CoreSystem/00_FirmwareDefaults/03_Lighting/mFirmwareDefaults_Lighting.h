#ifndef _FIRMWARE_DEFAULTS__LIGHTING2_H_
#define _FIRMWARE_DEFAULTS__LIGHTING2_H_

/**
 * PulSar V1 lighting firmware policy (2027).
 *
 * INTENDED BUILD CONFIGURATION - keep the PlatformIO INI selections explicit.
 *
 *   1. Select the hardware base environment (ESP32, ESP32-S3, etc.).
 *   2. Select exactly one lighting profile for a new lighting environment.
 *      BASIC     - minimal effect pack, minimal WebUI
 *      DEFAULT   - standard effect pack, normal WebUI
 *      ADVANCED  - complete general effects, advanced WebUI, fast solar
 *   3. Add only the optional capabilities required by the device.
 *      2D, SOUND_REACTIVE, PARTICLES, SOLAR_FAST, SOLAR_ACCURATE, INSTALLATION.
 *      ADVANCED defaults to fast solar unless accurate solar is selected.
 *   4. Leave diagnostics disabled, or explicitly enable REALTIME or INSTRUMENTED.
 *      REALTIME     - low-overhead runtime performance measurements.
 *      INSTRUMENTED - detailed bench measurements; includes REALTIME.
 *      No lighting profile implicitly enables diagnostics.
 *
 * Release, Development and Debug are descriptive build categories only.
 * Do not introduce another firmware profile or build-mode abstraction for them.
 * The hardware base, lighting profile and explicit options above are sufficient.
 * A deployed device may use ADVANCED + REALTIME; a testbed may use BASIC +
 * INSTRUMENTED. Effect availability and diagnostic overhead are independent.
 *
 * WebUI and core webserver defaults follow the profile, with explicit overrides
 * when required (e.g. headless devices). Device-specific features remain explicit.
 * Introduce automatic dependencies only where technically required.
 *
 * Resolution order: profile selection -> defaults -> optional capabilities ->
 * dependency expansion -> validation. Core server policy is resolved before
 * the core defaults header expands it. No lighting defaults for unrelated firmware.
 */

// 1. Lighting profile (choose one)
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED

// 2. Optional lighting capabilities (select as required)
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__PARTICLES
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_FAST
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE
// #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__INSTALLATION

// 3. Optional diagnostics (neither by default)
// #define ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_REALTIME
// #define ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_INSTRUMENTED

#if defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED) || \
    defined(USE_MODULE_LIGHTS_ANIMATOR) || \
    defined(USE_MODULE_LIGHTS_INTERFACE) || \
    defined(USE_LIGHTING_TEMPLATE) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__PARTICLES) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_FAST) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE) || \
    defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__INSTALLATION) || \
    defined(ENABLE_FEATURE_LIGHTING__2D_MATRIX) || \
    defined(ENABLE_FEATURE_LIGHTING__EFFECTS__PARTICLE_SYSTEM) || \
    defined(ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_1D) || \
    defined(ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_2D) || \
    defined(ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION)

  // 1. Profiles are exclusive. Explicit effect-pack and WebUI selections
  // can also configure lighting without a profile.
  #if (defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC) + \
      defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT) + \
      defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED)) > 1
    #error "Select exactly one lighting firmware profile"
  #endif

  // 2. Common engine defaults. Presets/playlists/JSON remain core dependencies:
  // existing state, command and notification paths reference their members even
  // in BASIC. Removing these requirements belongs to the persistence redesign.
  #define USE_MODULE_LIGHTS_INTERFACE
  #define USE_MODULE_LIGHTS_ANIMATOR
  #define ENABLE_FEATURE_LIGHTING__CORE__EFFECT_ENGINE
  #define ENABLE_FEATURE_LIGHTING__CORE__PLAYLISTS
  #define ENABLE_FEATURE_LIGHTING__CORE__PRESETS
  #define ENABLE_FEATURE_LIGHTING__CORE__PERSISTENT_CONFIG
  #define USE_MODULE_CORE__JSON_ARDUINO
  #define ENABLE_FEATURE_LIGHTING__PRESETS__FILE_METADATA
  #define ENABLE_FEATURE_LIGHTING__PLAYLISTS__PRIMARY_JSON_COMMANDS
  #define ENABLE_FEATURE_LIGHTING__ANIMATOR__GLOBAL_LIGHT_ACCESS
  #define ENABLE_FEATURE_LIGHTING__CORE__PIXEL_DECIMATION
  #define ENABLE_FEATURE_LIGHTING__CORE__GAMMA_CORRECTION
  #define ENABLE_FEATURE_LIGHTING__GAMMA__SKIP_PULSAR_NATIVE_PALETTES
  #define ENABLE_FEATURE_LIGHTING__EFFECTS__CHRISTMAS_PRECOMPUTE_POWF
  #ifndef PHASEIN_ANIM_BRIGHTNESS_REQUIRED_AS_TRUE
    #define PHASEIN_ANIM_BRIGHTNESS_REQUIRED_AS_TRUE true
  #endif
  #define ENABLE_DEVFEATURE_LIGHTS__WEBUI_PALETTES_DETACHED_FREERTOS_TASK

  #if defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED)
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_COMPLETE
    #if !defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE)
      #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_FAST
    #endif

    // Optional specialised packs (not implicitly enabled):
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_HARDWARE_TESTING
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_EXTERNAL_MODULE_CONTROL
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SEGMENT_CLOCK
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_CHRISTMAS_CONTROLLER
    // #define ENABLE_FEATURE_LIGHTS__EFFECT_SPECIALISED__CHRISTMAS_MULTIFUNCTION_CONTROLLER_DEV
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_BORDER_WALLPAPERS
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_NOTIFICATIONS
    // #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_ICE_AND_SNOW
    // #define FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE
  #elif defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT)
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL2_FLASHING_BASIC
  #elif defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC)
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL1_MINIMAL_HOME
  #elif !defined(ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL1_MINIMAL_HOME) && \
      !defined(ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL2_FLASHING_BASIC) && \
      !defined(ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_COMPLETE)
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL2_FLASHING_BASIC
  #endif

  #ifdef ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL3_COMPLETE
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL2_FLASHING_BASIC
  #endif
  #ifdef ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL2_FLASHING_BASIC
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__GENERAL_LEVEL1_MINIMAL_HOME
  #endif

  // Diagnostics are independent of effect profiles; neither is enabled by default.
  #if defined(ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_INSTRUMENTED) && !defined(ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_REALTIME)
    #define ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_REALTIME
  #endif

  // 3. Geometry, particles and audio are independent capabilities.
  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D
    #define ENABLE_FEATURE_LIGHTING__2D_MATRIX
  #endif
  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__PARTICLES
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__PARTICLE_SYSTEM
  #endif
  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOUND_REACTIVE
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_1D
    #ifdef ENABLE_FEATURE_LIGHTING__2D_MATRIX
      #define ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_2D
    #endif
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_1D) || defined(ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_2D)
    #define ENABLE_FEATURE_LIGHTING__AUDIO__USERMOD_IMPLEMENTATION
  #endif

  // Solar providers are selected explicitly or by the ADVANCED profile.
  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_FAST
    #define USE_MODULE_SENSORS_SUN_TRACKING_FAST_ESTIMATE
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION
  #endif
  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE
    #define USE_MODULE_SENSORS_SUN_TRACKING
    #define USE_MODULE_SENSORS_SUN_TRACKING__ANGLES
    #define USE_MODULE_SENSORS_SUN_TRACKING__SOLAR_TIMES_TODAY
    #define ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION
  #endif
  #if defined(USE_MODULE_SENSORS_SUN_TRACKING_FAST_ESTIMATE) || defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__SOLAR_ACCURATE)
    #define USE_MODULE_SENSORS_INTERFACE
  #endif

  // 4. WebUI policy; explicit override wins. Direct capability configurations
  // without an explicit UI remain headless.
  #if !defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NONE) && \
      !defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__MINIMAL) && \
      !defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL) && \
      !defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED)
    #if defined(ENABLE_FEATURE_BUILD__RELEASE_TO_OTHERS_WITHOUT_NETWORKING) || defined(DISABLE_NETWORK) || \
        defined(ENABLE_FEATURE_LIGHTING__DISABLE_WEBPAGE_TO_REDUCE_MEMORY_USAGE) || defined(FIRMWARE_DEFAULT__WEBSERVER__NONE)
      #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__NONE
    #elif defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED)
      #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
    #elif defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT)
      #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL
    #elif defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC) || defined(ENABLE_FEATURE_LIGHTING__WEBUI__CORE)
      #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__MINIMAL
    #else
      #define FIRMWARE_DEFAULT__LIGHTING_WEBUI__NONE
    #endif
  #endif

  #if defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__MINIMAL) || \
      defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL) || \
      defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED)
    #define ENABLE_FEATURE_LIGHTING__WEBUI__CORE
    #define ENABLE_FEATURE_LIGHTING__WEBUI__SHOW_BUILD_DATETIME

    // Derive the core webserver choice only if no explicit choice exists.
    #if !defined(FIRMWARE_DEFAULT__WEBSERVER__NONE) && \
        !defined(FIRMWARE_DEFAULT__WEBSERVER__BASIC) && \
        !defined(FIRMWARE_DEFAULT__WEBSERVER__NORMAL) && \
        !defined(FIRMWARE_DEFAULT__WEBSERVER__ADVANCED)
      #if defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED)
        #define FIRMWARE_DEFAULT__WEBSERVER__ADVANCED
      #elif defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL)
        #define FIRMWARE_DEFAULT__WEBSERVER__NORMAL
      #else
        #define FIRMWARE_DEFAULT__WEBSERVER__BASIC
      #endif
    #endif
  #endif

  #if defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL) || defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED)
    #define ENABLE_FEATURE_LIGHTING__WEBUI__SETTINGS
    #define ENABLE_FEATURE_LIGHTING__WEBUI__XML_API
    #define ENABLE_FEATURE_LIGHTING__WEBUI__SETTINGS_LEDS
    #define ENABLE_FEATURE_LIGHTING__WEBUI__SETTINGS_SYNC
    #define ENABLE_FEATURE_LIGHTING__WEBUI__URL_QUERY_SETTINGS
  #endif
  #ifdef FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED
    #define ENABLE_FEATURE_LIGHTING__WEBUI__ADVANCED_PAGES
    #define ENABLE_FEATURE_LIGHTING__WEBUI__CONSOLE_POLLING
    #define ENABLE_FEATURE_WEBSERVER__CONSOLE_WEBSOCKET
    #define ENABLE_FEATURE_LIGHTING__WEBUI__CAPTIVE_PORTAL
    #define ENABLE_FEATURE_LIGHTING__WEBUI__SHARED_STYLES
    #define ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
  #endif
  #if defined(FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED) && defined(ENABLE_FEATURE_LIGHTING__WEBUI__CORE)
    #define ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW
  #endif

  #ifdef FIRMWARE_DEFAULT__LIGHTING_CONFIG__INSTALLATION
    #define ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  #endif

  // 5. Bus allocation policy and optional single-button demo.
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__I2S_THEN_RMT
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8
  // #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16

  #if (defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__I2S_THEN_RMT) + \
      defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S) + \
      defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO) + \
      defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8) + \
      defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16)) > 1

    #error "Only one ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__xxx may be selected"

  #endif

  #if !defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__I2S_THEN_RMT) && \
      !defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__RMT_THEN_I2S) && \
      !defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_AUTO) && \
      !defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X8) && \
      !defined(ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__PARALLEL_FORCED_X16)

    // Default bus allocation policy
    #define ENABLE_FEATURE_LIGHTING__BUS_OUTPUT_METHODS__I2S_THEN_RMT

  #endif

  #ifdef ENABLE_FEATURE_LIGHTING__SINGLE_BUTTON_DEMO_MODE

    #define USE_MODULE_SENSORS_INTERFACE

    #define USE_MODULE_SENSORS_BUTTONS

    /**
     * Intended controls may include:
     *
     * Multipress:
     *
     *   1. effect demo
     *   2. colour/pixel test
     *   3. bus identification test
     *
     * Hold:
     *
     *   power / brightness control
     */

    // #define ENABLE_FEATURE_LIGHTING__INPUT__BUTTON_CONTROLS

    // #define ENABLE_FEATURE_LIGHTING__DEMO_MODE

  #endif

  // 6. Final consistency checks. No capability enables below this point.
  #if defined(ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION) && !defined(ENABLE_FEATURE_LIGHTING__WEBUI__CORE)
    #error "Installation requires lighting WebUI"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION) && !defined(ARDUINO_ARCH_ESP32) && !defined(ESP32)
    #error "Installation requires ESP32"
  #endif
  #if (defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NONE) + \
      defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__MINIMAL) + \
      defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NORMAL) + \
      defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__ADVANCED)) != 1
    #error "Select exactly one lighting WebUI level"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__WEBUI__CORE) && \
      (defined(FIRMWARE_DEFAULT__WEBSERVER__NONE) || defined(DISABLE_NETWORK) || \
      defined(ENABLE_FEATURE_BUILD__RELEASE_TO_OTHERS_WITHOUT_NETWORKING))
    #error "Lighting WebUI conflicts with disabled networking/webserver"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__WEBUI__CORE) && defined(FIRMWARE_DEFAULT__LIGHTING_WEBUI__NONE)
    #error "Lighting WebUI NONE conflicts with explicitly enabled WebUI core"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__CORE__PRESETS) && \
      (defined(DISABLE_MODULE_CORE_FILESYSTEM) || !defined(USE_MODULE_CORE_FILESYSTEM))
    #error "Lighting presets require filesystem"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__EFFECTS__AUDIO_2D) && !defined(ENABLE_FEATURE_LIGHTING__2D_MATRIX)
    #error "2D audio effects require matrix support"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION) && \
      !defined(USE_MODULE_SENSORS_SUN_TRACKING) && !defined(USE_MODULE_SENSORS_SUN_TRACKING_FAST_ESTIMATE)
    #error "Solar effects require a solar provider"
  #endif
  #if defined(ENABLE_FEATURE_LIGHTING__EFFECTS__SPECIAL_SOLAR_POSITION) && \
      defined(USE_MODULE_SENSORS_SUN_TRACKING) && !defined(USE_MODULE_SENSORS_SUN_TRACKING_FAST_ESTIMATE) && \
      !defined(USE_MODULE_SENSORS_SUN_TRACKING__ANGLES)
    #error "Accurate solar effects require solar angles"
  #endif
#endif // Lighting configuration selected
#endif // _FIRMWARE_DEFAULTS__LIGHTING2_H_
