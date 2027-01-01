#ifndef _CONFIG__FIRMWARE_GROUP__HVAC
#define _CONFIG__FIRMWARE_GROUP__HVAC

// 2027 HVAC roadmap: reusable X1, X2 and X4 heating-zone templates, separate
// from named physical devices. Retain testbed__hvac_x1 (Firmware__Testbeds.h)
// as an existing bench build pending consolidation; the purchased-board
// office__hvac1x__desk is the long-running real-heater X1 testbed. X2 and X4
// are planned template variants, not new validated builds in this change.
// The former desk four-channel power board is now an energy socket testbed,
// NOT the HVAC X4 template. Reuse common HVAC control logic across the family.

/*********************************************************************************************\
 * Developing/Testbeds: 
 *  ** Only devices that are unique with lighting
 *  ** Any second versions of these devices should be placed into other files
 *  ** This list should track the ini file
\*********************************************************************************************/

#include "2_CoreSystem/mGlobalMacros.h"
#include "2_CoreSystem/11_Languages/mLanguageDefault.h"

//--------------------------------[Enable Device]-------------------------------------

//    ;;;;;;;;;;;; ESP32 ;;;;;;;;;;;;;;;;
// #define DEVICE_TESTGROUP__HVAC__OIL_RADIATOR_01                               // original, no parallel
// #define DEVICE_MEADOWS__OFFICE__HVAC1X_DESK

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

/**
 * New heating controller, designed to work from single device to multizone system
 * For development of hvac with pzem to monitor power
 * 
 * Taken from testbeds for insitu development and openhab integration, this will remain the primary hvac dev code (unless I use a 4 LED tester)
 * Long USB will be used for always debugging
 * 
 * To include:
 *  - BME? If I could place this on the plug into the wall, it would be elevated heat sensing? with 1m cable
 *  - Optional Ds18 that can be added to oil heater
 *  - Relay output (requiring level shifter)
 *  - PZEM at 5v, via level shifter
 *  - Power with mains internal? (possible danger with sensors?) -- 
 *  - Since pzem, this needs to esp32, but good practive for house hvac
 * 
 * Use two zones, so second zone can be a remote tester
 * 
 * */
