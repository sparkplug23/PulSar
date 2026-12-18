#include "1_TaskerManager/mTaskerManager.h"

mTaskerManager* mTaskerManager::instance = nullptr;



int8_t mTaskerManager::Tasker_Interface(uint16_t task)
{

  int8_t result = 0;
  JsonParserObject obj = 0;

  /****************************************************************************************************************
   * JSON Parsing
   *****************************************************************************************************************/  
  if(task == TASK_JSON_COMMAND_ID)
  { 

    #ifdef ENABLE_DEBUGFEATURE_TASKER__SPLASH_JSON_BUFFER
      Serial.printf(PSTR(D_LOG_TASKER "JSON Command Payload: %s\r\n"), data_buffer.payload.ctr);
    #endif

    // Added protection against buffer overflows
    data_buffer.payload.ctr[sizeof(data_buffer.payload.ctr) - 1] = '\0';
    if (memchr(data_buffer.payload.ctr, '\0', sizeof(data_buffer.payload.ctr)) == nullptr) {
      ALOG_ERR(PSTR("JSON payload not NUL-terminated (truncated?)"));
      return TASKER_RESULT__ERROR_ID;
    }

    // JsonParser parser(data_buffer.payload.ctr);
    // obj = parser.getRootObject();   
    // if (!obj) {
    //   ALOG_ERR(PM_DESERIALIZATION_ERROR);
    //   return TASKER_RESULT__ERROR_ID;
    // }

    ALOG_INF(PSTR("JSON PRE: len=%u payload=%s"),
    strlen(data_buffer.payload.ctr), data_buffer.payload.ctr);

    JsonParser parser(data_buffer.payload.ctr);
    obj = parser.getRootObject();

    ALOG_INF(PSTR("JSON POST: parser_valid=%u object_valid=%u keys=%u"),
      static_cast<bool>(parser), obj.isValid(), obj.size());

    if (!parser || !obj) {
      ALOG_ERR(PSTR("JSON: Parsing failed"));
      return TASKER_RESULT__ERROR_ID;
    }

    // for(auto& mod:pModule)
    // {
    //   mod->Tasker(task, obj);
    //   #ifdef ENABLE_DEBUGFEATURE_TASKER__DEVELOPMENT_TASKS
    //   mod->Tasker_DevCode(task, obj);
    //   #endif
    // }
    #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
    uint16_t advanced_metrics_module_index = 0;
    #endif

    for(auto& mod:pModule)
    {
      uint32_t start_us = micros();

      mod->Tasker(task, obj);

      #ifdef ENABLE_DEBUGFEATURE_TASKER__DEVELOPMENT_TASKS
      mod->Tasker_DevCode(task, obj);
      #endif

      uint32_t elapsed_us = micros() - start_us;

      #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
      if(metrics.IsEnabled()) metrics.Record(advanced_metrics_module_index, mod->GetModuleUniqueID(), static_cast<TASKER_FUNCTION_TYPES>(task), elapsed_us);
      #endif

      if(elapsed_us > 20000)
      {
        ALOG_ERR(PSTR("TASKER LONG JSON module=%S id=%u time=%luus"), mod->GetModuleName(), mod->GetModuleUniqueID(), elapsed_us);
      }

      #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
      advanced_metrics_module_index++;
      #endif
    }
    
    return TASKER_RESULT__SUCCESS_ID;
  } 

  /****************************************************************************************************************
   * Threaded Processing Loop
   *****************************************************************************************************************/ 

  #if defined(ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES) || defined(ENABLE_DEBUGFEATURE_TASKER__DEBUG_MEMORY_PER_MODULE)
  uint16_t debug_idx = 0;
  #endif
  #ifdef ENABLE_DEBUGFEATURE_LOGGING__RESTRICT_SERIAL_LOGS_TO_MODULE
  module_id_being_serviced = 0;
  #endif

  #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
  uint16_t advanced_metrics_module_index = 0;
  #endif


  for(auto& mod:pModule)
  {     
    DEBUG_LINE_HERE;
              
    /****************************************************************************************************************
     * Debug: Stats
     *****************************************************************************************************************/ 
    #ifdef ENABLE_ADVANCED_DEBUGGING
    #ifdef ENABLE_DEBUG_FUNCTION_NAMES
      #ifdef ENABLE_FEATURE_DEBUG_POINT_TASKER_INFO_AFTER_UPSECONDS
      if(tkr_time->uptime_seconds_nonreset>ENABLE_FEATURE_DEBUG_POINT_TASKER_INFO_AFTER_UPSECONDS)
      {
      #endif
      #ifdef ENABLE_DEBUG_SHOW_ADVANCED_LOGS_FOR_STARTUP_UPSECONDS
      if(tkr_time->uptime_seconds_nonreset<ENABLE_DEBUG_SHOW_ADVANCED_LOGS_FOR_STARTUP_UPSECONDS)
      {
      #endif
        AddLog(LOG_LEVEL_ERROR,PSTR(D_LOG_CLASSLIST "TIS %d\t%S \t%S \t%d"), mod->GetModuleUniqueID(), mod->GetModuleName(), GetTaskName(task), millis() );
      #ifdef ENABLE_FEATURE_DEBUG_POINT_TASKER_INFO_AFTER_UPSECONDS
      }
      #endif
      #ifdef ENABLE_DEBUG_SHOW_ADVANCED_LOGS_FOR_STARTUP_UPSECONDS
      }
      #endif
      #ifdef ESP8266      
      ESP.wdtFeed(); // With longer print times, to keep stable debugging we must service the watchdog
      #endif
    #endif // ENABLE_DEBUG_FUNCTION_NAMES
    #endif // ENABLE_ADVANCED_DEBUGGING    

    #if defined(DEBUG_EXECUTION_TIME) || defined(ENABLE_ADVANCED_DEBUGGING)  || defined(ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES) || defined(ENABLE_DEBUGFEATURE_TASKER_INTERFACE__LONG_LOOPS)
    uint32_t start_millis = millis();
    #endif
    
    #ifdef ENABLE_DEBUGFEATURE_LOGGING__RESTRICT_SERIAL_LOGS_TO_MODULE
    module_id_being_serviced = mod->GetModuleUniqueID();
    #endif

    
    /****************************************************************************************************************
     * Manual Debug: Testing particular modules or functions
     *****************************************************************************************************************/ 
    // if(task == TASK_JSON_COMMAND_ID)
    if(task == TASK_JSON_COMMAND_ID)
    {
      // ALOG_COM( PSTR(D_LOG_TASKER "switch_index %d}"), switch_index);
      // ALOG_COM( PSTR(D_LOG_MQTT "{\"CommandsMatched\":%d}"), data_buffer.isserviced);
      DEBUG_LINE_HERE_MILLIS
    }

    #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS_OLD
    // Record start time in microseconds
    uint32_t start_time = micros();
    #endif
    #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
    bool advanced_metrics_enabled = metrics.IsEnabled();
    uint32_t advanced_metrics_start_us = advanced_metrics_enabled ? micros() : 0;
    #endif
    
    /****************************************************************************************************************
     * Thread: Call each module with the task
     *****************************************************************************************************************/ 
    #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS_OLD
      // Check if the current task is in the list of tasks to monitor
      bool shouldMonitorAllTasks = (std::find(monitor_task.begin(), monitor_task.end(), TASKER_FUNCTION_TYPES(0)) != monitor_task.end());

      // If monitoring all tasks, or if the current task is in the monitored list
      if (shouldMonitorAllTasks || std::find(monitor_task.begin(), monitor_task.end(), static_cast<TASKER_FUNCTION_TYPES>(task)) != monitor_task.end()) {
          // Record start time in microseconds
          uint32_t start_time = micros();

          /****************************************************************************************************************
           * Thread: Call each module with the task
           *****************************************************************************************************************/ 
          mod->Tasker(task, obj);

          // Calculate elapsed time
          uint32_t elapsed_time = micros() - start_time;

          // Get the unique ID of the module
          uint16_t unique_id = mod->GetModuleUniqueID();

          // Update task metrics
          auto it = std::find_if(task_metrics.begin(), task_metrics.end(), [unique_id](const TaskMetrics& metrics) {
              return metrics.unique_id == unique_id;
          });

          if (it != task_metrics.end()) {
              // Update existing metrics
              it->total_time += elapsed_time;
              it->count++;
              it->avg_time = it->total_time / it->count;

              // Check if this task took the longest time for this tasker
              if (elapsed_time > it->max_time) {
                  it->max_time = elapsed_time;
                  it->task_id = static_cast<TASKER_FUNCTION_TYPES>(task);  // Save the task ID that took the longest
              }

              // Update min time
              it->min_time = std::min(it->min_time, elapsed_time);

          } else {
              // Add new entry for this tasker
              TaskMetrics new_metrics;
              new_metrics.task_id = static_cast<TASKER_FUNCTION_TYPES>(task);
              new_metrics.unique_id = unique_id;
              new_metrics.max_time = elapsed_time;
              new_metrics.min_time = elapsed_time;
              new_metrics.total_time = elapsed_time;
              new_metrics.count = 1;
              new_metrics.avg_time = elapsed_time;
              task_metrics.push_back(new_metrics);
          }
      } else {
          // If the task is not being monitored, just run it
          result = mod->Tasker(task, obj);
      }
  #else
      // If metrics are disabled, just run the task
    DEBUG_LINE_HERE;

    /***DEBUGGING::  Uncomment to HIGHLIGHT a TASK */
    // if (task == TASK_PRE_INIT || task == TASK_INIT) {
    //   ALOG_ERR(PSTR("TASK_PRE_INIT or TASK_INIT called %S %s"), GetTaskName(task), mod->GetModuleName());
    // }
    /***DEBUGGING::  Uncomment to block a TASK */
    // if (task == TASK_SETTINGS_DEFAULT || task == TASK_SETTINGS_OVERWRITE_SAVED_TO_DEFAULT) {
    //   ALOG_ERR(PSTR("TASK_SETTINGS_DEFAULT or TASK_SETTINGS_OVERWRITE_SAVED_TO_DEFAULT called"));
    //   return 0;
    // }
    /***DEBUGGING::  Uncomment to block a MODULE */
    // if (
    //   (mod->GetModuleUniqueID() == D_UNIQUE_MODULE_LIGHTS_INTERFACE_ID) || 
    //   (mod->GetModuleUniqueID() == D_UNIQUE_MODULE_LIGHTS_ANIMATOR_ID) || 
    //   // (mod->GetModuleUniqueID() == D_UNIQUE_MODULE_NETWORK_MQTT_ID) || 
    //   (mod->GetModuleUniqueID() == D_UNIQUE_MODULE_NETWORK_WIFI_ID)
    // ){
    //   ALOG_DBM(PSTR("mod->GetModuleUniqueID() %d BLOCKED"), mod->GetModuleUniqueID());
    //   #if defined(ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES) || defined(ENABLE_DEBUGFEATURE_TASKER__DEBUG_MEMORY_PER_MODULE)
    //   debug_idx++;
    //   #endif
    //   continue;
    // }


    

    result = mod->Tasker(task, obj);

    /***
     * In the future if we get stuck, remember missing return from task required with platest platform/board
     */
    DEBUG_LINE_HERE4;
    #ifdef ENABLE_DEBUGFEATURE_TASKER__DEVELOPMENT_TASKS
    result = mod->Tasker_DevCode(task, obj);
    #endif
  #endif


#ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
if(advanced_metrics_enabled) metrics.Record(advanced_metrics_module_index, mod->GetModuleUniqueID(), static_cast<TASKER_FUNCTION_TYPES>(task), micros() - advanced_metrics_start_us);
#endif


    /****************************************************************************************************************
     * Debug: Stats
     *****************************************************************************************************************/ 
    #if defined(DEBUG_EXECUTION_TIME)  || defined(ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES)
    uint32_t end_millis = millis(); // Remember start millis
    uint32_t this_millis = end_millis - start_millis; // Get this execution time 
    debug_module_time[debug_idx].last_loop_time = this_millis;
    debug_module_time[debug_idx].avg_time += this_millis;
    debug_module_time[debug_idx].avg_time /= 2;
    if(this_millis > debug_module_time[debug_idx].max_time)
    {
      debug_module_time[debug_idx].max_time = this_millis; // Save Max
      debug_module_time[debug_idx].max_function_id = task;
    }
    #endif 
    
    #ifdef ENABLE_ADVANCED_DEBUGGING
    AddLog(LOG_LEVEL_DEV_TEST,PSTR(D_LOG_CLASSLIST "TIE_%d FUNC time %dms"), millis(), millis()-start_millis);
    #if defined(ENABLE_DEBUG_FEATURE__TASKER_INTERFACE_SPLASH_LONG_LOOPS_WITH_MS)
      if(this_millis > ENABLE_DEBUG_FEATURE__TASKER_INTERFACE_SPLASH_LONG_LOOPS_WITH_MS){
        AddLog(LOG_LEVEL_DEV_TEST,PSTR(D_LOG_CLASSLIST "TASKER %d ms %S %S"), millis()-start_millis, GetTaskName(task), mod->GetModuleName());
      }
    #endif // ENABLE_DEBUG_FEATURE__TASKER_INTERFACE_SPLASH_LONG_LOOPS_WITH_MS
    #endif // ENABLE_ADVANCED_DEBUGGING

    #ifdef ENABLE_DEBUGFEATURE_TASKER_INTERFACE__LONG_LOOPS
    uint32_t long_end_millis = millis() - start_millis;
    if(long_end_millis > ENABLE_DEBUGFEATURE_TASKER_INTERFACE__LONG_LOOPS)
    {
      #ifdef ENABLE_DEBUG_FUNCTION_NAMES
      ALOG_WRN(PSTR(D_LOG_CLASSLIST "LONG: %d-%S %d-%S %d"), debug_idx, mod->GetModuleName(), task,GetTaskName(task), long_end_millis);
      #else // without task name ENABLE_DEBUG_FUNCTION_NAMES
      ALOG_WRN(PSTR(D_LOG_CLASSLIST "LONG: %S %d %d"),    mod->GetModuleName(), task,                   long_end_millis);
      #endif
    }
    #endif

    DEBUG_LINE_HERE;

      
    #if defined(ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES) || defined(ENABLE_DEBUGFEATURE_TASKER__DEBUG_MEMORY_PER_MODULE)
    debug_idx++;
    #endif
    #ifdef ENABLE_DEBUGFEATURE_TASKERMANAGER__ADVANCED_METRICS
    advanced_metrics_module_index++;
    #endif
 
  } // end for


  /****************************************************************************************************************
   * Debug: Boot progress
   *****************************************************************************************************************/ 
  #ifdef ENABLE_DEVFEATURE_SHOW_BOOT_PROGRESS_ON_SERIAL
  if(!tkr_set->flag_boot_complete){
    char buffer_taskname[50];
    if(task != last_function){
      uint8_t boot_percentage = map(task,0,TASK_ON_BOOT_COMPLETE,0,100);
      //5% = 1 bar, 20 bars total [B                   ]
      //if(tkr_set->Settings.logging.serial_level >= LOG_LEVEL_INFO){
      #ifndef DISABLE_SERIAL_LOGGING
      DEBUG_PRINTF("[");
      for(uint8_t percent=0;percent<100;percent+=5){  
        if(percent<boot_percentage){ Serial.print((char)219); }else{ DEBUG_PRINTF(" "); }
      }      
      #ifdef ENABLE_DEBUG_FUNCTION_NAMES
      DEBUG_PRINTF("] %03d %s\n\r",boot_percentage, GetTaskName(task, buffer_taskname));
      #else
      DEBUG_PRINTF("] %03d\n\r",boot_percentage);
      #endif // ENABLE_DEBUG_FUNCTION_NAMES
      #endif
      //}
      last_function = task;
    }
  }
  #endif // ENABLE_DEVFEATURE_SHOW_BOOT_PROGRESS_ON_SERIAL


  if(task == TASK_ON_BOOT_COMPLETE){ tkr_set->runtime.flag_boot_complete = true; }
  
  #ifdef ENABLE_ADVANCED_DEBUGGING
    AddLog(LOG_LEVEL_DEV_TEST,PSTR(D_LOG_CLASSLIST D_FUNCTION_TASKER_INTERFACE " FINISHED"));
  #endif

  return result;

}


