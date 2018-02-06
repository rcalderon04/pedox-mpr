/* 
* SCREEN_CLOCKSET.h
*
* Created: 3/21/2016 11:21:01 AM
* Author: sghionea
*/


#ifndef __SCREEN_CLOCKSET_H__
#define __SCREEN_CLOCKSET_H__

#include "DISP_SCREEN.h"
#include "API.h"
#include <asf.h>

class SCREEN_CLOCKSET : public DISP_SCREEN
{
//variables
public:
	//rtc_calendar_time rtc_time_for_setting;
	tmElements_t rtc_time_for_setting;
protected:
private:

//functions
public:
	void Activated();
	void Show();
	void ProcessIncomingTouch(uint8_t tag);
protected:
private:


}; //SCREEN_CLOCKSET

#endif //__SCREEN_CLOCKSET_H__
