/*
* DATE_TIME.cpp
*
* Created: 3/1/2016 3:01:33 PM
* Author: rcalderon
*/


#include "DATE_TIME.h"

extern struct rtc_module *_rtc_instance[RTC_INST_NUM];             //<-- implemented in ASF's RTCCalendar interrupt file. Makes the ASF RTC callbacks work properly

// default constructor
DATE_TIME::DATE_TIME()
{
} //DATE_TIME

// default destructor
DATE_TIME::~DATE_TIME()
{
} //~DATE_TIME

void DATE_TIME::init()
{
	// Configure PIN 64 for VBAT operation
	struct system_pinmux_config vbatConfig;
	
	system_pinmux_get_config_defaults(&vbatConfig);
	
	vbatConfig.mux_position = PIN_PB03H_SUPC_VBAT;
	
	system_pinmux_pin_set_config(PIN_PB03H_SUPC_VBAT, &vbatConfig);
	
	// Enable Automatic VBat Power Switch
	struct system_battery_backup_power_switch_config bbpsconf;
	
	system_battery_backup_power_switch_get_config_defaults(&bbpsconf);
	
	bbpsconf.battery_power_switch = SYSTEM_BATTERY_POWER_SWITCH_AUTOMATIC;
	
	bbpsconf.wake_enabled = false;          // <--- don't think incubator needs this
	
	system_battery_backup_power_switch_set_config(&bbpsconf);
	
	this->configure_rtc_calendar();
	
}

//void DATE_TIME::attachAlarm(void *(callback))
//{
	//
//}

static uint8_t conv2d(const char* p) {
	uint8_t v = 0;
	if ('0' <= *p && *p <= '9')
	v = *p - '0';
	return 10 * v + *++p - '0';
}

void DATE_TIME::configure_rtc_calendar(void)
/*
*
*/
{

	//struct rtc_calendar_time time;
	//rtc_calendar_get_time(&_rtc_instance[0],&time);
	//system_interrupt_enable(SYSTEM_INTERRUPT_MODULE_RTC);
	
	if (!date_already_set())
	{
		/* Initialize RTC in calendar mode. */
		//! [set_conf]
		struct rtc_calendar_config config_rtc_calendar;
		//! [set_conf]
		//! [get_default]
		rtc_calendar_get_config_defaults(&config_rtc_calendar);
		//! [get_default]

		//! [time_struct]
		//struct rtc_calendar_time alarm;
		//rtc_calendar_get_time_defaults(&alarm);
		//alarm.year   = 2013;
		//alarm.month  = 1;
		//alarm.day    = 1;
		//alarm.hour   = 0;
		//alarm.minute = 0;
		//alarm.second = 4;
		//! [time_struct]

		//! [set_config]
		config_rtc_calendar.clock_24h     = true;
		//config_rtc_calendar.alarm[0].time = alarm;
		//config_rtc_calendar.alarm[0].mask = RTC_CALENDAR_ALARM_MASK_YEAR;
		//! [set_config]

		
		// disable RTC while setting CLOCK source
		//rtc_calendar_disable(&rtc_instance);
		
		//! [init_rtc]
		rtc_calendar_init(&rtc_instance, RTC, &config_rtc_calendar);
		//! [init_rtc]

		//! [enable]
		rtc_calendar_enable(&rtc_instance);
		//! [enable]
		
		// Calender unsynchronized
		// Use compiler time
		// This is compile time of THIS file
		// 
		this->setTime(__DATE__,__TIME__);
		printf("setting clock: %s ___ %s\n",__DATE__,__TIME__);
	}
	
	if (RUN_DURING_DEBUG)
		// RUN DURING DEBUG
		RTC->MODE2.DBGCTRL.bit.DBGRUN = 1;
	
	// trying Frequency correction
	//rtc_calendar_frequency_correction(&rtc_instance,-127);
	
}

void DATE_TIME::setTime(struct rtc_calendar_time *time)
{
	rtc_calendar_set_time(&rtc_instance,time);
}

void DATE_TIME::setTime (const char* date, const char* time) 
/*
 *	Use COMPILER TIME to set date time
 */
{
	// sample input: date = "Dec 26 2009", time = "12:34:56"
	uint8_t yOff = conv2d(date + 9);
	// Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec
	uint8_t m;
	
	switch (date[0]) {
		case 'J': m = date[1] == 'a' ? 1 : m = date[2] == 'n' ? 6 : 7; break;
		case 'F': m = 2; break;
		case 'A': m = date[2] == 'r' ? 4 : 8; break;
		case 'M': m = date[2] == 'r' ? 3 : 5; break;
		case 'S': m = 9; break;
		case 'O': m = 10; break;
		case 'N': m = 11; break;
		case 'D': m = 12; break;
	}
	uint8_t d = conv2d(date + 4);
	uint8_t hh = conv2d(time);
	uint8_t mm = conv2d(time + 3);
	uint8_t ss = conv2d(time + 6);
	
	struct rtc_calendar_time Time;
	Time.year   = yOff + 2000;
	Time.month  = m;
	Time.day    = d;
	Time.hour   = hh;
	Time.minute = mm;
	Time.second = ss;
	
	rtc_calendar_set_time(&rtc_instance,&Time);
	
	printf("setting clock: %s ___ %s\r\n",date,time);
}

void DATE_TIME::getTime(struct rtc_calendar_time *time)
{
	rtc_calendar_get_time(&rtc_instance,time);
}

int DATE_TIME::getAlarm(struct rtc_calendar_alarm_time *alarm)
{
	status_code res = rtc_calendar_get_alarm(&rtc_instance, alarm,RTC_CALENDAR_ALARM_0);
	return int(res);
}

void DATE_TIME::setAlarm(struct rtc_calendar_alarm_time *alarm, rtc_calendar_alarm_mask alarm_mask)
{

	//! [alarm_mask]
	alarm->mask = alarm_mask;
	//! [alarm_mask]

	//! [set_alarm]
	//alarm.time.second += 5;
	//alarm.time.second = alarm.time.second % 60;

	rtc_calendar_set_alarm(&rtc_instance, alarm, RTC_CALENDAR_ALARM_0);
	//! [set_alarm]
}

void DATE_TIME::attachInterrupt(void (*isr)())
{
	//! [reg_callback]
	rtc_calendar_register_callback(&rtc_instance, isr, RTC_CALENDAR_CALLBACK_ALARM_0);
	//! [reg_callback]
	//! [en_callback]
	rtc_calendar_enable_callback(&rtc_instance, RTC_CALENDAR_CALLBACK_ALARM_0);
	
	// store for later
	//callbacks[RTC_CALENDAR_CALLBACK_ALARM_0] = isr;
}

void DATE_TIME::detachInterrupt()
{
	rtc_calendar_disable_callback(&rtc_instance,RTC_CALENDAR_CALLBACK_OVERFLOW);
}

int DATE_TIME::date_already_set()
{
	
	// Re-build basics of rtc_instance structure (since after a reset it is lost!)
	rtc_instance.hw = RTC;
	rtc_instance.clock_24h = true;

	struct rtc_calendar_time tempTime;
	rtc_calendar_get_time(&rtc_instance,&tempTime);
	// play a trick to re-register ASF's ISR after "cold-boot"
	_rtc_instance[0] = &rtc_instance;
	system_interrupt_enable(SYSTEM_INTERRUPT_MODULE_RTC);

	if (SYSTEM_RESET_CAUSE_SOFTWARE == system_get_reset_cause())
		return 0;
		
	// 0 == unset, 2000 == default
	if (tempTime.year == 2000 || tempTime.year == 0)
		return 0;
	
	return 1;
}