#ifdef DEVICE_HVAC_OIL_RADIATOR 
  #define DEVICENAME_CTR          "hvac_oil_radiator"
  #define DEVICENAME_FRIENDLY_CTR "HVAC Oil Radiator with Energy Sensor"
  #define DEVICENAME_ROOMHINT_CTR "Bedroom"
  #define MQTT_HOST   "192.168.1.70"

  #define ENABLE_FEATURE_WATCHDOG_TIMER
  
  

  //Add special debug method here that will count loglevel by type so "error" messages can be counted and shared every X seconds on terminal
  #
  #define ENABLE_DEBUG_MODULE_HARDWAREPINS_SUBSECTION_TEMPLATES
  #define USE_DEVFEATURE_JSON_ADD_FLOAT_AS_OWN_FUNCTION
  #define ENABLE_DEVFEATURE_LOGLEVEL_ERROR_TERMINAL_EMPHASIS   
  
  #define USE_MODULE_SENSORS_INTERFACE  
    #
  #define USE_MODULE_SENSORS_BME
  #define USE_MODULE_SENSORS_DS18X20
  #define USE_MODULE_SENSORS_REMOTE_DEVICE

  #define REMOTE_SENSOR_1_MQTT_TOPIC "bedroomsensor/status/bme/+/sensors"
  #define REMOTE_SENSOR_JSON_NAME "Bedroom"
  
  #define USE_MODULE_ENERGY_INTERFACE
  #define USE_MODULE_ENERGY_PZEM004T_V3

  #define USE_MODULE_DRIVERS_INTERFACE
  #define USE_MODULE_DRIVERS_RELAY

  #define USE_MODULE_CONTROLLER_HVAC
    
    #define HEATING_DEVICE_MAX 2

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIOC "\":{"
      #ifdef USE_MODULE_ENERGY_PZEM004T_V3
      "\"16\":\""  D_GPIO_PZEM0XX_RX_MODBUS_CTR "\"," 
      "\"17\":\""  D_GPIO_PZEM0XX_TX_CTR "\","
      #endif
      #ifdef USE_MODULE_SENSORS_BME
      "\"22\":\"" D_GPIO_I2C_SCL_CTR   "\","
      "\"23\":\"" D_GPIO_I2C_SDA_CTR   "\","
      #endif
      #ifdef USE_MODULE_SENSORS_DS18X20
      "\"19\":\"" D_GPIO_DS18X20_1_CTR     "\","
      #endif
      #ifdef USE_MODULE_DRIVERS_RELAY
      "\"21\":\"" D_GPIO_REL1_INV_CTR  "\","
      "\"2\":\""  D_GPIO_REL2_INV_CTR  "\""  // Using Builtin LED
      #endif  
    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\""
  "}";
  
  #define D_DEVICE_DRIVER_RELAY_0_NAME "DriverZone0"
  #define D_DEVICE_DRIVER_RELAY_1_NAME "DriverZone1"

  #define D_DEVICE_CONTROLLER_HVAC_ZONE0_NAME "Zone0"
  #define D_DEVICE_CONTROLLER_HVAC_ZONE1_NAME "Zone1"

  #define D_DEVICE_SENSOR_ZONE_0_NAME "BME0"
  #define D_DEVICE_SENSOR_ZONE_1_NAME REMOTE_SENSOR_JSON_NAME // tESTING REMOTE SENSOR VIA MQTT (LATER OPTIONS SHOULD INCLUDE DIRECT udp) "BME0"

  #define D_DEVICE_SENSOR_BME_0_NAME "BME0"
  #define D_DEVICE_SENSOR_BME_1_NAME "BME1"

  #define D_DEVICE_SENSOR_REMOTE_BME_BEDROOM_NAME "RemoteBedroomBME"

  #define D_DEVICE_SENSOR_DB18S20_0_NAME        "Radiator"
  #define D_DEVICE_SENSOR_DB18S20_0_ADDRESS     "[40,143,81,7,51,20,1,189]"

  #define D_DRIVER_ENERGY_0_FRIENDLY_NAME_CTR "Zone0"
  #define D_SENSOR_PZEM004T_0_FRIENDLY_NAME_CTR "Power"
  #define D_DEVICE_SENSOR_PZEM004T_0_ADDRESS "16"

  #define USE_FUNCTION_TEMPLATE
  DEFINE_PGM_CTR(FUNCTION_TEMPLATE)
  "{"
    "\"" D_DEVICENAME "\":{"
      "\"" D_MODULE__DRIVERS__RELAY__CTR "\":["
        "\"" D_DEVICE_DRIVER_RELAY_0_NAME "\","
        "\"" D_DEVICE_DRIVER_RELAY_1_NAME "\""
      "],"
      "\"" D_MODULE__SENSORS__DB18S20__CTR "\":["
        "\"" D_DEVICE_SENSOR_DB18S20_0_NAME "\""
      "],"      
      "\"" D_MODULE__SENSORS__BME__CTR "\":["
        "\"" D_DEVICE_SENSOR_BME_0_NAME "\""
      "],"
      "\"" D_MODULE_SENSORS_REMOTE_DEVICE_FRIENDLY_CTR "\":["
        "\"" D_DEVICE_SENSOR_REMOTE_BME_BEDROOM_NAME "\""
      "],"
      "\"" D_MODULE__CONTROLLER__HVAC__CTR "\":["
        "\"" D_DEVICE_CONTROLLER_HVAC_ZONE0_NAME "\","
        "\"" D_DEVICE_CONTROLLER_HVAC_ZONE1_NAME "\""
      "],"
      "\"" D_MODULE__ENERGY__PZEM004T__CTR "\":["
        "\"" D_SENSOR_PZEM004T_0_FRIENDLY_NAME_CTR "\""
      "],"
      "\"" D_MODULE__ENERGY__INTERFACE__CTR "\":["
        "\"" D_DRIVER_ENERGY_0_FRIENDLY_NAME_CTR "\""
      "],"
    "},"
    "\"" D_SENSORADDRESS "\":{"
      "\"" D_MODULE__SENSORS__DB18S20__CTR "\":{" 
        "\"" D_DEVICE_SENSOR_DB18S20_0_NAME "\":" D_DEVICE_SENSOR_DB18S20_0_ADDRESS ","
      "},"  
      "\"" D_MODULE__ENERGY__INTERFACE__CTR "\":[" 
        D_DEVICE_SENSOR_PZEM004T_0_ADDRESS ""
      "]"  
    "},"
    "\"" "HVACZone" "\":{"
      "\"" "SetSensor" "\":["
        "\"" D_DEVICE_SENSOR_ZONE_0_NAME "\","
        "\"" D_DEVICE_SENSOR_ZONE_1_NAME "\""
      "],"
      "\"" "SetOutput" "\":["
        "{"
          "\"" "ModuleID" "\":\"" D_MODULE__DRIVERS__RELAY__CTR "\","
          "\"" "DriverName" "\":\"" D_DEVICE_DRIVER_RELAY_0_NAME "\"," // Also an array to match heating/cooling
          "\"" "HVAC_Type" "\":[" "\"Heating\"" "]"
        "},"
        "{"
          "\"" "ModuleID" "\":\"" D_MODULE__DRIVERS__RELAY__CTR "\","
          "\"" "DriverName" "\":\"" D_DEVICE_DRIVER_RELAY_1_NAME "\","
          "\"" "HVAC_Type" "\":[" "\"Heating\"" "]"
        "}"
      "]"
    "},"
    "\"" D_ENERGY "\":{"
        "\"DeviceCount\":1"    
    "}"
  "}";
  
