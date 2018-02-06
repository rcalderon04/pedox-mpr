/* 
* DATE_TIME.h
*
* Created: 3/1/2016 3:01:33 PM
* Author: rcalderon
*/


#ifndef __DATE_TIME_H__
#define __DATE_TIME_H__

#include "rtc_calendar.h"
#include "rtc_calendar_interrupt.h"
#include "power.h"
#include "reset.h"
#include "system_interrupt.h"
#include "pinmux.h"

// CONFIG, FALSE if deployed
#define RUN_DURING_DEBUG	true

/*
 * Interface module (wrapper) for SAM0 ASF RTC
 * uses RTC Calender mode
*/
class DATE_TIME
{
//variables
public:
	
protected:
private:

	struct rtc_module rtc_instance;
	struct rtc_calendar_time rtcc;
	struct rtc_calendar_alarm_time alarm;
	
//functions
public:
	static void (*callbacks[RTC_NUM_OF_ALARMS])();

	DATE_TIME();
	~DATE_TIME();
	void init();
	void configure_rtc_calendar(void);
	void setTime(struct rtc_calendar_time *time);
	void setTime (const char* date, const char* time);
	void getTime(struct rtc_calendar_time *time);
	
	void setAlarm(struct rtc_calendar_alarm_time *alarm, rtc_calendar_alarm_mask alarm_mask);
	int getAlarm(struct rtc_calendar_alarm_time *alarm);
	void attachInterrupt(void (*isr)());
	void detachInterrupt(void);
	
protected:
private:
	int date_already_set (void);
	DATE_TIME( const DATE_TIME &c );
	DATE_TIME& operator=( const DATE_TIME &c );

}; //DATE_TIME

#endif //__DATE_TIME_H__
