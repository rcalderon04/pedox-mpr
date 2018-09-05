/* 
* SCREEN_SETTINGS.h
*
* Created: 3/22/2016 12:51:41 PM
* Author: rcalderon
*/


#ifndef __SCREEN_SETTINGS_H__
#define __SCREEN_SETTINGS_H__

#include "DISP_SCREEN.h"

class SCREEN_SETTINGS : public DISP_SCREEN
{
	//functions
	public:
		void Show(void);
		void ProcessIncomingTouch(uint8_t tag);
		//void setBacklight(uint16_t value);
		//void setBacklight(uint8_t value);
		
		uint8_t backlight = 25;
	private:
		uint16_t screen_tgle_state = 0xFFFF;	
		uint16_t local_rec_tgle_state = 0xFFFF;
}; //SCREEN_SETTINGS

#endif //__SCREEN_SETTINGS_H__