#endif

#ifdef DEVICE_TESTGROUP__HVAC__OIL_RADIATOR_01
  #define DEVICENAME_CTR          "hvac_oil_radiator"
  #define DEVICENAME_FRIENDLY_CTR "hvac_oil_radiator #1"
  #define DEVICENAME_ROOMHINT_CTR "Roaming"
  #define MQTT_HOST   "192.168.1.70"
    #define MQTT_PORT     1883
    
  /***********************************
   * SECTION: System Debug Options
  ************************************/  

 
  /***********************************
   * SECTION: Enable with one line (to make it easier to switch on and off for debugging)
  ************************************/  

  #define ENABLE_TEMPLATE_SECTION__SENSORS__BME

  #define ENABLE_TEMPLATE_SECTION__ENERGY
  #define ENABLE_TEMPLATE_SECTION__ENERGY__PZEM

 
  /***********************************
   * SECTION: Storage Configs
  ************************************/  


  /***********************************
   * SECTION: System Configs
  ************************************/     

  #define USE_TEMPLATED_DEFAULT_OTA_RECOVERY_METHODS

  #define DEVICENAMEBUFFER_NAME_BUFFER_LENGTH 800

  /***********************************
   * SECTION: Network Configs
  ************************************/    

  
  

  /***********************************
   * SECTION: Sensor Configs
  ************************************/  

  #ifdef ENABLE_TEMPLATE_SECTION__SENSORS__BME
    #define USE_MODULE_SENSORS_INTERFACE
      #define USE_DEVFEATURE_INTERNALISE_UNIFIED_SENSOR_INTERFACE_COLOUR_HEATMAP
    #define USE_MODULE_SENSORS_BME
  #endif

  #define USE_MODULE_SENSORS_DS18X20

  /***********************************
   * SECTION: Display Configs
  ************************************/  

 
  /***********************************
   * SECTION: Driver Configs
  ************************************/  
 
  #define USE_MODULE_DRIVERS_INTERFACE
  #define USE_MODULE_DRIVERS_RELAY

 
  /***********************************
   * SECTION: Lighting Configs
  ************************************/  
        
  /***********************************
   * SECTION: Energy Configs
  ************************************/  

  #ifdef ENABLE_TEMPLATE_SECTION__ENERGY
    #define USE_MODULE_ENERGY_INTERFACE
  #endif
  
  #ifdef ENABLE_TEMPLATE_SECTION__ENERGY__PZEM
    #define USE_MODULE_ENERGY_PZEM004T_V3
      #define ENABLE_DEVFEATURE_REDUCE_SUBORDINATE_MQTT_REPORTING_ENERGY // If energy_interface is primary reporting, reduce pzem to slower (debug only)
    #define MAX_ENERGY_SENSORS 1
    #define MAX_PZEM004T_DEVICES 17
    #define ENABLE_DEVFEATURE_PZEM004T__AUTOSEARCH
  #endif

  /***********************************
   * SECTION: Controller Configs
  ************************************/  

  /***********************************
   * SECTION: MQTT Template Test Loading
  ************************************/  

  /***********************************
   * SECTION: GPIO Template
  ************************************/  

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIOC "\":{" 
      #ifdef USE_MODULE_ENERGY_PZEM004T_V3
      "\"16\":\""  D_GPIO_PZEM0XX_RX_MODBUS_CTR "\"," 
      "\"17\":\""  D_GPIO_PZEM0XX_TX_CTR "\","
      #endif
      #ifdef USE_MODULE_SENSORS_BME
      "\"22\":\"" D_GPIO_I2C_SCL_CTR   "\","
      "\"23\":\"" D_GPIO_I2C_SDA_CTR   "\","
      #endif
      #ifdef USE_MODULE_SENSORS_DS18X20
      "\"19\":\"" D_GPIO_DS18X20_1_CTR     "\","
      #endif
      #ifdef USE_MODULE_DRIVERS_RELAY
      "\"21\":\"" D_GPIO_REL1_INV_CTR  "\""
      #endif  

    "},"
    "\"" D_BASE "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

  /***********************************
   * SECTION: Lighting Configs
  ************************************/    


  /***********************************
   * SECTION: TEMPLATE: Names
  ************************************/    

  #define D_DEVICE_UNIQUE_NAME "OilRadiator01"
  #define D_DEVICE_SENSOR_PZEM004T_0_ADDRESS "16"
  #define D_DEVICE_SENSOR_ZONE_0_NAME "OilRadiator01-BME0"
  #define D_DEVICE_DRIVER_RELAY_0_NAME "OilRadiator01-DriverZone0"
  
  #define D_DEVICE_SENSOR_DB18S20_0_NAME        "Radiator"
  #define D_DEVICE_SENSOR_DB18S20_0_ADDRESS     "[40,143,81,7,51,20,1,189]"


  #define USE_FUNCTION_TEMPLATE
  DEFINE_PGM_CTR(FUNCTION_TEMPLATE)
  "{"
    "\"" D_DEVICENAME "\":{"
      "\"" D_MODULE__DRIVERS__RELAY__CTR "\":["
        "\"" D_DEVICE_DRIVER_RELAY_0_NAME "\""
      "],"
      "\"" D_MODULE__SENSORS__PIR__CTR "\":["
        "\"" D_DEVICE_UNIQUE_NAME "\""
      "],"
      "\"" D_MODULE__SENSORS__SWITCHES__CTR "\":["
        "\"" D_DEVICE_UNIQUE_NAME "\""
      "],"
      "\"" D_MODULE__SENSORS__DB18S20__CTR "\":["
        "\"" D_DEVICE_SENSOR_DB18S20_0_NAME "\""
      "],"      
      "\"" D_MODULE__ENERGY__INTERFACE__CTR "\":["
        "\"" D_DEVICE_UNIQUE_NAME "\""
      "],"
      "\"" D_MODULE__SENSORS__BME__CTR "\":["
        "\"" D_DEVICE_UNIQUE_NAME "\""
      "],"
      "\"" D_MODULE__ENERGY__PZEM004T__CTR "\":["
        "\"" D_DEVICE_UNIQUE_NAME "\""
      "]"
    "},"
    "\"" D_SENSORADDRESS "\":{"
      "\"" D_MODULE__SENSORS__DB18S20__CTR "\":{" 
        "\"" D_DEVICE_SENSOR_DB18S20_0_NAME "\":" D_DEVICE_SENSOR_DB18S20_0_ADDRESS ","
      "},"  
      "\"" D_MODULE__ENERGY__INTERFACE__CTR "\":[" 
        D_DEVICE_SENSOR_PZEM004T_0_ADDRESS ""
      "]"  
    "},"
    "\"" D_ENERGY "\":{"
        "\"DeviceCount\":1"    
    "},"
    "\"" "HVACZone" "\":{"
      "\"" "SetSensor" "\":["
        "\"" D_DEVICE_SENSOR_ZONE_0_NAME "\""
      "],"
      "\"" "SetOutput" "\":["
        "{"
          "\"" "ModuleID" "\":\"" D_MODULE__DRIVERS__RELAY__CTR "\","
          "\"" "DriverName" "\":\"" D_DEVICE_DRIVER_RELAY_0_NAME "\"," // Also an array to match heating/cooling
          "\"" "HVAC_Type" "\":[" "\"Heating\"" "]"
        "}"
      "]"
    "},"    
    "\"" D_MODULE__NETWORK__MQTT__CTR "\":{"
      "\"IfChanged\":10,\"TelePeriod\":60,\"ConfigPeriod\":120,"
      "\"" D_REALTIME_SLOWDOWN "\":0"
    "},"
    "\"MQTT_Interface_Priority\":{\"" D_MODULE__ENERGY__INTERFACE__CTR "\":1}" // Each interface will have ability to reduce its subclass mqtt "ifchanged" rate
  "}";


