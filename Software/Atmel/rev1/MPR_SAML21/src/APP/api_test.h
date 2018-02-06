/*
 * api_test.h
 *
 * Created: 3/17/2016 8:17:14 AM
 *  Author: rcalderon
 */ 


#ifndef API_TEST_H_
#define API_TEST_H_

#include "DATE_TIME.h"

static void test_RTC(DATE_TIME *rtc)
{
	struct rtc_calendar_time time;
	
	rtc->init();
	//rtc_calendar_set_time(&rtc_instance, &time);
	while (1)
	{
		rtc->getTime(&time);
		//rtc_calendar_get_time(&rtc_instance,&time);
		printf("\n%d/%d/%d %d:%d:%d\n",time.month,time.day,time.year,time.hour,time.minute,time.second);
		delay_ms(100);
	}
}


#endif /* API_TEST_H_ */