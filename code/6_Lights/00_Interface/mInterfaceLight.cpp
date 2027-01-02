#include "mInterfaceLight.h"

#ifdef USE_MODULE_LIGHTS_INTERFACE 

int8_t mInterfaceLight::Tasker(uint8_t function, JsonParserObject obj)
{
  int8_t function_result = 0;

  // As interface module, the parsing of module_init takes precedence over the Settings.light_settings.type
  switch(function){
    case TASK_TEMPLATE_DEVICE_LOAD_FROM_PROGMEM:
      Template_Load();
    break;
    case TASK_POINTER_INIT:

    break;
    case TASK_PRE_INIT:
      Pre_Init();
    break;
    case TASK_INIT:
      Init();
    break;
  }

  if(module_state.mode != ModuleStatus::Running){ return TASKER_RESULT__MODULE_DISABLED_ID; }

  switch(function){
    /************
     * PERIODIC SECTION * 
    *******************/
    case TASK_LOOP:
      EveryLoop();
    break;
    case TASK_EVERY_SECOND:
      EverySecond_AutoOff();
    break;
    /************
     * STORAGE SECTION * 
    *******************/    
    case TASK_CONFIG_LOAD_POST_INIT_DEFAULTS_FROM_PROGMEM:
      Template_Load_DefaultConfig();
    break;
    #ifdef ENABLE_FEATURE_LIGHTING__SETTINGS__SAVE_MODULE_DATA
    case TASK_FILESYSTEM__SAVE__MODULE_DATA__ID:
      Save_Module();
    break;
    #endif
    /************
     * COMMANDS SECTION * 
    *******************/
    case TASK_JSON_COMMAND_ID:
      parse_JSONCommand(obj);
    break;
    /************
     * TRIGGERS SECTION * 
    *******************/
    #ifdef USE_MODULE_CORE_RULES
    case TASK_EVENT_SET_POWER_ID:
      RulesEvent_Set_Power();
    break;
    // Leave standy
    // Start standy
    #endif// USE_MODULE_CORE_RULES
     /************
     * TELEMETRY SECTION * 
    *******************/
    case TASK_TELEMETRY_HANDLERS_INIT:
      Telemetry_Init();
    break;
    case TASK_TELEMETRY_REFRESH_SEND_ALL:
      tkr_tele->Telemetry_RefreshAll(telemetry_list);
    break;
    case TASK_TELEMETRY_SET_DEFAULT_TRANSMIT_PERIOD:
      tkr_tele->Telemetry_Rate(telemetry_list);
    break;
    #ifdef USE_MODULE_NETWORK_MQTT
    case TASK_TELEMETRY__SENDER_MQTT:
      tkr_mqtt->Telemetry_Sender(telemetry_list, *this);
    break;
    #endif
    #ifdef USE_MODULE_SERIAL
    case TASK_SERIAL_TELEMETRY:
      tkr_serial->Telemetry_Sender(telemetry_list, *this);
    break;
    #endif
    #ifdef USE_MODULE_NETWORK_WEBSERVER
    case TASK_WEB_TELEMETRY:
      tkr_web->Telemetry_Sender(telemetry_list, *this);
    break;
    #endif

  } // end switch

  return function_result;
  
} // END function


void mInterfaceLight::Pre_Init(void)
{

  // bus_manager = new BusManager();

}


// Change this to use my ticker class
// then make a basic version for the segments, just use a U16 for a ticker, with =0 meaning off
void mInterfaceLight::EverySecond_AutoOff()
{

  /**
   * @brief Master AutoOff DeCounter
   **/
  //ALOG_DBM( PSTR(D_LOG_LIGHT "scene.auto_off_settings.tSaved [%d]"),animation.auto_off_settings.time_decounter_secs);
  if(auto_off_settings.time_decounter_secs==1){ //if =1 then turn off and clear to 0
    // animation.name_id = MODE_SINGLECOLOUR_FADE_OFF__ID;
    #ifdef ENABLE_LOG_LEVEL_COMMANDS
    ALOG_INF(PSTR(D_LOG_LIGHT "auto_off_settings.time_decounter_secs==1 and disable"));
    #endif       
    
    CommandSet_LightPowerState(LIGHT_POWER_STATE_OFF_ID);
    //#ifdef ENABLE_LOG_LEVEL_INFO
    auto_off_settings.time_decounter_secs=0;
    //#endif
  }else
  if(auto_off_settings.time_decounter_secs>1){ //if =1 then turn off and clear to 0
    auto_off_settings.time_decounter_secs--; //decrease    
    #ifdef ENABLE_LOG_LEVEL_COMMANDS
    ALOG_INF(PSTR(D_LOG_LIGHT "auto_off_settings.time_decounter_secs=%d dec"), auto_off_settings.time_decounter_secs);
    #endif
  }

}

void mInterfaceLight::Template_Load()
{

  bool template_loaded = false;

  /**
   * @brief Check first if alternate templates are being used, to be selected by pin
   * 
   */
  #ifdef ENABLE_FEATURE_LIGHTING__ENABLE_ALTERANTE_TEMPLATE_USING_GPIO_SWITCH_ONE

  if(tkr_pins->PinUsed(GPIO_SWT1_INV_ID))
  {
    if(tkr_pins->DigitalRead(GPIO_SWT1_INV_ID)==0) // switch to LOW to activate alternate template
    {
      template_loaded = true;
          
      ALOG_INF(PSTR("buffer_writer Template_Load ------- A >>>>>>>>>> %d"),JBI->GetBufferSize());
      data_buffer.ClearDeep();


      ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------F- >>>>>>>>>> %d"),JBI->GetBufferSize());


      // memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(LIGHTING_TEMPLATE));
      // strncpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(data_buffer.payload.ctr));
      memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE_ALTERNATE,sizeof(LIGHTING_TEMPLATE_ALTERNATE));

      ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
      data_buffer.payload.length_used = strlen(data_buffer.payload.ctr);

      data_buffer.payload.ctr[data_buffer.payload.length_used] = '\0'; // to avoid need to memset everything

      ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
      ALOG_HGL(PSTR("Template Json Size %d/%d %d%%"), sizeof(LIGHTING_TEMPLATE_ALTERNATE), data_buffer.payload.length_used, (sizeof(LIGHTING_TEMPLATE_ALTERNATE)*100)/DATA_BUFFER_PAYLOAD_MAX_LENGTH);

      #ifdef ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD
      Serial.println(data_buffer.payload.ctr);
      #endif // ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD


      ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());

      // ALOG_HGL( PSTR("LIGHTING_TEMPLATE" " READ = \"%s\""), data_buffer.payload.ctr);

      tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

      ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------G- >>>>>>>>>> %d"),JBI->GetBufferSize());
      
      runtime.template_loading.status.lighting = TemplateSource::HEADER_TEMPLATE;

    }

  }

  #endif  // ENABLE_FEATURE_LIGHTING__ENABLE_ALTERANTE_TEMPLATE_USING_GPIO_SWITCH_ONE


  #ifdef ENABLE_DEVFEATURE_LIGHTING__LIGHTING_TEMPLATE_NO_LONGER_FROM_SUBMODULE
  return;
  #endif


  #ifdef USE_LIGHTING_TEMPLATE
  // load from progmem into local

  if(!template_loaded)
  {
    ALOG_INF(PSTR("buffer_writer Template_Load ------- A >>>>>>>>>> %d"),JBI->GetBufferSize());
    data_buffer.ClearDeep();
    ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------F- >>>>>>>>>> %d"),JBI->GetBufferSize());
    // memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(LIGHTING_TEMPLATE));
    // strncpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(data_buffer.payload.ctr));
    memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(LIGHTING_TEMPLATE));
    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
    data_buffer.payload.length_used = strlen(data_buffer.payload.ctr);
    data_buffer.payload.ctr[data_buffer.payload.length_used] = '\0'; // to avoid need to memset everything
    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
    ALOG_HGL(PSTR("Template Json Size %d/%d %d%%"), sizeof(LIGHTING_TEMPLATE), data_buffer.payload.length_used, (sizeof(LIGHTING_TEMPLATE)*100)/DATA_BUFFER_PAYLOAD_MAX_LENGTH);

    #ifdef ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD
    Serial.println(data_buffer.payload.ctr);
    #endif // ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD

    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());

    // ALOG_HGL( PSTR("LIGHTING_TEMPLATE" " READ = \"%s\""), data_buffer.payload.ctr);

    tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

    Serial.println("we are here");

    ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------G- >>>>>>>>>> %d"),JBI->GetBufferSize());

    #ifdef USE_LIGHTING_TEMPLATE_ANOTHER
    ALOG_INF(PSTR("buffer_writer Template_Load ------- A >>>>>>>>>> %d"),JBI->GetBufferSize());
    data_buffer.ClearDeep();
    ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------F- >>>>>>>>>> %d"),JBI->GetBufferSize());
    // memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(LIGHTING_TEMPLATE));
    // strncpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE,sizeof(data_buffer.payload.ctr));
    memcpy_P(data_buffer.payload.ctr,LIGHTING_TEMPLATE_ANOTHER,sizeof(LIGHTING_TEMPLATE_ANOTHER));
    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
    data_buffer.payload.length_used = strlen(data_buffer.payload.ctr);
    data_buffer.payload.ctr[data_buffer.payload.length_used] = '\0'; // to avoid need to memset everything
    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());
    ALOG_HGL(PSTR("Template Json Size %d/%d %d%%"), sizeof(LIGHTING_TEMPLATE_ANOTHER), data_buffer.payload.length_used, (sizeof(LIGHTING_TEMPLATE_ANOTHER)*100)/DATA_BUFFER_PAYLOAD_MAX_LENGTH);

    #ifdef ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD
    Serial.println(data_buffer.payload.ctr);
    #endif // ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD

    ALOG_INF(PSTR("Tasker_Interface before parser ------------ >>>>>>>>>> %d"), JBI->GetBufferSize());

    // ALOG_HGL( PSTR("LIGHTING_TEMPLATE" " READ = \"%s\""), data_buffer.payload.ctr);

    tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

    ALOG_INF(PSTR("buffer_writer STTemplate_LoadART ------G- >>>>>>>>>> %d"),JBI->GetBufferSize());
    #endif // USE_LIGHTING_TEMPLATE_ANOTHER




  }

  #endif // USE_LIGHTING_TEMPLATE

  #ifdef ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD
  Serial.println("Template_Load PAUSE");
  delay(10000);
  #endif // ENABLE_DEBUGCRITICAL__STOPPING_CODE_AFTER_TEMPLATE_LOAD

}