#endif


/**
 * @brief 
 * Office HVAC1X desk - long-term self-contained HVAC testbed (2027-01-01).
 * Uses one of the purchased ESP32 + 30 A relay boards with a real heater.
 * This is the new office desk heater, used for cycling the office heat.
 * Separate from testbed__sensors_nextion2 (old upper controller board) and
 * office__4_energy_socket (old lower power board). Keep its own device identity.
 * Current implementation is relay-only; local temperature/control and button
 * toggle / 30-minute hold behaviour are future work, not yet implemented.
 * Validate heater safeguards and board wiring before unattended use.
 */
#ifdef DEVICE_MEADOWS__OFFICE__HVAC1X_DESK
#ifndef DEVICENAME_CTR
#define DEVICENAME_CTR          "office__hvac1x__desk"
#endif
#ifndef DEVICENAME_FRIENDLY_CTR
#define DEVICENAME_FRIENDLY_CTR DEVICENAME_CTR
#endif
#ifndef DEVICENAME_DESCRIPTION_CTR
#define DEVICENAME_DESCRIPTION_CTR DEVICENAME_FRIENDLY_CTR
#endif
#ifndef DEVICENAME_ROOMHINT_CTR
#define DEVICENAME_ROOMHINT_CTR "Office"
#endif
#ifndef MQTT_HOST
#define MQTT_HOST   "192.168.3.70"
#endif
   
 /***********************************
  * SECTION: Features
 ************************************/  

 #define ENABLE_TEMPLATE_SECTION__DRIVERS__RELAYS
