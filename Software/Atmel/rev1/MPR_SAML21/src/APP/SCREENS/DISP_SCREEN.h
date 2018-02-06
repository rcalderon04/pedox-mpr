/* 
* DISP_SCREEN.h
*
* Created: 3/21/2016 8:30:36 AM
* Author: sghionea
*/


#ifndef __DISP_SCREEN_H__
#define __DISP_SCREEN_H__

//#include "display.h"
//#include "FT_VM800P43_50.h"
#include "FT_VM800B35.h"
extern FT800IMPL_SPI FTImpl;
//#include "IncubatorAppData.h"

//#define STR_TRUE = "TRUE";
//#define STR_FALSE = "TRUE";

const char STR_TRUE[] = "TRUE";
const char STR_FALSE[] = "FALSE";

class DISP_SCREEN
{
protected:
	static char strbuffer[64];		//<-- general purpose string buffer to be used by all screens for formatting, etc!!
	static const uint16_t TOGGLE_TRUE_VAL = 0xFFFF;
	static const uint16_t TOGGLE_FALSE_VAL = 0x0000;
	
//functions
public:
	//virtual ~DISP_SCREEN(){}
	virtual void Activated() {};
	virtual void Show() {};
	virtual void ProcessIncomingTouch(uint8_t tag) {};
		
protected:
	inline static uint16_t toggle_widget_boolean_helper_getValue(bool val)	{
		if(val)
			return TOGGLE_TRUE_VAL;
		else
			return TOGGLE_FALSE_VAL;
	}
	
	inline static const char* text_boolean_helper_get_truefalse_string(bool val)	{
		if(val)
			return STR_TRUE;
		else
			return STR_FALSE;
	}
	
	inline static uint32_t text_boolean_coloring(bool value)	{
		if(value)
			return COLOR_RGB(0x00,0xFF,0x00);
		else
			return COLOR_RGB(0xFF,0x00,0x00);
	}

}; //DISP_SCREEN

#endif //__DISP_SCREEN_H__
