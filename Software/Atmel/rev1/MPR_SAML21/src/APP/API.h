/*
 * API.h
 *
 * Created: 2/29/2016 3:33:50 PM
 *  Author: rcalderon
 */ 


#ifndef API_H_
#define API_H_

#include "AppData.h"
#include "SD_DATA_LOGGER.h"
//#include "DATE_TIME.h"
#include "HW_ZEPHYR.h"
#include "DS323RTC.h"
#include "SHT31.h"
#include "EXT_COMM.h"
#include "L21_ADC.h"
#include "EEPROM_INTERFACE.h"
//#include "COMM.h"

#include "alarm.h"
#include "command_set.h"
#include "HDLC.h"
#include "state_machine.h"

#include "conf_pinout.h"
#include "conf_example.h"
#include "conf_extint.h"
#include "conf_gpio.h"
#include "conf_board.h"
#include "api_test.h"


#include <math.h>
#include <arm_math.h>
#include <string>
#include <vector>

//#define MID_PWR_CTRL					PIN_PA16

				
// RTC for external reference
//extern DATE_TIME rtc;

extern DS3232RTC dsRTC;

extern SHT31 sht;
extern SHT31 compressor_enviro;

//extern L21_ADC adc19;
extern L21_ADC adc;

extern HW_ZEPHYR flowMeter;

extern EXT_COMM cdc_uart;





//struct DATE_TIME
//{
	//uint16_t YEAR;
	//uint8_t MONTH;
	//uint8_t DAY;
	//uint8_t WEEK;
	//uint8_t HOUR;
	//uint8_t MINUTE;
	//uint8_t SECOND;	
//};
//void (*touchscreenTagReceiver) (uint8_t tag);

#if (MPR_VERSION_CONFIG == 111)
uint8_t check_for_technical_alarms();
uint8_t check_for_warning_alarms();
uint8_t create_user_notification();

#endif 


void init_app();
void config_led();
void config_gpio();
void config_wdt();
void config_supply_manager();
void reset_notify(void);
void simple_app(void);
void acquireLogCallback(void);

uint8_t parseConfigFile(char *filePath, char *key,char (&buf)[50]);

void set_alarm_state(enum alarm_state);

void set_alarm();

void buzzer_ctrl(int divisor);

void set_airsep_alarm_state(enum alarm_state);

void set_reservoir_size(float resVolume);

void test_rtc_callback();
void rtc_alarm_callback();

void config_adc(void);

void update_adc_reference(uint16_t numsamples);
float read_adc(uint8_t ch);
float read_adc(uint8_t ch, uint16_t numsamples);
float read_adc_current(uint8_t ch);

uint8_t check_for_alarms();
void checkVAC(void);
void vacLogicCallback(void);

void eval_state();
void set_state(state_machine_t mpr_state);
void set_power_state(power_state p);

void updateTimestamp(tmElements_t *time);

void touchScreenHandler(uint8_t tag);

void usart_asyc_read(EXT_COMM *cdc_uart);
void usart_write_callback(struct usart_module *const usart_module);
void usart_read_callback(struct usart_module *const usart_module);

uint8_t comm_handler(std::vector<uint8_t> buffer);
uint8_t comm_handler(volatile uint8_t *buffer);
void hdlc_command_router(const uint8_t *framebuffer, uint16_t framelength);

void send_character(uint8_t data);

void command_particle_to_sleep();

uint8_t command_timesync(const char *d,const char *t,uint16_t framelength);

uint8_t command_reset(void);
uint8_t command_set_local_recording(uint8_t status);

uint8_t command_error(void);

int write_app_data_to_particle(char * buff);
int write_app_data_to_particle(char * buff, tmElements_t sysTime);

int write_csv(APP_DATA);
void write_csv(char *dataArray);

float conv_adc_to_p(float adc_val, float conv_factor);
float conv_adc_to_o2(float adc_val,float conv_factor);
float conv_adc_to_batt(float adc_val, float conv_factor);
float conv_adc_to_amps(float adc_val, float conv_factor);

float running_average(float val);
void irms_running_average(float M, AC_LOAD *ac_rms);

void free_i2c();

bool fill_rate_calc(float M,bool refresh, time_t tElement);
bool fill_rate_calc(float M,bool refresh);
float fill_slope_calc(float M,uint8_t cmd);



#endif /* API_H_ */