void mInterfaceLight::Init(void)
{
  
  tkr_set->Settings.pwm_range = PWM_RANGE;
  // tkr_set->Settings.light_settings.light_fade = 1;
  // tkr_set->Settings.light_settings.light_speed = 5*2;
  tkr_set->runtime.power = 1;

  auto_off_settings.time_decounter_secs = 0;

  module_state.mode = ModuleStatus::Running;

  ALOG_INF(PSTR((D_LOG_LIGHT "mInterfaceLight::Init() - Module Running")));

  return;

}


String mInterfaceLight::GetColourOrderString(uint8_t colour_order) 
{
    String result = "";

    // Decode the RGB part (lower 3 bits)
    switch (colour_order & 0x0F) {  // Masking to get the lower 4 bits
        case 0x00: result += "RGB"; break;
        case 0x01: result += "GRB"; break;
        case 0x02: result += "BRG"; break;
        case 0x03: result += "BGR"; break;
        case 0x04: result += "GBR"; break;
        case 0x05: result += "RBG"; break;
        default: result += "Invalid"; break;
    }

    // Decode the white part (upper 4 bits)
    switch (colour_order & 0xF0) {  // Masking to get the upper 4 bits
        case 0x00: break;  // No white channels
        case 0x10: result += "C"; break;  // Cold White only
        case 0x20: result += "W"; break;  // Warm White only
        case 0x40: result += "WC"; break;  // Warm and Cold White
        default: result += " Invalid"; break;
    }

    return result;
}



void mInterfaceLight::EveryLoop()
{


        
} // END everyloop

/**
 * @brief If this function is called, it is already assumed that the command required overriding filesystem settings (e.g. file "config_module.json" is missing, "reset" is requested)
 * 
 */
void mInterfaceLight::Template_Load_DefaultConfig()
{

  #ifdef USE_LIGHTING_TEMPLATE_DEFAULT
  
  if(!JBI->RequestLock(GetModuleUniqueID())){
    return;
  }

  // load from progmem into local
  data_buffer.ClearDeep();
  memcpy_P(data_buffer.payload.ctr, LIGHTING_TEMPLATE_DEFAULT, sizeof(LIGHTING_TEMPLATE_DEFAULT));
  data_buffer.payload.len = strlen(data_buffer.payload.ctr);

  ALOG_DBM( PSTR("LIGHTING_TEMPLATE_DEFAULT" " READ = \"%s\""), data_buffer.payload.ctr);

  tkr->Tasker_Interface(TASK_JSON_COMMAND_ID);

  JBI->ReleaseLock();

  #endif // LIGHTING_TEMPLATE_DEFAULT

}


void mInterfaceLight::Save_Module()
{
  
  ALOG_INF(PSTR("mInterfaceLight::Save_Module()"));

  char buffer[100] = {0};

  /********************************************************************
   * Byte Data
   * ******************************************************************/

  char filename_byte[50];
  snprintf_P(filename_byte, sizeof(filename_byte), "/lgt_%S_byte.txt", GetModuleName()); // debugging in .txt so webui/edt can read it
  // snprintf_P(filename_byte, sizeof(filename_byte), "/lgt_%S.bin", GetModuleFriendlyName()); // possibly switch to .bin for binary data, though UI wont be able to read it

  struct TEST{
    uint16_t test = 1234;
    char message[7] = "hello\0";
  }test;

  tkr_mfile->ByteFile_Save(filename_byte, (uint8_t*)&test, sizeof(TEST));


  /********************************************************************
   * Json Data
   * ******************************************************************/

  if(!JBI->RequestLock(GetModuleUniqueID())){
    return;
  } 
 
  JBI->Start();

  #ifdef ENABLE_FEATURE_FILESYSTEM__ADD_TIMESTAMP_ON_SAVE_FILES
    JBI->Add(PM_UTC_TIME, tkr_time->GetDateAndTime(DT_UTC).c_str() );
  #endif // ENABLE_FEATURE_FILESYSTEM__ADD_TIMESTAMP_ON_SAVE_FILES

  
    JBI->Array_Start("BusConfig");
    for(uint8_t i = 0; i < BusManager::getNumBusses(); i++)
    {    
      JBI->Object_Start();

        Bus *bus = BusManager::getBus(i);

        uint8_t pins[BUSCONFIG_MAX_PINS] = {0};
        uint8_t pin_count = bus->getPins(pins);
        JBI->Array_Start("Pin");
          for(uint8_t ii=0;ii<pin_count;ii++){ JBI->Add(pins[ii]); }
        JBI->Array_End();

        JBI->Add("Start", bus->getStart());
        JBI->Add("Length", bus->getLength());
        JBI->Add_P("BusType", bus->getTypeName());
        JBI->Add("ColourOrder", GetColourOrderString(bus->getColorOrder()).c_str());
#ifdef USE_MODULE_LIGHTS_HUB75
        Hub75Geometry g;
        if (bus->getHub75Geometry(g)) {
          JBI->Add("PanelWidth", g.width);
          JBI->Add("PanelHeight", g.height);
          JBI->Add("ChainLength", g.chainLength);
          JBI->Add("Rows", g.rows);
          JBI->Add("Cols", g.cols);
        }
#endif


        // JBI->Add_P("ColourOrder", bus_manager->getColourOrderName(bus_manager->busses[bus_i]->getColorOrder(), buffer, sizeof(buffer)) );

      JBI->Object_End();
    }
    JBI->Array_End();

    JBI->Add("BrightnessRGB", getBriRGB_Global());
    JBI->Add("BrightnessCCT", getBriCCT_Global());



  //

  JBI->End();

  char filename_json[50];
  snprintf_P(filename_json, sizeof(filename_json), "/lgt_%S.json", GetModuleName());

  tkr_mfile->JSONFile_Save(filename_json, JBI->GetBuffer(), JBI->GetBufferLength());

  JBI->ReleaseLock();




}


/********************************************************************************************************************
*******************************************************************************************************************
*******************************************************************************************************************
************* Generate colour values that are maps ******************************************************************************************************
*******************************************************************************************************************
*******************************************************************************************************************
*******************************************************************************************************************
*******************************************************************************************************************/

/**
 * @brief future global way to map colours using palette
 * 
 * Option in the future to apply different colours to the map.
 * 
 * Global temp colours reporting should have flag otpion to pick between full/adjusted brightness inside primary unified sensor.
 * I should still produce them all for the sub mqtt colours
 * 
 * @param value 
 * @param map_style_id 
 * @param value_min 
 * @param value_max 
 * @param map_is_palette_id 
 * @return RgbColor 
 */
RgbColor mInterfaceLight::GetColourValueUsingMaps_AdjustedBrightness(float value, 
                                            uint8_t map_style_id,
                                            float value_min, float value_max, //not need for some mappings
                                            bool map_is_palette_id
                                          ){

  // map_style_id can use some internal ones here, or else scale and get from palettes

  // Heating rainbow with brighter red end
  uint16_t hue = 0;
  uint8_t  sat = 0;
  uint8_t  brt = 0;

  // if(map is water temperature in celcius ie have different range styles) then convert into rainbow gradient

    // Generate Hue and Brt values
    if(value<20){
      hue = 240;
      brt = 10;
    }else
    if((value>=20)&&(value<50)){
      hue = mSupport::mapfloat(value, 20,50, 180,0);
      brt = mSupport::mapfloat(value, 20,50, 10,100);
    }else
    if((value>=50)&&(value<60)){      
      hue = mSupport::mapfloat(value, 50,60, 359,345);
      brt = 100;
    }else
    if(value>=60){
      hue = 340;
      brt = 100;
    }

    RgbColor colour = HsbColor(HUE_N2F(hue),1.0f,BRT_N2F(brt));

    // colour = RgbColor((int)value, 2, 3);

    return colour;

}

/**
 * @brief maximum sat/brt, hue changes
 * 
 * @param value 
 * @param map_style_id 
 * @param value_min 
 * @param value_max 
 * @param map_is_palette_id 
 * @return RgbColor 
 */
RgbColor mInterfaceLight::GetColourValueUsingMaps_FullBrightness(float value, 
                                            uint8_t map_style_id,
                                            float value_min, float value_max, //not need for some mappings
                                            bool map_is_palette_id
                                          ){

  // map_style_id can use some internal ones here, or else scale and get from palettes

  // Heating rainbow with brighter red end
  uint16_t hue = 0;
  uint8_t  sat = 0;
  uint8_t  brt = 0;

  // if(map is water temperature in celcius ie have different range styles) then convert into rainbow gradient

    // Generate Hue and Brt values
    if(value<20){
      hue = 240;
      brt = 100;
    }else
    if((value>=20)&&(value<50)){
      hue = mSupport::mapfloat(value, 20,50, 180,0);
      brt = mSupport::mapfloat(value, 20,50, 10,100);
    }else
    if((value>=50)&&(value<60)){      
      hue = mSupport::mapfloat(value, 50,60, 359,345);
      brt = 100;
    }else
    if(value>=60){
      hue = 340;
      brt = 100;
    }

    RgbColor colour = HsbColor(HUE_N2F(hue),1.0f,1.0f);

    // colour = RgbColor((int)value, 2, 3);

    return colour;

}



#ifdef ENABLE_FEATURE_LIGHTING__CORE__GAMMA_CORRECTION

/*********************************************************************************************\
 * Change scales from 8 bits to 10 bits and vice versa
\*********************************************************************************************/
// 8 to 10 to 8 is garanteed to give the same result
uint16_t mInterfaceLight::change8to10(uint8_t v) {
  return mapvalue(v, 0, 255, 0, 1023);
}
// change from 10 bits to 8 bits, but any non-zero input will be non-zero
uint8_t mInterfaceLight::change10to8(uint16_t v) {
  return (0 == v) ? 0 : mapvalue(v, 4, 1023, 1, 255);
}