//  #define ENABLE_TEMPLATE_SECTION__SENSORS__BUTTONS

 /***********************************
  * SECTION: Features
 ************************************/  

  /***********************************
   * SECTION: Driver Configs
  ************************************/  
        
  #ifdef ENABLE_TEMPLATE_SECTION__DRIVERS__RELAYS
   #define USE_MODULE_DRIVERS_INTERFACE
   #define USE_MODULE_DRIVERS_RELAY
  #endif

  /***********************************
   * SECTION: Sensor Configs
  ************************************/  

  #ifdef ENABLE_TEMPLATE_SECTION__SENSORS__BUTTONS
  #define USE_MODULE_SENSORS_INTERFACE
  #define USE_MODULE_SENSORS_BUTTONS   
  #endif 

  /***********************************
   * SECTION: Template Configs
  ************************************/    

  #define USE_MODULE_TEMPLATE
  DEFINE_PGM_CTR(MODULE_TEMPLATE) 
  "{"
    "\"" D_NAME         "\":\"" DEVICENAME_CTR "\","
    "\"" D_FRIENDLYNAME "\":\"" DEVICENAME_FRIENDLY_CTR "\","
    "\"" D_GPIO_NUMBER "\":{"    
      #ifdef USE_MODULE_DRIVERS_RELAY
      "\"2\":\"" D_GPIO_REL1_INV_CTR  "\","
      #endif
      #ifdef USE_MODULE_SENSORS_BUTTONS
      "\"0\":\"" D_GPIO_KEY1_INV_CTR  "\","
      #endif  
      "\"4\":\""  D_GPIO_LED1_INV_CTR "\"" 
    "},"
    "\"" D_BASE     "\":\"" D_MODULE_NAME_USERMODULE_CTR "\","
    "\"" D_ROOMHINT "\":\"" DEVICENAME_ROOMHINT_CTR "\""
  "}";

#endif





#endif // _CONFIG__FIRMWARE_GROUP__HVAC

