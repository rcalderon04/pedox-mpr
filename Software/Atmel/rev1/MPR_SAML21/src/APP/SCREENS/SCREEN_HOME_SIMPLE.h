/* 
* SCREEN_HOME_SIMPLE.h
*
* Created: 7/1/2016 12:14:57 PM
* Author: rcalderon
*/


#ifndef __SCREEN_HOME_SIMPLE_H__
#define __SCREEN_HOME_SIMPLE_H__

#include "DISP_SCREEN.h"

//#define RES_PIX_MAX_HEIGHT				2624
//#define RES_PIX_MIN_HEIGHT				192
//#define RES_PIX_RANGE					RES_PIX_MAX_HEIGHT - RES_PIX_MIN_HEIGHT

const uint16_t RES_PIX_MAX_HEIGHT		= 2624;
const uint16_t RES_PIX_MIN_HEIGHT		= 192;
const uint16_t RES_PIX_RANGE			= RES_PIX_MAX_HEIGHT - RES_PIX_MIN_HEIGHT;

// Macros
#define SET_COLOR_GREEN					FTImpl.ColorRGB(44, 194, 64);
#define SET_COLOR_RED					FTImpl.ColorRGB(255,15,7);

const float RES_LOW_INDICATION_VALUE	= 0.25;

class SCREEN_HOME_SIMPLE: public DISP_SCREEN
{
	//functions
	public:
	void Show(void);
	void ProcessIncomingTouch(uint8_t tag);

}; //SCREEN_HOME_SIMPLE

#endif //__SCREEN_HOME_SIMPLE_H__