/*********************************************************************************************\
 * Gamma correction
\*********************************************************************************************/
// compute actual PWM min/max values from DimmerRange
// must be called when DimmerRange is changed or LedTable
void mInterfaceLight::LightCalcPWMRange(void) {
  uint16_t _pwm_min=0, _pwm_max=1023;

  _pwm_min = change8to10(0);//DimmerToBri(tkr_set->Settings.dimmer_hw_min));   // default 0
  _pwm_max = change8to10(255);//DimmerToBri(tkr_set->Settings.dimmer_hw_max));   // default 100
  // if (tkr_set->Settings.light_correction) {
    _pwm_min = ledGamma10_10(_pwm_min);       // apply gamma correction
    _pwm_max = ledGamma10_10(_pwm_max);       // 0..1023
  // }
  _pwm_min = _pwm_min > 0 ? mapvalue(_pwm_min, 1, 1023, 1, tkr_set->Settings.pwm_range) : 0;  // adapt range but keep zero and non-zero values
  _pwm_max = mapvalue(_pwm_max, 1, 1023,  1, tkr_set->Settings.pwm_range);  // _pwm_max cannot be zero

    pwm_min = _pwm_min;
    pwm_max = _pwm_max;
  // AddLog_P2(LOG_LEVEL_DEV_TEST, PSTR("LightCalcPWMRange %d %d - %d %d"), settings.dimmer_hw_min, settings.dimmer_hw_max, pwm_min, pwm_max);
}
// Calculate the gamma corrected value for LEDS
uint16_t mInterfaceLight::ledGamma_internal(uint16_t v, const struct gamma_table_t *gt_ptr) {
  uint16_t from_src = 0;
  uint16_t from_gamma = 0;

  for (const gamma_table_t *gt = gt_ptr; ; gt++) {
    uint16_t to_src = gt->to_src;
    uint16_t to_gamma = gt->to_gamma;
    if (v <= to_src) {
      return mapvalue(v, from_src, to_src, from_gamma, to_gamma);
    }
    from_src = to_src;
    from_gamma = to_gamma;
  }
}
// Calculate the reverse gamma value for LEDS
uint16_t mInterfaceLight::ledGammaReverse_internal(uint16_t vg, const struct gamma_table_t *gt_ptr) {
  uint16_t from_src = 0;
  uint16_t from_gamma = 0;

  for (const gamma_table_t *gt = gt_ptr; ; gt++) {
    uint16_t to_src = gt->to_src;
    uint16_t to_gamma = gt->to_gamma;
    if (vg <= to_gamma) {
      return mapvalue(vg, from_gamma, to_gamma, from_src, to_src);
    }
    from_src = to_src;
    from_gamma = to_gamma;
  }
}

// 10 bits in, 10 bits out
uint16_t mInterfaceLight::ledGamma10_10(uint16_t v) {
  return ledGamma_internal(v, gamma_table);
}
// 10 bits resolution, 8 bits in
uint16_t mInterfaceLight::ledGamma10(uint8_t v) {
  return ledGamma10_10(change8to10(v));
}

// Legacy function
uint8_t mInterfaceLight::ledGamma(uint8_t v) {
  return change10to8(ledGamma10(v));
}

// Just apply basic Gamma to each channel
void mInterfaceLight::calcGammaMultiChannels(uint16_t cur_col_10[5]) {
  // Apply gamma correction for 8 and 10 bits resolutions, if needed
  // if (tkr_set->Settings.light_settings.light_correction) {
    for (uint32_t i = 0; i < 5; i++) {
      cur_col_10[i] = ledGamma10_10(cur_col_10[i]);
    }
  // }
}

void mInterfaceLight::calcGammaBulbs(uint16_t cur_col_10[5]) {
//   // Apply gamma correction for 8 and 10 bits resolutions, if needed

//   // First apply combined correction to the overall white power
//   if ((LST_COLDWARM == subtype) || (LST_RGBCW == subtype)) {
//     // channels for white are always the last two channels
//     uint32_t cw1 = subtype - 1;       // address for the ColorTone PWM
//     uint32_t cw0 = subtype - 2;       // address for the White Brightness PWM
//     uint16_t white_bri10 = cur_col_10[cw0] + cur_col_10[cw1];   // cumulated brightness
//     uint16_t white_bri10_1023 = (white_bri10 > 1023) ? 1023 : white_bri10;    // max 1023

// #ifdef ESP8266
//     if (
//       // (MODULE_PHILIPS__ID == tkr_set->my_module_type) || 
//       (tkr_set->Settings.flag4.pwm_ct_mode)) {   // channel 1 is the color tone, mapped to cold channel (0..255)
//       // Xiaomi Philips bulbs follow a different scheme:
//       cur_col_10[cw1] = getCT10bits();
//       // channel 0=intensity, channel1=temperature
//       if (tkr_set->Settings.light_settings.light_correction) { // gamma correction
//         cur_col_10[cw0] = ledGamma10_10(white_bri10_1023);    // 10 bits gamma correction
//       } else {
//         cur_col_10[cw0] = white_bri10_1023;  // no gamma, extend to 10 bits
//       }
//     } else
// #endif  // ESP8266
//     if (tkr_set->Settings.light_settings.light_correction) {
//       // if sum of both channels is > 255, then channels are probably uncorrelated
//       if (white_bri10 <= 1031) {      // take a margin of 8 above 1023 to account for rounding errors
//         // we calculate the gamma corrected sum of CW + WW
//         uint16_t white_bri_gamma10 = ledGamma10_10(white_bri10_1023);
//         // then we split the total energy among the cold and warm leds
//         cur_col_10[cw0] = mapvalue(cur_col_10[cw0], 0, white_bri10_1023, 0, white_bri_gamma10);
//         cur_col_10[cw1] = mapvalue(cur_col_10[cw1], 0, white_bri10_1023, 0, white_bri_gamma10);
//       } else {
//         cur_col_10[cw0] = ledGamma10_10(cur_col_10[cw0]);
//         cur_col_10[cw1] = ledGamma10_10(cur_col_10[cw1]);
//       }
//     }
//   }

//   if (tkr_set->Settings.light_settings.light_correction) {
//     // then apply gamma correction to RGB channels
//     if (LST_RGB <= subtype) {
//       for (uint32_t i = 0; i < 3; i++) {
//         cur_col_10[i] = ledGamma10_10(cur_col_10[i]);
//       }
//     }
//     // If RGBW or Single channel, also adjust White channel
//     if ((LST_SINGLE == subtype) || (LST_RGBW == subtype)) {
//       cur_col_10[subtype - 1] = ledGamma10_10(cur_col_10[subtype - 1]);
//     }
//   }
}

bool mInterfaceLight::isChannelGammaCorrected(uint32_t channel) {
  // if (!tkr_set->Settings.light_settings.light_correction) { return false; }   // Gamma correction not activated
  // if (channel >= tkr_anim->subtype) { return false; }     // Out of range
#ifdef ESP8266
//   if (
//     // (MODULE_PHILIPS__ID == tkr_set->my_module_type) || 
//   (tkr_set->Settings.flag4.pwm_ct_mode)) {
//     if ((LST_COLDWARM == subtype) && (1 == channel)) { return false; }   // PMW reserved for CT
//     if ((LST_RGBCW == subtype) && (4 == channel)) { return false; }   // PMW reserved for CT
//   }
#endif  // ESP8266
  return true;
}


// Calculate the Gamma correction, if any, for fading, using the fast Gamma curve (10 bits in+out)
uint16_t mInterfaceLight::fadeGamma(uint32_t channel, uint16_t v) {
  if (isChannelGammaCorrected(channel)) {
    return ledGamma_internal(v, gamma_table_fast);
  } else {
    return v;
  }
}
uint16_t mInterfaceLight::fadeGammaReverse(uint32_t channel, uint16_t vg) {
  if (isChannelGammaCorrected(channel)) {
    return ledGammaReverse_internal(vg, gamma_table_fast);
  } else {
    return vg;
  }
}

#endif // ENABLE_FEATURE_LIGHTING__CORE__GAMMA_CORRECTION


bool mInterfaceLight::CommandGet_LightPowerState()
{
  return 
  light_power_state
  // getBri_Global() 
  ? true : false;
}

#ifdef USE_MODULE_CORE_RULES
void mInterfaceLight::RulesEvent_Set_Power()
{

  ALOG_TST(PSTR("MATCHED RulesEvent_Set_Power"));

  uint8_t index = tkr_rules->rules[tkr_rules->rules_active_index].command.device_id;
  uint8_t state = tkr_rules->rules[tkr_rules->rules_active_index].command.value.data[0];

  bool get_state = CommandGet_LightPowerState(); 

  ALOG_TST(PSTR("CommandGet_LightPowerState() = %d %d"), get_state, state);

  // get state
  ModifyStateNumberIfToggled(&state, CommandGet_LightPowerState());

  // apply invert if needed
  CommandSet_LightPowerState(state);

}
#endif // USE_MODULE_CORE_RULES



void mInterfaceLight::BusManager_Create_DefaultSingleNeoPixel()
{

  const uint16_t _STRIP_SIZE_MAX = 100;
  const uint8_t defDataPins[] = {4};
  const uint16_t defCounts[] = {_STRIP_SIZE_MAX};
  const uint8_t defNumBusses = ((sizeof defDataPins) / (sizeof defDataPins[0]));
  const uint8_t defNumCounts = ((sizeof defCounts)   / (sizeof defCounts[0]));

  DEBUG_PRINTF("defDataPins %d, defCounts %d, defNumBusses %d, defNumCounts %d \n\r", defDataPins[0], defCounts[0], defNumBusses, defNumCounts);

  uint16_t prevLen = 0;
  for (uint8_t i = 0; i < defNumBusses && i < WLED_MAX_BUSSES; i++) 
  {
    uint8_t defPin[] = {defDataPins[i]};
    uint16_t start = prevLen;
    uint16_t count = defCounts[(i < defNumCounts) ? i : defNumCounts -1];
    prevLen += count;
    BusConfig defCfg = BusConfig(DEFAULT_LED_TYPE, defPin, start, count);
    if(BusManager::add(defCfg) == -1) 
    {
      ALOG_ERR(PSTR("bus_manager->add(defCfg) == -1"));
      break;
    }
  }

}


