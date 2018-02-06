/* 
* SCREEN_KEYPAD_SET.h
*
* Created: 6/15/2016 11:48:27 AM
* Author: rcalderon
*/


#ifndef __SCREEN_KEYPAD_SET_H__
#define __SCREEN_KEYPAD_SET_H__

#include "DISP_SCREEN.h"

class SCREEN_KEYPAD_SET : public DISP_SCREEN
{
	//functions
	public:
	void Show(void);
	void ProcessIncomingTouch(uint8_t tag);
	//void setBacklight(uint16_t value);
	//void setBacklight(uint8_t value);
	private:
		void numberHandler(char *num);
}; //SCREEN_KEYPAD_SET

#endif //__SCREEN_KEYPAD_SET_H__