void mTaskerManager::JSONCommand_Run(char* json)
{

  #ifdef USE_LIGHTING_TEMPLATE
  
    data_buffer.ClearDeep();

    sprintf(data_buffer.payload.ctr, "%s", json);
    data_buffer.payload.length_used = strlen(data_buffer.payload.ctr);
    data_buffer.payload.ctr[data_buffer.payload.length_used] = '\0'; // to avoid need to memset everything

    ALOG_HGL(PSTR("Template Json Size %d/%d %d%%"), sizeof(LIGHTING_TEMPLATE), data_buffer.payload.length_used, (sizeof(LIGHTING_TEMPLATE)*100)/DATA_BUFFER_PAYLOAD_MAX_LENGTH);

    Tasker_Interface(TASK_JSON_COMMAND_ID);

  #endif // USE_LIGHTING_TEMPLATE

}


void mTaskerManager::addTasker(mTaskerInterface* mod)
{
  pModule.push_back(mod);
  // Serial.printf("AddTasker[%d]\t%S \tuid %d\n\r", pModule.size(), mod->GetModuleName(), mod->GetModuleUniqueID());

  assert(heap_caps_check_integrity_all(true));  // will abort on corrupt heap
}


void mTaskerManager::Instance_Init()
{
    
  /**
   * @brief Core Modules
   **/
  #ifdef USE_MODULE_CORE_SETTINGS
  addTasker(new mSettings());
  #endif 
  #ifdef USE_MODULE_CORE_FILESYSTEM
  addTasker(new mFileSystem());
  #endif
  #ifdef USE_MODULE_CORE__JSON_TEMPLATE
  addTasker(new mJsonTemplate());
  #endif
  #ifdef USE_MODULE_CORE_HARDWAREPINS
  addTasker(new mPins());
  #endif 
  #ifdef USE_MODULE_CORE_SUPPORT
  addTasker(new mSupport());
  #endif 
  #ifdef USE_MODULE_CORE_TIME
  addTasker(new mTime());
  #endif 
  #ifdef USE_MODULE_CORE_LOGGING
  addTasker(new mLogging());
  #endif 
  #ifdef USE_MODULE_CORE_TELEMETRY
  addTasker(new mTelemetry());
  #endif 
  #ifdef USE_MODULE_CORE__CRASH_RECORDER
  addTasker(new CrashRecorder());
  #endif 
  #ifdef USE_MODULE_CORE_EVENTS
  addTasker(new mEvent());
  #endif
  #ifdef USE_MODULE_CORE_RULES
  addTasker(new mRuleEngine());
  #endif
  #ifdef USE_MODULE_CORE_UPDATES
  addTasker(new mUpdates());
  #endif
  #ifdef USE_MODULE_CORE__SERIAL
  addTasker(new mSerial());
  #endif
  #ifdef USE_MODULE_CORE_I2C
  addTasker(new mI2C());
  #endif
  #ifdef USE_MODULE_CORE_SPI
  addTasker(new mSPI());
  #endif
  #ifdef USE_MODULE_CORE_PWM
  addTasker(new mPWM());
  #endif
  #if defined(USE_MODULE_CORE_PINVIEWER) && defined(USE_MODULE_NETWORK_WEBSERVER)
  addTasker(new mPinViewer());
  #endif 
  #ifdef USE_MODULE_CORE_DEVELOPMENT_DEBUGGING
  addTasker(new mDevelopmentDebugging());
  #endif 
  DEBUG_LINE_HERE
  /**
   * @brief Network
   **/
  #ifdef USE_MODULE_NETWORK_INTERFACE
  addTasker(new mInterfaceNetwork());
  #endif 
  #ifdef USE_MODULE_NETWORK_WIFI
  addTasker(new mWiFi());
  #endif 
  #ifdef USE_MODULE_NETWORK_ETHERNET
  addTasker(new mEthernet());
  #endif 
  #ifdef USE_MODULE_NETWORK_CELLULAR
  addTasker(new mCellular());
  #endif
  #ifdef USE_MODULE_NETWORK_MQTT
  addTasker(new mMQTTManager());
  #endif 
  #ifdef USE_MODULE_NETWORK_WEBSERVER
  addTasker(new mWebServer());
  #endif
  /**
   * @brief Drivers
   **/
  #ifdef USE_MODULE_DRIVERS_INTERFACE
  addTasker(new mDriverInterface());
  #endif
  #ifdef USE_MODULE_DRIVERS_LEDS
  addTasker(new mLEDs());
  #endif
  #ifdef USE_MODULE_DRIVERS_RELAY
  addTasker(new mRelays());
  #endif
  #ifdef USE_MODULE_DRIVERS_SDCARD
  addTasker(new mSDCard());
  #endif
  #ifdef USE_MODULE_DRIVERS_IRTRANSCEIVER
  addTasker(new mIRtransceiver());
  #endif
  #ifdef USE_MODULE_DRIVERS_IRREMOTE
  addTasker(new mIRRemote());
  #endif
  #ifdef USE_MODULE_DRIVERS_RF433_CODES
  addTasker(new mRF433Codes());
  #endif
  #ifdef USE_MODULE_DRIVERS_HBRIDGE
  addTasker(new mHBridge());
  #endif
  #ifdef USE_MODULE_DRIVERS_SHELLY_DIMMER
  addTasker(new mShellyDimmer());
  #endif
  #ifdef USE_MODULE__DRIVERS_BUZZER_BASIC
  addTasker(new mBuzzerBasic());
  #endif
  #ifdef USE_MODULE__DRIVERS_BUZZER_TONES
  addTasker(new mBuzzerTones());
  #endif
  #ifdef USE_MODULE_DRIVERS__CAMERA
  addTasker(new mCamera());
  #endif
  #ifdef USE_MODULE_DRIVERS_MODEM_7000G
  addTasker(new mSIM7000G());
  #endif
  #ifdef USE_MODULE_DRIVERS_MODEM_800L
  addTasker(new mSIM800L());
  #endif
  #ifdef USE_MODULE__DRIVERS_MAVLINK_DECODER
  addTasker(new mMAVLink_Decoder());
  #endif
  #ifdef USE_MODULE__DRIVERS_MAVLINK_TELEMETRY_WIFI
  addTasker(new mMAVLink_Telemetry_WiFi());
  #endif
  #ifdef USE_MODULE__DRIVERS_MAVLINK_TELEMETRY_CELLULAR
  addTasker(new mMAVLink_Telemetry_Cellular());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Sensors
   **/
  #ifdef USE_MODULE_SENSORS_INTERFACE
  addTasker(new mSensorsInterface());
  #endif
  #ifdef USE_MODULE_SENSORS_SWITCHES
  addTasker(new mSwitches());
  #endif
  #ifdef USE_MODULE_SENSORS_BUTTONS
  addTasker(new mButtons());
  #endif
  #ifdef USE_MODULE_SENSORS_BME
  addTasker(new mBME());
  #endif
  #ifdef USE_MODULE_SENSORS_DHT
  addTasker(new mSensorsDHT());
  #endif
  #ifdef USE_MODULE_SENSORS_BH1750
  addTasker(new mBH1750());
  #endif
  #ifdef USE_MODULE_SENSORS_PIR
  addTasker(new mPIR());
  #endif
  #ifdef USE_MODULE_SENSORS_DOOR
  addTasker(new mDoorSensor());
  #endif
  #ifdef USE_MODULE_SENSORS_L3G
  addTasker(new mSensorsL3G());
  #endif
  #ifdef USE_MODULE_SENSORS_LDR_BASIC
  addTasker(new mLDRBasic());
  #endif
  #ifdef USE_MODULE_SENSORS_LSM303D
  addTasker(new mSensorsLSM303D());
  #endif
  #ifdef USE_MODULE_SENSORS_MOISTURE
  addTasker(new mMoistureSensor());
  #endif
  #ifdef USE_MODULE_SENSORS_SR04
  addTasker(new mSR04());
  #endif
  #ifdef USE_MODULE_SENSORS_MPU9250
  addTasker(new mSensorsMPU9250());
  #endif
  #ifdef USE_MODULE_SENSORS_PULSE_COUNTER
  addTasker(new mPulseCounter());
  #endif
  #ifdef USE_MODULE_SENSORS_REMOTE_DEVICE
  addTasker(new mRemoteDevice());
  #endif
  #ifdef USE_MODULE_SENSORS_ROTARY_ENCODER
  addTasker(new mRotaryEncoder());
  #endif
  #ifdef USE_MODULE_SENSORS_SUN_TRACKING
  addTasker(new mSunTracking());
  #endif
  #ifdef USE_MODULE_SENSORS_SUN_TRACKING_FAST_ESTIMATE
  addTasker(new mSunTracking_FastEstimate());
  #endif
  #ifdef USE_MODULE_SENSORS__TOF_VL53L0X
  addTasker(new mTOF_VL53L0X());
  #endif
  #ifdef USE_MODULE_SENSORS__TOF_VL53L1X
  addTasker(new mTOF_VL53L1X());
  #endif
  #ifdef USE_MODULE_SENSORS__RADAR_HLK_LD2410
  addTasker(new mHLK_LD2410());
  #endif
  #ifdef USE_MODULE_SENSORS_ADC_INTERNAL
  addTasker(new mADCInternal());
  #endif
  #ifdef USE_MODULE_SENSORS_ADC_INTERNAL_ESP32
  addTasker(new mADCInternal());
  #endif
  #ifdef USE_MODULE_SENSORS_DS18X20
  addTasker(new mDB18x20());
  #endif
  #ifdef USE_MODULE_SENSORS_GPS_SERIAL
  addTasker(new mGPS_Serial());
  #endif
  #ifdef USE_MODULE_SENSORS_ESP32_TEMPERATURE
  addTasker(new mESP32Temperature());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Lights
   **/
  #ifdef USE_MODULE_LIGHTS_INTERFACE
  addTasker(new mInterfaceLight());
  #endif
  #ifdef USE_MODULE_LIGHTS_ANIMATOR
  addTasker(new mAnimatorLight());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Energy
   **/
  #ifdef USE_MODULE_ENERGY_INTERFACE
  addTasker(new mEnergyInterface());
  #endif
  #ifdef USE_MODULE_ENERGY_PZEM004T_V3
  addTasker(new mEnergyPZEM004T());
  #endif
  #ifdef USE_MODULE_ENERGY_ADE7953
  addTasker(new mEnergyADE7953());
  #endif
  #ifdef USE_MODULE_ENERGY_INA219
  addTasker(new mEnergyINA219());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Displays
   **/
  #ifdef USE_MODULE_DISPLAYS_INTERFACE
  addTasker(new mDisplaysInterface());
  #endif
  #ifdef USE_MODULE_DISPLAYS_NEXTION
  addTasker(new mNextion());
  #endif
  #ifdef USE_MODULE_DISPLAYS_OLED_SSD1306
  addTasker(new mOLED_SSD1306());
  #endif
  #ifdef USE_MODULE_DISPLAYS_OLED_SH1106
  addTasker(new mOLED_SH1106());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Controller Generic
   **/
  #ifdef USE_MODULE_CONTROLLER_SONOFF_IFAN
  addTasker(new mSonoffIFan());
  #endif
  #ifdef USE_MODULE_CONTROLLER_FAN
  addTasker(new mFan());
  #endif
  DEBUG_LINE_HERE
  // 3d printer encoder here
  #ifdef USE_MODULE_CONTROLLER_TANKVOLUME
  addTasker(new mTankVolume());
  #endif
  #ifdef USE_MODULE_CONTROLLER_BUCKET_WATER_LEVEL
  addTasker(new mBucketWaterLevel());
  #endif
  #ifdef USE_MODULE_CONTROLLER_DOORCHIME
  addTasker(new mDoorBell());
  #endif
  #ifdef USE_MODULE_CONTROLLER_GPS_SD_LOGGER
  addTasker(new mGPS_SD_Logger());
  #endif
  #ifdef USE_MODULE_CONTROLLER_SDCARDLOGGER
  addTasker(new mDoorBell());
  #endif
  #ifdef USE_MODULE_CONTROLLER_HVAC
  addTasker(new mHVAC());
  #endif
  #ifdef USE_MODULE_CONTROLLER_HVAC_REMOTE
  addTasker(new mHVAC_Remote());
  #endif
  #ifdef USE_MODULE_CONTROLLERS__SENSOR_COLOUR_BAR
  addTasker(new mSensorColourBar());
  #endif
  #ifdef USE_MODULE_CONTROLLERS__RELAY_STATE_LEDSTRIP
  addTasker(new mRelayStateLEDStrip());
  #endif
  #ifdef USE_MODULE_CONTROLLER__ENERGY_OLED
  addTasker(new mEnergyOnOLED());
  #endif
  DEBUG_LINE_HERE
  /**
   * @brief Controller Custom
   **/  
  #ifdef USE_MODULE_CONTROLLER_RADIATORFAN
  addTasker(new mRadiatorFan());
  #endif
  #ifdef USE_MODULE_CONTROLLER_IMMERSION_TANK_COLOUR
  addTasker(new mImmersionTankColour());
  #endif
  #ifdef USE_MODULE_CONTROLLER_FURNACE_SENSOR
  addTasker(new mFurnaceSensor());
  #endif
  #ifdef USE_MODULE_CONTROLLER__LOUVOLITE_HUB
  addTasker(new mLouvoliteHub());
  #endif
  #ifdef USE_MODULE_CONTROLLER__LOUVOLITE_HUB_V2
  addTasker(new mLouvoliteHub());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__SIDEDOOR_LIGHTS
  addTasker(new mSideDoorLight());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__IMMERSION_PANEL
  addTasker(new mImmersionPanel());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__PORTABLE_TEMPSENSOR_OLED
  addTasker(new mTempSensorOLEDBath());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__CELLULAR_BLACK_BOX
  addTasker(new mCellularBlackBox());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__CELLULAR_MAVLINK_BLACK_BOX_OLED
  addTasker(new mMAVLink_Decoder_OLED());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__ENERGY_OLED
  addTasker(new mEnergyOLED());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__3DPRINTER_ENCLOSURE
  addTasker(new mPrinter3D());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__TREADMILL_LOGGER
  addTasker(new mTreadmillLogger());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__SERVER_RESET_RELAYS
  addTasker(new mServerResetRelays());
  #endif
  #ifdef USE_MODULE_CONTROLLER_SDLOGGER_IMU_RADIATIONPATTERN
  addTasker(new mSDLoggerIMURadiationPattern());
  #endif
  #ifdef USE_MODULE_CONTROLLER_SERIAL_POSITIONAL_LOGGER
  addTasker(new mSerialPositionalLogger());
  #endif
  #ifdef USE_MODULE_CONTROLLER_SERIAL_CALIBRATION_PIC32_LOGGER
  addTasker(new mSerialCalibrationMeasurmentLogger());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__DESK_SENSORS_ON_OLED
  addTasker(new mDeskSensorsOnOLED());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__LIGHTNEO_MOTION_ALERTS
  addTasker(new mLightNeo_MotionAlerts());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__LIGHTNEO_RADAR_DISTANCE
  addTasker(new mLightNeo_RadarDistance());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__MAVLINK_FLYING_LEDS
  addTasker(new mMavlinkFlyingLEDS());
  #endif
  #ifdef USE_MODULE_CONTROLLER_CUSTOM__OLED_NITC_AMBIENT
  addTasker(new mCustom());
  #endif
  #ifdef USE_MODULE_CONTROLLER_USERMOD_01
  addTasker(new mUserMod_01());
  #endif
  DEBUG_LINE_HERE

  // Serial.printf(D_LOG_CLASSLIST "Loaded %d Modules\n\r",  pModule.size() );

  #ifdef ENABLE_FEATURE_DEBUG_TASKER_INTERFACE_LOOP_TIMES
  // Causing hang up and crash on ESP32 May2025
  debug_module_time.resize(pModule.size());
  #endif
  DEBUG_LINE_HERE

  assert(heap_caps_check_integrity_all(true));  // optional final check

};