void mInterfaceLight::BusManager_Create_DefaultSinglePWM_5CH()
{

  const uint16_t _STRIP_SIZE_MAX = 100;
  const uint8_t defDataPins[] = {15,13,12,14,4};
  const uint16_t defCounts[] = {_STRIP_SIZE_MAX};
  const uint8_t defNumBusses = ((sizeof defDataPins) / (sizeof defDataPins[0]));
  const uint8_t defNumCounts = ((sizeof defCounts)   / (sizeof defCounts[0]));

  DEBUG_PRINTF("defDataPins %d, defCounts %d, defNumBusses %d, defNumCounts %d \n\r", defDataPins[0], defCounts[0], defNumBusses, defNumCounts);

  uint16_t prevLen = 0;
  for (uint8_t i = 0; i < defNumBusses && i < WLED_MAX_BUSSES; i++) 
  {
    uint8_t defPin[] = {defDataPins[i]};
    uint16_t start = prevLen;
    uint16_t count = defCounts[(i < defNumCounts) ? i : defNumCounts -1];
    prevLen += count;


    BusConfig defCfg = BusConfig(BUSTYPE_ANALOG_4CH, defPin, start, count);
    
    if(BusManager::add(defCfg) == -1) 
    {
      ALOG_ERR(PSTR("bus_manager->add(defCfg) == -1"));
      break;
    }else{
      ALOG_DBG(PSTR("bus_manager->add(defCfg) "));
    }
  }

}



/**
 * @brief Parse one BusConfig JSON object.
 *
 * Behaviour:
 *   - If bus_index_override >= 0:
 *       write exactly to that bus index.
 *
 *   - Else if object contains "Index" or "BusIndex":
 *       write exactly to that bus index.
 *
 *   - Else:
 *       append to the first free busConfigs[] slot.
 *
 * Notes:
 *   - Existing config at the target index is deleted/replaced.
 *   - Array parsing should call ClearBusConfigs() first, then pass index 0..N.
 *   - Object parsing can be used for targeted single-bus replacement.
 */
// void mInterfaceLight::parseJSONObject__BusConfig(JsonParserObject obj, int16_t bus_index_override)
// {
//   JsonParserToken jtok = 0;
//   JsonParserToken jtok2 = 0;

//   const uint8_t max_busses = WLED_MAX_BUSSES + WLED_MIN_VIRTUAL_BUSSES;

//   DEBUG_LINE_HERE;

//   /********************************************************************************************
//    ** Determine target bus index **************************************************************
//   ********************************************************************************************/

//   int16_t bus_index = bus_index_override;

//   if (bus_index < 0)
//   {
//     if (jtok = obj["Index"])
//     {
//       bus_index = jtok.getInt();
//     }
//     else if (jtok = obj["BusIndex"])
//     {
//       bus_index = jtok.getInt();
//     }
//   }

//   if (bus_index < 0)
//   {
//     for (uint8_t bus_i = 0; bus_i < max_busses; bus_i++)
//     {
//       if (busConfigs[bus_i] == nullptr)
//       {
//         bus_index = bus_i;
//         break;
//       }
//     }
//   }

//   if ((bus_index < 0) || (bus_index >= max_busses))
//   {
//     ALOG_ERR(
//       PSTR("BusConfig invalid index %d, max=%d"),
//       bus_index,
//       max_busses
//     );
//     return;
//   }

//   ALOG_INF(PSTR("BusConfig target index %d"), bus_index);


//   /********************************************************************************************
//    ** Defaults ********************************************************************************
//   ********************************************************************************************/

//   uint16_t start = 0;
//   uint16_t length = 10;
//   int8_t bus_type = BUSTYPE_NONE;
//   uint8_t reversed = 0;
//   uint8_t ColourOrder = 0;
//   uint8_t pins[5] = { 255, 255, 255, 255, 255 };
//   uint8_t skip_pixels = 0;


//   /********************************************************************************************
//    ** Pin *************************************************************************************
//   ********************************************************************************************/

//   if (jtok2 = obj["Pin"])
//   {
//     if (jtok2.isNum())
//     {
//       pins[0] = jtok2.getInt();
//     }
//     else if (jtok2.isArray())
//     {
//       uint8_t pin_i = 0;
//       JsonParserArray arrobj = jtok2;

//       for (auto value : arrobj)
//       {
//         if (pin_i >= 5)
//         {
//           ALOG_WRN(PSTR("BusConfig Pin array too long, extra pins ignored"));
//           break;
//         }

//         pins[pin_i++] = value.getInt();
//       }
//     }

//     AddLog_Array(LOG_LEVEL_INFO, PSTR("pins"), pins, pin_i);
//   }


//   /********************************************************************************************
//    ** Start ***********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Start"])
//   {
//     start = jtok.getInt();
//     ALOG_INF(PSTR("start %d"), start);
//   }


//   /********************************************************************************************
//    ** Length **********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Length"])
//   {
//     length = jtok.getInt();
//     ALOG_INF(PSTR("length %d"), length);
//   }


//   /********************************************************************************************
//    ** BusType *********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["BusType"])
//   {
//     if (jtok.isInt())
//     {
//       bus_type = jtok.getInt();
//     }
//     else if (jtok.isStr())
//     {
//       bus_type = Bus::getTypeIDbyName(jtok.getStr());
//     }

//     ALOG_INF(PSTR("bus_type %d"), bus_type);
//   }


//   /********************************************************************************************
//    ** Colour order ****************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj[PM_RGB_COLOUR_ORDER])
//   {
//     if (jtok.isStr())
//     {
//       ColourOrder = GetColourOrder_FromName(jtok.getStr());
//     }
//   }


//   /********************************************************************************************
//    ** Reversed ********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Reversed"])
//   {
//     reversed = jtok.getInt();
//     ALOG_INF(PSTR("reversed %d"), reversed);
//   }


//   /********************************************************************************************
//    ** Skip ************************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Skip"])
//   {
//     skip_pixels = jtok.getInt();
//     ALOG_INF(PSTR("Skip %d"), skip_pixels);
//   }


//   /********************************************************************************************
//    ** Replace target BusConfig ****************************************************************
//   ********************************************************************************************/



//   if (busConfigs[bus_index] != nullptr)
//   {
//     delete busConfigs[bus_index];
//     busConfigs[bus_index] = nullptr;
//   }

//   ALOG_INF(
//     PSTR("BusConfig[%d](type%d,pin0=%d,start%d,len%d,CO%d)"),
//     bus_index,
//     bus_type,
//     pins[0],
//     start,
//     length,
//     ColourOrder
//   );

//   #ifdef ENABLE_DEVFEATURE_LIGHTING__DOUBLE_BUFFER

//   DEBUG_LINE_HERE;

//   busConfigs[bus_index] = new BusConfig(
//     bus_type,
//     pins,
//     start,
//     length,
//     ColourOrder,
//     reversed,
//     skip_pixels,
//     RGBW_MODE_MANUAL_ONLY,
//     0,    // clock
//     true  // double buffer
//   );

//   #else

//   DEBUG_LINE_HERE;

//   busConfigs[bus_index] = new BusConfig(
//     bus_type,
//     pins,
//     start,
//     length,
//     ColourOrder,
//     reversed,
//     skip_pixels,
//     RGBW_MODE_MANUAL_ONLY
//   );

//   #endif

//   tkr_anim->doInitBusses = true;

//   ALOG_INF(PSTR("mInterfaceLight::parseJSONObject__BusConfig Finished"));
//   DEBUG_LINE_HERE;
// }

// void mInterfaceLight::ClearBusConfigs(void)
// {
//   for (uint8_t bus_i = 0; bus_i < (WLED_MAX_BUSSES + WLED_MIN_VIRTUAL_BUSSES); bus_i++)
//   {
//     if (busConfigs[bus_i] != nullptr)
//     {
//       delete busConfigs[bus_i];
//       busConfigs[bus_i] = nullptr;
//     }
//   }

//   tkr_anim->doInitBusses = true;

//   ALOG_INF(PSTR("BusConfig: cleared existing bus config array"));
// }

// void mInterfaceLight::parseJSONObject__BusConfig(JsonParserObject obj, int16_t bus_index_override)
// {
//   JsonParserToken jtok = 0;
//   JsonParserToken jtok2 = 0;

//   const size_t max_busses = WLED_MAX_BUSSES + WLED_MIN_VIRTUAL_BUSSES;

//   /********************************************************************************************
//    ** Determine target bus index **************************************************************
//   ********************************************************************************************/

//   int16_t bus_index = bus_index_override;

//   if (bus_index < 0)
//   {
//     if (jtok = obj["Index"])
//     {
//       bus_index = jtok.getInt();
//     }
//     else if (jtok = obj["BusIndex"])
//     {
//       bus_index = jtok.getInt();
//     }
//   }

//   // No explicit index: append to the end of the vector.
//   if (bus_index < 0)
//   {
//     bus_index = busConfigs.size();
//   }

//   if ((bus_index < 0) || (static_cast<size_t>(bus_index) >= max_busses))
//   {
//     ALOG_ERR(
//       PSTR("BusConfig invalid index %d, max=%u"),
//       bus_index,
//       static_cast<unsigned>(max_busses)
//     );
//     return;
//   }

//   // Vectors are contiguous. Do not create empty index gaps.
//   if (static_cast<size_t>(bus_index) > busConfigs.size())
//   {
//     ALOG_ERR(
//       PSTR("BusConfig index gap index=%d size=%u"),
//       bus_index,
//       static_cast<unsigned>(busConfigs.size())
//     );
//     return;
//   }

//   ALOG_INF(
//     PSTR("BusConfig target index %d current_size=%u"),
//     bus_index,
//     static_cast<unsigned>(busConfigs.size())
//   );


//   /********************************************************************************************
//    ** Defaults ********************************************************************************
//   ********************************************************************************************/

//   uint16_t start = 0;
//   uint16_t count = 10;
//   int8_t bus_type = BUSTYPE_NONE;
//   uint8_t reversed = 0;
//   uint8_t ColourOrder = 0;
//   uint8_t pins[BUSCONFIG_MAX_PINS];   memset(pins, 255, sizeof(pins));
//   uint8_t skip_pixels = 0;


//   /********************************************************************************************
//    ** Pin *************************************************************************************
//   ********************************************************************************************/

//   if (jtok2 = obj["Pin"])
//   {
//     if (jtok2.isNum())
//     {
//       pins[0] = jtok2.getInt();
//     }
//     else if (jtok2.isArray())
//     {
//       uint8_t pin_i = 0;
//       JsonParserArray arrobj = jtok2;

//       for (auto value : arrobj)
//       {
//         if (pin_i >= 5)
//         {
//           ALOG_WRN(PSTR("BusConfig Pin array too long, extra pins ignored"));
//           break;
//         }

//         pins[pin_i++] = value.getInt();
//       }
//     }

//     AddLog_Array(LOG_LEVEL_INFO, PSTR("pins"), pins, pin_i);
//   }


//   /********************************************************************************************
//    ** Start ***********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Start"])
//   {
//     start = jtok.getInt();
//     ALOG_INF(PSTR("start %u"), static_cast<unsigned>(start));
//   }


//   /********************************************************************************************
//    ** Length **********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Length"])
//   {
//     count = jtok.getInt();
//     ALOG_INF(PSTR("count %u"), static_cast<unsigned>(count));
//   }


//   /********************************************************************************************
//    ** BusType *********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["BusType"])
//   {
//     if (jtok.isInt())
//     {
//       bus_type = jtok.getInt();
//     }
//     else if (jtok.isStr())
//     {
//       bus_type = Bus::getTypeIDbyName(jtok.getStr());
//     }

//     ALOG_INF(PSTR("bus_type %d"), bus_type);
//   }


//   /********************************************************************************************
//    ** Colour order ****************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj[PM_RGB_COLOUR_ORDER])
//   {
//     if (jtok.isStr())
//     {
//       ColourOrder = GetColourOrder_FromName(jtok.getStr());
//     }
//   }


//   /********************************************************************************************
//    ** Reversed ********************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Reversed"])
//   {
//     reversed = jtok.getInt();
//     ALOG_INF(PSTR("reversed %u"), static_cast<unsigned>(reversed));
//   }


//   /********************************************************************************************
//    ** Skip ************************************************************************************
//   ********************************************************************************************/

//   if (jtok = obj["Skip"])
//   {
//     skip_pixels = jtok.getInt();
//     ALOG_INF(PSTR("Skip %u"), static_cast<unsigned>(skip_pixels));
//   }


//   /********************************************************************************************
//    ** Construct BusConfig *********************************************************************
//   ********************************************************************************************/

//   ALOG_INF(
//     PSTR("BusConfig[%d](type%d,pin0=%u,start%u,len%u,CO%u)"),
//     bus_index,
//     bus_type,
//     static_cast<unsigned>(pins[0]),
//     static_cast<unsigned>(start),
//     static_cast<unsigned>(count),
//     static_cast<unsigned>(ColourOrder)
//   );

// #ifdef ENABLE_DEVFEATURE_LIGHTING__DOUBLE_BUFFER

//   BusConfig new_config(
//     bus_type,
//     pins,
//     start,
//     count,
//     ColourOrder,
//     reversed,
//     skip_pixels,
//     RGBW_MODE_MANUAL_ONLY,
//     0,    // clock
//     true  // double buffer
//   );

// #else

//   BusConfig new_config(
//     bus_type,
//     pins,
//     start,
//     count,
//     ColourOrder,
//     reversed,
//     skip_pixels,
//     RGBW_MODE_MANUAL_ONLY
//   );

// #endif


//   /********************************************************************************************
//    ** Replace or append ***********************************************************************
//   ********************************************************************************************/

//   if (static_cast<size_t>(bus_index) < busConfigs.size())
//   {
//     busConfigs[bus_index] = std::move(new_config);

//     ALOG_INF(
//       PSTR("BusConfig replaced index=%d size=%u"),
//       bus_index,
//       static_cast<unsigned>(busConfigs.size())
//     );
//   }
//   else
//   {
//     busConfigs.emplace_back(std::move(new_config));

//     ALOG_INF(
//       PSTR("BusConfig appended index=%d size=%u"),
//       bus_index,
//       static_cast<unsigned>(busConfigs.size())
//     );
//   }

//   tkr_anim->doInitBusses = true;

//   ALOG_INF(PSTR("mInterfaceLight::parseJSONObject__BusConfig Finished"));
// }

void mInterfaceLight::parseJSONObject__BusConfig(JsonParserObject obj, int16_t bus_index_override)
{
  JsonParserToken jtok = 0;
  JsonParserToken jtok2 = 0;

  const size_t max_busses = WLED_MAX_BUSSES + WLED_MIN_VIRTUAL_BUSSES;

  int16_t bus_index = bus_index_override;

  if (bus_index < 0)
  {
    if (jtok = obj["Index"]) bus_index = jtok.getInt();
    else if (jtok = obj["BusIndex"]) bus_index = jtok.getInt();
  }

  if (bus_index < 0) bus_index = busConfigs.size();

  if ((bus_index < 0) || (static_cast<size_t>(bus_index) >= max_busses))
  {
    ALOG_ERR(PSTR("BusConfig invalid index %d, max=%u"), bus_index, static_cast<unsigned>(max_busses));
    return;
  }

  if (static_cast<size_t>(bus_index) > busConfigs.size())
  {
    ALOG_ERR(PSTR("BusConfig index gap index=%d size=%u"), bus_index, static_cast<unsigned>(busConfigs.size()));
    return;
  }

  uint16_t start = 0;
  uint16_t count = 10;
  int8_t bus_type = BUSTYPE_NONE;
  uint8_t reversed = 0;
  uint8_t ColourOrder = COL_ORDER_RGB;
  uint8_t pins[BUSCONFIG_MAX_PINS];
  uint8_t pin_count = 0;
  uint8_t skip_pixels = 0;

  memset(pins, 255, sizeof(pins));

  /********************************************************************************************
   ** BusType *********************************************************************************
  ********************************************************************************************/

  if (jtok = obj["BusType"])
  {
    if (jtok.isInt() || jtok.isUint()) bus_type = jtok.getInt();
    else if (jtok.isStr()) bus_type = Bus::getTypeIDbyName(jtok.getStr());
  }

  if (bus_type == BUSTYPE_NONE)
  {
    ALOG_ERR(PSTR("BusConfig[%d] invalid BusType"), bus_index);
    return;
  }

  ALOG_INF(PSTR("BusConfig[%d] bus_type=%d"), bus_index, bus_type);

  /********************************************************************************************
   ** Pin *************************************************************************************
  ********************************************************************************************/

  if (jtok2 = obj["Pin"])
  {
    if (jtok2.isInt() || jtok2.isUint())
    {
      const int pin = jtok2.getInt();
      if (pin < 0 || pin > 255) {
        ALOG_ERR(PSTR("BusConfig[%d] invalid Pin=%d"), bus_index, pin);
        return;
      }
      pins[0] = pin;
      pin_count = 1;
    }
    else if (jtok2.isArray())
    {
      JsonParserArray arrobj = jtok2;

      for (auto value : arrobj)
      {
        if (pin_count >= BUSCONFIG_MAX_PINS)
        {
          ALOG_ERR(PSTR("BusConfig[%d] Pin array too long, maximum=%u"), bus_index, BUSCONFIG_MAX_PINS);
          return;
        }

        const int pin = value.getInt();
        if (!(value.isInt() || value.isUint()) || pin < 0 || pin > 255) {
          ALOG_ERR(PSTR("BusConfig[%d] invalid Pin[%u]=%d (expected integer GPIO)"), bus_index, pin_count, pin);
          return;
        }
        pins[pin_count++] = pin;
      }
    }
  }

const size_t required_pin_count = Bus::getNumberOfPins(bus_type);
if (required_pin_count > BUSCONFIG_MAX_PINS) {
  ALOG_ERR(PSTR("BusConfig[%d] bus type unsupported in this build"), bus_index);
  return;
}
if (pin_count != required_pin_count)
{
  ALOG_ERR(
    PSTR("BusConfig[%d] requires %u pins, received %u"),
    bus_index,
    static_cast<unsigned>(required_pin_count),
    static_cast<unsigned>(pin_count)
  );
  return;
}

AddLog_Array(LOG_LEVEL_INFO, PSTR("pins"), pins, pin_count);
  /********************************************************************************************
   ** Start ***********************************************************************************
  ********************************************************************************************/

  if (jtok = obj["Start"]) start = jtok.getInt();

  /********************************************************************************************
   ** Length **********************************************************************************
  ********************************************************************************************/

  if (jtok = obj["Length"]) count = jtok.getInt();

  if (count == 0)
  {
    ALOG_ERR(PSTR("BusConfig[%d] Length cannot be zero"), bus_index);
    return;
  }

  /********************************************************************************************
   ** Colour order ****************************************************************************
  ********************************************************************************************/

  if (jtok = obj[PM_RGB_COLOUR_ORDER])
  {
    if (jtok.isStr()) ColourOrder = GetColourOrder_FromName(jtok.getStr());
  }

  /********************************************************************************************
   ** Reversed ********************************************************************************
  ********************************************************************************************/

  if (jtok = obj["Reversed"]) reversed = jtok.getInt();

  /********************************************************************************************
   ** Skip ************************************************************************************
  ********************************************************************************************/

  if (jtok = obj["Skip"]) skip_pixels = jtok.getInt();

  /********************************************************************************************
   ** Construct BusConfig *********************************************************************
  ********************************************************************************************/

  ALOG_INF(
    PSTR("BusConfig[%d](type=%d,pins=%u,start=%u,len=%u,CO=%u)"),
    bus_index,
    bus_type,
    static_cast<unsigned>(pin_count),
    static_cast<unsigned>(start),
    static_cast<unsigned>(count),
    static_cast<unsigned>(ColourOrder)
  );

#ifdef ENABLE_DEVFEATURE_LIGHTING__DOUBLE_BUFFER

  BusConfig new_config(
    bus_type,
    pins,
    start,
    count,
    ColourOrder,
    reversed,
    skip_pixels,
    RGBW_MODE_MANUAL_ONLY,
    0,
    true
  );

#else

  BusConfig new_config(
    bus_type,
    pins,
    start,
    count,
    ColourOrder,
    reversed,
    skip_pixels,
    RGBW_MODE_MANUAL_ONLY
  );

#endif

#ifdef USE_MODULE_LIGHTS_HUB75
  if (Bus::isHub75(bus_type)) {
    auto readGeometry = [&](const char* name, uint8_t& field) -> bool {
      JsonParserToken token = obj[name];
      if (!token) return true;
      if (!(token.isInt() || token.isUint()) || token.getInt() <= 0 || token.getInt() > 255) {
        ALOG_ERR(PSTR("BusConfig[%d] invalid HUB75 geometry field %s"), bus_index, name);
        return false;
      }
      field = token.getInt();
      return true;
    };
    auto& g = new_config.hub75;
    if (!readGeometry("PanelWidth", g.width) || !readGeometry("PanelHeight", g.height) ||
        !readGeometry("ChainLength", g.chainLength) || !readGeometry("Rows", g.rows) ||
        !readGeometry("Cols", g.cols) || !g.valid() ||
        unsigned(g.width) * g.height * g.chainLength != count) {
      ALOG_ERR(PSTR("BusConfig[%d] invalid HUB75 geometry or Length"), bus_index);
      return;
    }
    for (uint8_t i = 0; i < required_pin_count; ++i) {
      if (pins[i] >= MAX_GPIO_PIN) {
        ALOG_ERR(PSTR("BusConfig[%d] invalid HUB75 GPIO %u"), bus_index, pins[i]);
        return;
      }
      for (uint8_t j = 0; j < i; ++j) {
        if (pins[i] == pins[j]) {
          ALOG_ERR(PSTR("BusConfig[%d] duplicate HUB75 GPIO %u"), bus_index, pins[i]);
          return;
        }
      }
    }
  }
#endif

  if (static_cast<size_t>(bus_index) < busConfigs.size())
  {
    busConfigs[bus_index] = std::move(new_config);
    ALOG_INF(PSTR("BusConfig replaced index=%d size=%u"), bus_index, static_cast<unsigned>(busConfigs.size()));
  }
  else
  {
    busConfigs.emplace_back(std::move(new_config));
    ALOG_INF(PSTR("BusConfig appended index=%d size=%u"), bus_index, static_cast<unsigned>(busConfigs.size()));
  }

  tkr_anim->doInitBusses = true;

  ALOG_INF(PSTR("mInterfaceLight::parseJSONObject__BusConfig Finished"));
}