const char* mTaskerManager::GetTaskName(uint16_t task)
{
  
  switch(task){
    default:                                          return GetTaskName_Full(task);
    /**
     * Common tasks to keep in normal builds (e.g. button input events) 
     **/
    case TASK_EVENT_INPUT_STATE_CHANGED_ID:           return PM_TASK_EVENT_INPUT_STATE_CHANGED_CTR;
  }

}


#ifdef ENABLE_DEBUG_FUNCTION_NAMES
const char* mTaskerManager::GetTaskName_Full(uint16_t task)
{
  
  switch(task){
    default:
                                                      Serial.printf(PSTR("GetTaskName_Full: Unknown task ID %d\n\r"), task);
                                                      return PM_UNDEFINED;
    case TASK_POINTER_INIT:                           return PM_TASK_POINTER_INIT_CTR;
    case TASK_TEMPLATES__LOAD_MODULE:                 return PM_TASK_TEMPLATE_LOAD_CTR;
    case TASK_PRE_INIT:                               return PM_TASK_PRE_INIT_CTR;
    case TASK_INIT:                                   return PM_TASK_INIT_CTR;
    // case TASK_CONFIGURE_MODULES_FOR_DEVICE:           return PM_TASK_CONFIGURE_MODULES_FOR_DEVICE_CTR;
    case TASK_LOOP:                                   return PM_TASK_LOOP_CTR;
    case TASK_EVERY_50_MSECOND:                       return PM_TASK_EVERY_50_MSECOND_CTR;
    case TASK_EVERY_100_MSECOND:                      return PM_TASK_EVERY_100_MSECOND_CTR;
    case TASK_EVERY_250_MSECOND:                      return PM_TASK_EVERY_250_MSECOND_CTR;
    case TASK_EVERY_SECOND:                           return PM_TASK_EVERY_SECOND_CTR;
    case TASK_EVERY_MINUTE:                           return PM_TASK_EVERY_MINUTE_CTR; 
    case TASK_EVERY_HOUR:                             return PM_TASK_EVERY_HOUR_CTR; 
    case TASK_EVERY_MIDNIGHT:                         return PM_TASK_EVERY_MIDNIGHT_CTR;
    case TASK_EVERY_MIDDAY:                           return PM_TASK_EVERY_MIDDAY_CTR;
    case TASK_ON_BOOT_SUCCESSFUL:                     return PM_TASK_ON_SUCCESSFUL_BOOT_CTR;
    case TASK_UPTIME_10_SECONDS:                      return PM_TASK_UPTIME_10_SECONDS_CTR;
    case TASK_UPTIME_1_MINUTES:                       return PM_TASK_UPTIME_1_MINUTES_CTR;
    case TASK_UPTIME_10_MINUTES:                      return PM_TASK_UPTIME_10_MINUTES_CTR;
    case TASK_UPTIME_60_MINUTES:                      return PM_TASK_UPTIME_60_MINUTES_CTR;
    case TASK_JSON_APPEND:                            return PM_TASK_JSON_APPEND_CTR;
    // case TASK_SAVE_BEFORE_RESTART:                    return PM_TASK_SAVE_BEFORE_RESTART_CTR;
    case TASK_SETTINGS_DEFAULT:                       return PM_TASK_SETTINGS_DEFAULT_CTR;
    case TASK_SETTINGS_OVERWRITE_SAVED_TO_DEFAULT:    return PM_TASK_SETTINGS_OVERWRITE_SAVED_TO_DEFAULT_CTR;
    case TASK_INIT_LOAD_MODULE_CONFIG_FROM_FILESYSTEM:       return PM_TASK_INIT_LOAD_MODULE_CONFIG_FROM_FILESYSTEM_CTR;
    case TASK_SETTINGS_SAVE_VALUES_FROM_MODULE:       return PM_TASK_SETTINGS_SAVE_VALUES_FROM_MODULE_CTR;
    case YTASK_INIT:                   return PM_YTASK_INIT_CTR;
    case YTASK_LOOP:                   return PM_YTASK_LOOP_CTR;
    // case TASK_COMMAND:                                return PM_TASK_COMMAND_CTR;
    // case TASK_COMMAND_SENSOR:                         return PM_TASK_COMMAND_SENSOR_CTR;
    // case TASK_COMMAND_DRIVER:                         return PM_TASK_COMMAND_DRIVER_CTR;
    // case TASK_JSON_COMMAND:                           return PM_TASK_JSON_COMMAND_CTR;
    // case TASK_JSON_COMMAND_OBJECT:                    return PM_TASK_JSON_COMMAND_OBJECT_CTR;
    case TASK_NETWORK_CONNECTED__WIFI:                         return PM_TASK_NETWORK_CONNECTED__WIFI_CTR;
    case TASK_NETWORK_LOST__WIFI:                      return PM_TASK_NETWORK_LOST__WIFI_CTR;
    case TASK_MQTT_SUBSCRIBE:                         return PM_TASK_MQTT_SUBSCRIBE_CTR;
    // case TASK_MQTT_INIT:                              return PM_TASK_MQTT_INIT_CTR;
    case TASK_MQTT_CONNECTED:                         return PM_TASK_MQTT_CONNECTED_CTR;
    case TASK_MQTT_DISCONNECTED:                      return PM_TASK_MQTT_DISCONNECTED_CTR;
    case TASK_MQTT_COMMAND:                           return PM_TASK_MQTT_COMMAND_CTR;
    case TASK_TELEMETRY__SENDER_MQTT:                            return PM_TASK_TELEMETRY__SENDER_MQTT_CTR;
    case TASK_TELEMETRY_HANDLERS_INIT:                     return PM_TASK_MQTT_HANDLERS_INIT_CTR;
    case TASK_TELEMETRY_SET_DEFAULT_TRANSMIT_PERIOD:       return PM_TASK_MQTT_HANDLERS_REFRESH_TELEPERIOD_CTR;
    case TASK_SET_POWER:                              return PM_TASK_SET_POWER_CTR;
    case TASK_SET_DEVICE_POWER:                       return PM_TASK_SET_DEVICE_POWER_CTR;
    case TASK_SHOW_SENSOR:                            return PM_TASK_SHOW_SENSOR_CTR;
    case TASK_RULES_PROCESS:                          return PM_TASK_RULES_PROCESS_CTR;
    case TASK_SERIAL:                                 return PM_TASK_SERIAL_CTR;
    case TASK_FREE_MEM:                               return PM_TASK_FREE_MEM_CTR;
    case TASK_BUTTON_PRESSED:                         return PM_TASK_BUTTON_PRESSED_CTR;
    case TASK_ENERGY_RESET:                           return PM_TASK_ENERGY_RESET_CTR;
    case TASK_SENSOR_UPDATED:                         return PM_TASK_SENSOR_UPDATED_CTR;
    case TASK_STATUS_MESSAGE_APPEND:                  return PM_TASK_STATUS_MESSAGE_APPEND_CTR;
    case TASK_JSON_HARDWARE_APPEND:                   return PM_TASK_JSON_HARDWARE_APPEND_CTR;
    case TASK_SET_CHANNELS:                           return PM_TASK_SET_CHANNELS_CTR;
    case TASK_WEB_ADD_MAIN_BUTTON:                    return PM_TASK_WEB_ADD_MAIN_BUTTON_CTR;
    case TASK_WEB_ADD_BUTTON:                         return PM_TASK_WEB_ADD_BUTTON_CTR;
    case TASK_WEB_ADD_BUTTON_SYSTEM_SETTINGS:         return PM_TASK_WEB_ADD_BUTTON_SYSTEM_SETTINGS_CTR;
    case TASK_WEB_ADD_HANDLER:                        return PM_TASK_WEB_ADD_HANDLER_CTR;
    case TASK_WEB_ROOT_SEND_STYLE:                    return PM_TASK_WEB_ROOT_SEND_STYLE_CTR;
    case TASK_WEB_ROOT_SEND_SCRIPT:                   return PM_TASK_WEB_ROOT_SEND_SCRIPT_CTR;
    case TASK_WEB_ROOT_SCRIPT_JSON_FETCH_MODULEPARSING:return PM_TASK_WEB_ROOT_SCRIPT_JSON_FETCH_MODULEPARSING_CTR;
    case TASK_WEB_ROOT_SEND_BODY:                     return PM_TASK_WEB_ROOT_SEND_BODY_CTR;
    case TASK_WEB_ROOT_SEND_STATUS:                   return PM_TASK_WEB_ROOT_SEND_STATUS_CTR;
    case TASK_WEB_ADD_ROOT_SHOWS:                     return PM_TASK_WEB_ADD_ROOT_SHOWS_CTR;
    case TASK_WEB_ADD_FETCH_RESULT:              return PM_TASK_WEB_ADD_FETCH_RESULT_CTR;
    case TASK_WEB_ADD_DATA_FETCH_URL:            return PM_TASK_WEB_ADD_DATA_FETCH_URL_CTR;
    case TASK_WEB_ADD_ROOT_TABLE_ROWS:                return PM_TASK_WEB_ADD_ROOT_TABLE_ROWS_CTR;
    case TASK_WEB_ADD_ROOT_SCRIPT:                    return PM_TASK_WEB_ADD_ROOT_SCRIPT_CTR;
    case TASK_WEB_ADD_ROOT_STYLE:                     return PM_TASK_WEB_ADD_ROOT_STYLE_CTR;
    // case TASK_WEB_APPEND_LOADTIME_ROOT_URLS:          return PM_TASK_WEB_APPEND_LOADTIME_ROOT_URLS_CTR;
    // case TASK_WEB_APPEND_LOADTIME_ROOT_RATES:         return PM_TASK_WEB_APPEND_LOADTIME_ROOT_RATES_CTR;
    case TASK_WEB_APPEND_RUNTIME_ROOT_URLS:           return PM_TASK_WEB_APPEND_RUNTIME_ROOT_URLS_CTR;
    // case TASK_WEB_APPEND_RUNTIME_ROOT_RATES:          return PM_TASK_WEB_APPEND_RUNTIME_ROOT_RATES_CTR;
    case TASK_WEB_APPEND_ROOT_STATUS_TABLE_IFCHANGED: return PM_TASK_WEB_APPEND_ROOT_STATUS_TABLE_IFCHANGED_CTR;
    case TASK_WEB_APPEND_ROOT_STATUS_TABLE_FORCED:    return PM_TASK_WEB_APPEND_ROOT_STATUS_TABLE_FORCED_CTR;
    case TASK_WEB_APPEND_ROOT_ADD_MAIN_BUTTONS:       return PM_TASK_WEB_APPEND_ROOT_ADD_MAIN_BUTTONS_CTR;
    case TASK_WEB_APPEND_ROOT_BUTTONS:                return PM_TASK_WEB_APPEND_ROOT_BUTTONS_CTR;
    case TASK_WEB_PAGEINFORMATION_SEND_MODULE:        return PM_TASK_WEB_PAGEINFORMATION_SEND_MODULE_CTR;
    case TASK_WEB_COMMAND:                            return PM_TASK_WEB_COMMAND_CTR;
    // case TASK_CHECK_POINTERS:                         return PM_TASK_CHECK_POINTERS_CTR;
    case TASK_WEB_SYSTEM_INFO:                        return PM_TASK_WEB_SYSTEM_INFO_CTR;
    case TASK_DEBUG_CONFIGURE:                        return PM_TASK_DEBUG_CONFIGURE_CTR;
  }

}
#else
const char* mTaskerManager::GetTaskName_Full(uint16_t task)
{
  return PM_UNDEFINED;
}
#endif // ENABLE_DEBUG_FUNCTION_NAMES