void mInterfaceLight::ClearBusConfigs(void)
{
  const size_t previous_size = busConfigs.size();

  busConfigs.clear();

  tkr_anim->doInitBusses = true;

  ALOG_INF(
    PSTR("BusConfig: cleared vector previous_size=%u current_size=%u"),
    static_cast<unsigned>(previous_size),
    static_cast<unsigned>(busConfigs.size())
  );
}



#include <ctype.h>  // for toupper

uint8_t mInterfaceLight::GetColourOrder_FromName(const char* c)
{
    if (!c) {
        ALOG_ERR(PSTR("INVALID ColourOrder nullptr"));
        return COL_ORDER_RGB;
    }

    size_t len = strlen(c);

    if (len < 3 || len > 5) {
        ALOG_ERR(PSTR("INVALID ColourOrder Length %d"), len);
        return COL_ORDER_RGB;
    }

    char chars[6] = {0};

    for (size_t i = 0; i < len; i++) {
        chars[i] = toupper((unsigned char)c[i]);
    }

    uint8_t colour_order = COL_ORDER_RGB;

    if      (chars[0] == 'R' && chars[1] == 'G' && chars[2] == 'B') colour_order = COL_ORDER_RGB;
    else if (chars[0] == 'G' && chars[1] == 'R' && chars[2] == 'B') colour_order = COL_ORDER_GRB;
    else if (chars[0] == 'B' && chars[1] == 'R' && chars[2] == 'G') colour_order = COL_ORDER_BRG;
    else if (chars[0] == 'R' && chars[1] == 'B' && chars[2] == 'G') colour_order = COL_ORDER_RBG;
    else if (chars[0] == 'B' && chars[1] == 'G' && chars[2] == 'R') colour_order = COL_ORDER_BGR;
    else if (chars[0] == 'G' && chars[1] == 'B' && chars[2] == 'R') colour_order = COL_ORDER_GBR;
    else {
        ALOG_ERR(PSTR("INVALID RGB ColourOrder \"%s\""), c);
        return COL_ORDER_RGB;
    }

    if (len >= 4) {
        if (chars[3] == 'W') {
            if (len == 4) {
                colour_order |= 0x20;
            } else if (chars[4] == 'C') {
                colour_order |= 0x40;
            } else {
                ALOG_ERR(PSTR("INVALID White ColourOrder \"%s\""), c);
            }
        } else if (chars[3] == 'C') {
            if (len == 4) {
                colour_order |= 0x10;
            } else {
                ALOG_ERR(PSTR("INVALID White ColourOrder \"%s\""), c);
            }
        } else {
            ALOG_ERR(PSTR("INVALID White ColourOrder \"%s\""), c);
        }
    }

    #ifdef ENABLE_LOG_LEVEL_COMMANDS
    ALOG_COM(PSTR("ColourOrder \"%s\" => 0x%02X"), c, colour_order);
    #endif

    return colour_order;
}


/******************************************************************************************************************
 * mInterfaceLight_Commands.cpp
*******************************************************************************************************************/


void mInterfaceLight::parse_JSONCommand(JsonParserObject obj)
{
  #ifdef ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION
  if (tkr_anim && tkr_anim->Installation_IsActive()) return;
  #endif

  char buffer[50];
  JsonParserToken jtok = 0; 
  int8_t tmp_id = 0;


  /**
   * BusConfig handling
   *
   * Array mode:
   *   - replacement mode
   *   - clears all existing busConfigs first
   *   - array index becomes bus index
   *
   * Object mode:
   *   - single bus update
   *   - uses optional "Index" / "BusIndex" if provided
   *   - otherwise appends to first free bus slot
   */
  if (jtok = obj["BusConfig"])
  {
    #ifdef USE_MODULE_LIGHTS_HUB75
    // The current ESP32-S3 DMA driver requires a reboot for physical reconfiguration.
    // Do not tear down a live HUB75 bus from a command.
    for (uint8_t i = 0; i < BusManager::getNumBusses(); ++i) {
      const Bus* bus = BusManager::getBus(i);
      if (bus && Bus::isHub75(bus->getType()) && bus->isOk()) {
        ALOG_ERR(PSTR("HUB75 BusConfig requires reboot with updated lighting template"));
        return;
      }
    }
    #endif
    if (jtok.isArray())
    {
      ALOG_INF(PSTR("BusConfig array detected, replacing existing bus config list"));

      ClearBusConfigs();

      JsonParserArray arrobj = jtok;

      uint8_t bus_i = 0;

      for (auto value : arrobj)
      {
        if (bus_i >= (WLED_MAX_BUSSES + WLED_MIN_VIRTUAL_BUSSES))
        {
          ALOG_WRN(
            PSTR("BusConfig array has more entries than supported, dropping index %d"),
            bus_i
          );
          break;
        }

        parseJSONObject__BusConfig(value.getObject(), bus_i);
        bus_i++;
      }
    }
    else if (jtok.isObject())
    {
      parseJSONObject__BusConfig(jtok.getObject(), -1);
    }
  }


  /**
   * @brief Master (previously global) shall control the final output, but per segment within animator can exist. 
   * Ie the true colour out is 
   * 
   * SetBrightnessOutput <= scale8( scale8(Raw255Colour, SegmentBrightness), MasterBrightness) 
   * 
   */
  if(jtok = obj[PM_BRIGHTNESS]){ // Range 0-100
    float value = mSupport::mapfloat(jtok.getFloat(), 0,100, 0,255); // Using float so sub 1% transition is possible
    CommandSet_Brt_255( (uint8_t)value );
    ALOG_COM(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS)), getBri_Global());
    data_buffer.isserviced++;
  }else
  if(jtok = obj[PM_BRIGHTNESS_255]){ // Range 0-255
    CommandSet_Brt_255( jtok.getInt() );
    ALOG_COM(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS)), getBri_Global());
    data_buffer.isserviced++;
  }


  if(jtok = obj[PM_BRIGHTNESS_RGB]){ // Range 0-100
    float value = mSupport::mapfloat(jtok.getFloat(), 0,100, 0,255); // Using float so sub 1% transition is possible
    CommandSet_Global_BrtRGB_255( (uint8_t)value );
    ALOG_INF(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS_RGB)), getBriRGB_Global());
    data_buffer.isserviced++;
  }else
  if(jtok = obj[PM_BRIGHTNESS_RGB_255]){ // Range 0-255
    CommandSet_Global_BrtRGB_255( jtok.getInt() );
    ALOG_COM(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS_RGB_255)), getBriRGB_Global());
    data_buffer.isserviced++;
  }


  if(jtok = obj[PM_BRIGHTNESS_CCT]){ // Range 0-100
    float value = mSupport::mapfloat(jtok.getFloat(), 0,100, 0,255); // Using float so sub 1% transition is possible
    CommandSet_Global_BrtCCT_255( (uint8_t)value );
    ALOG_COM(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS_CCT)), getBriCCT_Global());
    data_buffer.isserviced++;
  }else
  if(jtok = obj[PM_BRIGHTNESS_CCT_255]){ // Range 0-255
    CommandSet_Global_BrtCCT_255( jtok.getInt() );
    ALOG_COM(PSTR(D_LOG_PIXEL D_COMMAND_NVALUE_K(D_BRIGHTNESS_CCT_255)), getBriCCT_Global());
    data_buffer.isserviced++;
  }


  #ifdef ENABLE_FEATURE_LIGHTS__RUNTIME_BRIGHTNESS_MAXIMUM
  if(jtok = obj["BrightnessOverrideMax"]){
    uint8_t brt = jtok.getInt();
    ALOG_INF(PSTR("BrightnessOverrideMax set %d->%d"),brightness_maximum_override,brt);
    brightness_maximum_override = brt;
  }
  #endif

  if(jtok = obj[PM_LIGHTPOWER])
  {
    int8_t state = 0;
    if(jtok.isStr()){
      state = tkr_sup->GetStateNumber(jtok.getStr());
    }else
    if(jtok.isNum()){
      state = jtok.getInt(); 
    }
    ModifyStateNumberIfToggled(&state, light_power_state);
    CommandSet_LightPowerState(state);
    ALOG_COM( PSTR(D_LOG_LIGHT D_COMMAND_NVALUE_K(D_LIGHTPOWER)), light_power_state);
  }

  if(jtok = obj[PM_LIGHT].getObject()[PM_TIME_ON]){ // default to secs
    CommandSet_Auto_Time_Off_Secs(jtok.getInt());
    ALOG_COM( PSTR(D_LOG_LIGHT D_COMMAND_NVALUE_K(D_TIME_ON)), auto_off_settings.time_decounter_secs ); 
    data_buffer.isserviced++;
  }



  ALOG_DBM(PSTR("void mInterfaceLight::parse_JSONCommand(JsonParserObject obj)======================"));
  
}


void mInterfaceLight::CommandSet_Auto_Time_Off_Secs(uint16_t value){    
  auto_off_settings.time_decounter_secs = value;
}



void mInterfaceLight::CommandSet_LightPowerState(uint8_t state)
{

  ALOG_INF( PSTR(D_LOG_LIGHT D_COMMAND_NVALUE_K(D_LIGHTPOWER)), light_power_state);

  if(state == LIGHT_POWER_STATE_OFF_ID) // turn off
  {
    // CommandSet_Animation_Transition_Rate_Ms(10000);
    pSEGMENT_I(0).intensity = 255;    
    pSEGMENT_I(0).single_animation_override.time_ms =  pSEGMENT_I(0).single_animation_override_turning_off.time_ms; // slow turn on
    ALOG_INF(PSTR("Setting override for off %d"), pSEGMENT_I(0).single_animation_override.time_ms);
    tkr_anim->force_update();
    CommandSet_Brt_255(0);    
  }
  else
  if(state == 1) // turn on
  {

    // CommandSet_Animation_Transition_Time_Ms(1000);

    pSEGMENT_I(0).single_animation_override.time_ms = 1000; // slow turn on
    tkr_anim->force_update();


    // CommandSet_Animation_Transition_Rate_Ms(1000);
    // CommandSet_LightsCountToUpdateAsPercentage(100);
    
    CommandSet_Brt_255(255);

    //make sure both are set
    // CommandSet_Global_BrtRGB_255(255);
    // CommandSet_Global_BrtCCT_255(255);
    
    // CommandSet_PaletteID(10, 0);
    
    // CommandSet_Flasher_FunctionID(0 /**Add define later for "DEFAULT_EFFECT" */);//EFFECTS_FUNCTION__SOLID_COLOUR__ID);



  }

}


void mInterfaceLight::CommandSet_Brt_255(uint8_t brt_new)
{
    
  tkr_anim->force_update();
  
  #ifdef ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE
  if(brt_new > ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE)
  {
    ALOG_WRN(PSTR("Brightness %d limited to %d"), brt_new, ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE);
    brt_new = ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE;
  }
  #endif
  #ifdef ENABLE_FEATURE_LIGHTS__RUNTIME_BRIGHTNESS_MAXIMUM
  if(brightness_maximum_override)
  {
    ALOG_WRN(PSTR("Brightness %d limited to %d"), brt_new, brightness_maximum_override);
    brt_new = brt_new > brightness_maximum_override ? brightness_maximum_override : brt_new;
  }
  #endif
  
  setBriRGB_Global(brt_new);
  setBriCT_Global(brt_new);
  
  BusManager::setBrightness( getBriRGB_Global() ); // fix re-initialised bus' brightness

}

/******************************************************************************************************************************
*******************************************************************************************************************************
****************** BrtRGB *****************************************************************************************
*******************************************************************************************************************************
*******************************************************************************************************************************/

void mInterfaceLight::CommandSet_Global_BrtRGB_255(uint8_t bri, uint8_t segment_index)
{
  #warning "phase this out"

  #ifdef ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE
  if(bri > ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE) bri = ENABLE_FEATURE_LIGHTS__COMPILE_BRIGHTNESS_MAXIMUM_VALUE;
  #endif
  #ifdef ENABLE_FEATURE_LIGHTS__RUNTIME_BRIGHTNESS_MAXIMUM
  if(brightness_maximum_override)
  {
    ALOG_WRN(PSTR("Brightness limited to %d"), brightness_maximum_override);
    bri = bri > brightness_maximum_override ? brightness_maximum_override : bri;
  }
  #endif

  tkr_anim->force_update();
 


  _briRGB_Global = bri;
  setBriRGB_Global(bri);
  
}

/******************************************************************************************************************************
*******************************************************************************************************************************
****************** BrtCCT *****************************************************************************************
*******************************************************************************************************************************
*******************************************************************************************************************************/

void mInterfaceLight::CommandSet_Global_BrtCCT_255(uint8_t bri, uint8_t segment_index) 
{
  tkr_anim->force_update();
  
  setBriCT_Global(bri);
  #ifdef ENABLE_LOG_LEVEL_COMMANDS
  // ALOG_INF(PSTR(D_LOG_LIGHT D_COMMAND_NVALUE_K(D_BRIGHTNESS_CCT)), SEGMENT_I(segment_index).rgbcct_controller->getBrightnessCCT255());
  #endif // ENABLE_LOG_LEVEL_COMMANDS
}



/******************************************************************************************************************
 * mInterfaceLight_Web.cpp
*******************************************************************************************************************/



/******************************************************************************************************************
 * mInterfaceLight_ConstructJSON.cpp
*******************************************************************************************************************/


uint8_t mInterfaceLight::ConstructJSON_Settings(uint8_t json_level, bool json_appending){

  char buffer[30];
  
  JBI->Start();

  // JBI->Add_P(PM_TYPE, tkr_set->Settings.light_settings.type);

  // // JBI->Add_P(PM_PIXELS_UPDATE_PERCENTAGE, animation.transition.pixels_to_update_as_percentage);
  // #ifdef USE_MODULE_LIGHTS_ANIMATOR
  // JBI->Add_P(PM_PIXELS_UPDATE_NUMBER, tkr_anim->SEGMENT_I(0).transition.pixels_to_update_as_number);
  // #endif // USE_MODULE_LIGHTS_ANIMATOR

  return JBI->End();

}

/**
 * @brief Ovverview of what is being show regardless of animation/hardware.
 * I should be able to look here and get values needed for openhab/integration with other software
 * 
 * @param json_method 
 * @return uint8_t 
 */
uint8_t mInterfaceLight::ConstructJSON_State(uint8_t json_level, bool json_appending){

  // Active rgbcct palette used as scene

  char buffer[30];
  
  JBI->Start();  

    #ifdef ENABLE_DEVFEATURE_DEBUG_PWM_CHANNELS_MQTT
    telemetry__state__ifchanged.tRateSecs = 1; // force this to be 1 second for this debug message
    JBI->Array_Start("PWM_Channels_Read");
    for (uint8_t i = 0; i < 5; i++) {
      if (tkr_pins->PinUsed(GPIO_PWM1_ID, i)) 
      {
        JBI->Add(analogRead(tkr_pins->GetPin(GPIO_PWM1_ID, i)));
      }
    }
    JBI->Array_End();
    #endif  // ENABLE_DEVFEATURE_DEBUG_PWM_CHANNELS_MQTT


  return JBI->End();

}


#ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE_DEBUG_CONFIG
uint8_t mInterfaceLight::ConstructJSON_Debug_Module_Config(uint8_t json_level, bool json_appending){

  char buffer[30];
  
  JBI->Start();

  JBI->Object_Start("RgbcctController");
  
    // JBI->Object_Start("raw");
    //   JBI->Add("R", rgbcct_controller.R); 
    //   JBI->Add("G", rgbcct_controller.G); 
    //   JBI->Add("B", rgbcct_controller.B); 
    //   JBI->Add("WW", rgbcct_controller.WW); 
    //   JBI->Add("WC", rgbcct_controller.WC); 
    // JBI->Object_End();
    JBI->Object_Start("type");
    
    JBI->Add("R", tkr_anim->SEGMENT_I(0).hardware_element_colour_order.r); 
    JBI->Add("G", tkr_anim->SEGMENT_I(0).hardware_element_colour_order.g); 
    JBI->Add("B", tkr_anim->SEGMENT_I(0).hardware_element_colour_order.b); 
    JBI->Add("WW", tkr_anim->SEGMENT_I(0).hardware_element_colour_order.w); 
    JBI->Add("WC", tkr_anim->SEGMENT_I(0).hardware_element_colour_order.c); 


    JBI->Object_End();

    // JBI->Add("mPaletteI->active_scene_palette_id",mPaletteI->active_scene_palette_id);

  JBI->Object_End();


  if(tkr_anim->SEGMENT_I(0).palette_id == mPalette::PALETTELIST_VARIABLE_GENERIC_01__ID)
  {

    JBI->Array_AddArray("encoded", tkr_set->Settings.animation_settings.palette_encoded_users_colour_map, ARRAY_SIZE(tkr_set->Settings.animation_settings.palette_encoded_users_colour_map));

  }


  // JBI->Object_Start("singlecolour");
  //   JBI->Add_P(PM_R", mode_singlecolour.colour.R);
  //   JBI->Add_P(PM_G", mode_singlecolour.colour.G);
  //   JBI->Add_P(PM_B", mode_singlecolour.colour.B);
  //   JBI->Add_P(PM_WW", mode_singlecolour.colour.WW);
  //   JBI->Add_P(PM_WC", mode_singlecolour.colour.WC);
  //   JBI->Add_P(PM_WC", mode_singlecolour.colour.WC);
  // JBI->Object_End();
  // JBI->Object_Start("active_rgbcct_colour_p");
  //   JBI->Add_P(PM_R", active_rgbcct_colour_p->R);
  //   JBI->Add_P(PM_G", active_rgbcct_colour_p->G);
  //   JBI->Add_P(PM_B", active_rgbcct_colour_p->B);
  //   JBI->Add_P(PM_WW", active_rgbcct_colour_p->WW);
  //   JBI->Add_P(PM_WC", active_rgbcct_colour_p->WC);
  //   JBI->Add_P(PM_WC", active_rgbcct_colour_p->WC);
  // JBI->Object_End();

  // JBI->Array_AddArray("singlecolour", current_color, 5);   

  // JBI->Object_Start("fade");
  //   JBI->Add("running", fade.running);
  // JBI->Object_End();

  return JBI->End();

}
#endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE_DEBUG_CONFIG

#ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__BUS_CONFIG
uint8_t mInterfaceLight::ConstructJSON_Debug__BusConfig(uint8_t json_level, bool json_appending)
{

  JBI->Start();

  uint8_t length = BusManager::busses.size();

  for(uint8_t bus_i = 0; bus_i < length; bus_i++)
  {
    JBI->Object_Start_F("Bus%d", bus_i);
      
      Bus *bus = BusManager::getBus(bus_i);
      if (!bus || !bus->isOk()) break;

      JBI->Add("getLength", bus->getLength());
      JBI->Add("s", bus->_start);
      JBI->Add("l", bus->_len);

      uint8_t colour_order = bus->getColorOrder();
      JBI->Array_Start("CO");
        JBI->Add(GetColourOrderString(colour_order).c_str());// colour_order.red);
        // JBI->Add(colour_order.green);
        // JBI->Add(colour_order.blue);
        // JBI->Add(colour_order.white_cold);
        // JBI->Add(colour_order.white_warm);
      JBI->Array_End();

      JBI->Add("getType", (uint8_t)bus->getType());

      JBI->Add("getTypeName", bus->getTypeName());

      if(IS_BUSTYPE_DIGITAL(bus->getType()))
      {
        JBI->Add("interfaceType", bus->getInterfaceType()); 
      }

      uint8_t pins[BUSCONFIG_MAX_PINS] = {0};
      uint8_t pin_count = 0;
      pin_count = bus->getPins(pins);
      JBI->Array_Start("p");
      // JBI->Add(pin_count);
      for(uint8_t ii=0;ii<pin_count;ii++)
      {
        JBI->Add(pins[ii]);
      }
      JBI->Array_End();
#ifdef USE_MODULE_LIGHTS_HUB75
      Hub75Geometry g;
      if (bus->getHub75Geometry(g)) {
        JBI->Add("PanelWidth", g.width);
        JBI->Add("PanelHeight", g.height);
        JBI->Add("ChainLength", g.chainLength);
        JBI->Add("Rows", g.rows);
        JBI->Add("Cols", g.cols);
      }
#endif

    JBI->Object_End();
  }

  return JBI->End();

}
#endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__BUS_CONFIG


#ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__POWER_PROFILES
uint8_t mInterfaceLight::ConstructJSON_Debug__PowerProfiles(uint8_t json_level, bool json_appending)
{
  
  JBI->Start();

  // --- Active profile ---
  char name_buf[64];
  uint8_t active_idx = (g_led_profile_active_index < kLEDProfileCount) ? g_led_profile_active_index : 0;
  tkr_sup->GetTextIndexed_P(name_buf, sizeof(name_buf), active_idx, kLEDProfileNames);

  JBI->Object_Start("Active");
    JBI->Add("Index", active_idx);
    JBI->Add("Name",  name_buf);
  JBI->Object_End();

  // --- List of names ---
  JBI->Array_Start("List");
  for (uint8_t i = 0; i < kLEDProfileCount; i++) {
    tkr_sup->GetTextIndexed_P(name_buf, sizeof(name_buf), i, kLEDProfileNames);
    JBI->Add(name_buf);
  }
  JBI->Array_End();

  // kLEDProfileCount= 2;

  // --- Full Profiles ---
  JBI->Array_Start("Profiles");
  for (uint8_t i = 0; i < kLEDProfileCount; i++) {
    const LEDCurrentRequirements* p_prog =
      reinterpret_cast<const LEDCurrentRequirements*>(pgm_read_ptr(&g_led_profile_table[i]));

    LEDCurrentRequirements prof{};
    memcpy_P(&prof, p_prog, sizeof(prof));

    tkr_sup->GetTextIndexed_P(name_buf, sizeof(name_buf), i, kLEDProfileNames);

    JBI->Object_Start();
      JBI->Add("Index", i);
      JBI->Add("Name",  name_buf);

      JBI->Add("supply_v",             prof.supply_v);
      JBI->Add("rated_len_px",         (uint32_t)prof.rated_len_px);
      JBI->Add("I_idle_mA",            (uint32_t)prof.I_idle_mA);
      JBI->Add("I_standby", (uint32_t)prof.I_standby_mA_per_led);

      // k_mA_per100 (5)
      // JBI->Array_Start("k_mA_per100");
      //   JBI->Add((uint32_t)prof.k_mA_per100[0]);
      //   JBI->Add((uint32_t)prof.k_mA_per100[1]);
      //   JBI->Add((uint32_t)prof.k_mA_per100[2]);
      //   JBI->Add((uint32_t)prof.k_mA_per100[3]);
      //   JBI->Add((uint32_t)prof.k_mA_per100[4]);
      // JBI->Array_End();

      JBI->Add("k_full_mA_per100", (uint32_t)prof.k_full_mA_per100);

      // I_1ch_mA (4)
      // JBI->Array_Start("I_1ch_mA");
      //   JBI->Add((uint32_t)prof.I_1ch_mA[0]);
      //   JBI->Add((uint32_t)prof.I_1ch_mA[1]);
      //   JBI->Add((uint32_t)prof.I_1ch_mA[2]);
      //   JBI->Add((uint32_t)prof.I_1ch_mA[3]);
      // JBI->Array_End();

      // I_full_mA (4)
      JBI->Array_Start("I_full_mA");
        JBI->Add((uint32_t)prof.I_full_mA[0]);
        JBI->Add((uint32_t)prof.I_full_mA[1]);
        JBI->Add((uint32_t)prof.I_full_mA[2]);
        JBI->Add((uint32_t)prof.I_full_mA[3]);
      JBI->Array_End();

      JBI->Add("alpha_permille", (uint32_t)prof.alpha_permille);
    JBI->Object_End();
  }
  JBI->Array_End(); // Profiles

  return JBI->End();
}
#endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__POWER_PROFILES


/******************************************************************************************************************
 * mInterfaceLight_MQTT.cpp
*******************************************************************************************************************/


#ifdef USE_MODULE_NETWORK_MQTT

void mInterfaceLight::Telemetry_Init()
{

  struct telemetry_handler<mInterfaceLight>* ptr;  

  ptr = &telemetry__settings__teleperiod;
  ptr->tSavedLastSent = 0;
  ptr->flags.PeriodicEnabled = true;
  ptr->flags.SendNow = true;
  ptr->tRateSecs = tkr_mqtt->dt.configperiod_secs; 
  ptr->flags.topic_type = MQTT_TOPIC_TYPE_TELEPERIOD_ID;
  ptr->flags.json_level = JSON_LEVEL_DETAILED;
  ptr->key = PM_MQTT_HANDLER_POSTFIX_TOPIC_SETTINGS_CTR;
  ptr->ConstructJSON_function = &mInterfaceLight::ConstructJSON_Settings;
  telemetry_list.push_back(ptr);

  ptr = &telemetry__state__ifchanged;
  ptr->tSavedLastSent = 0;
  ptr->flags.PeriodicEnabled = true;
  ptr->flags.SendNow = true;
  ptr->tRateSecs = tkr_mqtt->dt.teleperiod_secs; 
  ptr->flags.topic_type = MQTT_TOPIC_TYPE_TELEPERIOD_ID;
  ptr->flags.json_level = JSON_LEVEL_DETAILED;
  ptr->key = PM_MQTT_HANDLER_POSTFIX_TOPIC__STATE__CTR;
  ptr->ConstructJSON_function = &mInterfaceLight::ConstructJSON_State;
  telemetry_list.push_back(ptr);
  
  #ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE_DEBUG_CONFIG
  ptr = &telemetry__debug_module_config__teleperiod;
  ptr->tSavedLastSent = 0;
  ptr->flags.PeriodicEnabled = true;
  ptr->flags.SendNow = true;
  ptr->tRateSecs = 1; 
  ptr->flags.topic_type = MQTT_TOPIC_TYPE_TELEPERIOD_ID;
  ptr->flags.json_level = JSON_LEVEL_DETAILED;
  ptr->key = PM_MQTT_HANDLER_POSTFIX_TOPIC__DEBUG_MODULE_CONFIG__CTR;
  ptr->ConstructJSON_function = &mInterfaceLight::ConstructJSON_Debug_Module_Config;
  telemetry_list.push_back(ptr);
  #endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE_DEBUG_CONFIG

  
  #ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__BUS_CONFIG
  ptr = &telemetry__debug_bus_config__teleperiod;
  ptr->tSavedLastSent = 0;
  ptr->flags.PeriodicEnabled = true;
  ptr->flags.SendNow = true;
  ptr->tRateSecs = 120; 
  ptr->flags.topic_type = MQTT_TOPIC_TYPE_TELEPERIOD_ID;
  ptr->flags.json_level = JSON_LEVEL_DETAILED;
  ptr->key = PM_MQTT_HANDLER_POSTFIX_TOPIC__DEBUG_BUS_CONFIG__CTR;
  ptr->ConstructJSON_function = &mInterfaceLight::ConstructJSON_Debug__BusConfig;
  telemetry_list.push_back(ptr);
  #endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE_DEBUG_CONFIG

  
  #ifdef ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__POWER_PROFILES
  ptr = &telemetry__debug_power_profiles__teleperiod;
  ptr->tSavedLastSent = 0;
  ptr->flags.PeriodicEnabled = true;
  ptr->flags.SendNow = true;
  ptr->tRateSecs = 1; 
  ptr->flags.topic_type = MQTT_TOPIC_TYPE_TELEPERIOD_ID;
  ptr->flags.json_level = JSON_LEVEL_DETAILED;
  ptr->key = PM_MQTT_HANDLER_POSTFIX_TOPIC__DEBUG_POWER_PROFILES__CTR;
  ptr->ConstructJSON_function = &mInterfaceLight::ConstructJSON_Debug__PowerProfiles;
  telemetry_list.push_back(ptr);
  #endif // ENABLE_DEBUG_FEATURE_MQTT__LIGHTS_INTERFACE__POWER_PROFILES


} 

/**
 * @brief Set flag for all telemetryhandlers to send
 * */
void mInterfaceLight::MQTTHandler_RefreshAll()
{
  for(auto& handle:telemetry_list){
    handle->flags.SendNow = true;
  }
}

/**
 * @brief Update 'tRateSecs' with shared teleperiod
 * */
void mInterfaceLight::MQTTHandler_Rate()
{
  for(auto& handle:telemetry_list){
    if(handle->topic_type == MQTT_TOPIC_TYPE_TELEPERIOD_ID)
      handle->tRateSecs = tkr_mqtt->dt.teleperiod_secs;
    if(handle->topic_type == MQTT_TOPIC_TYPE_IFCHANGED_ID)
      handle->tRateSecs = tkr_mqtt->dt.ifchanged_secs;
  }
}

/**
 * @brief MQTTHandler_Sender
 * */
void mInterfaceLight::MQTTHandler_Sender()
{    
  for(auto& handle:telemetry_list){
    tkr_mqtt->MQTTHandler_Command_UniqueID(*this, GetModuleUniqueID(), handle);
  }
}

#endif// USE_MODULE_NETWORK_MQTT


#endif // USE_DRIVER
