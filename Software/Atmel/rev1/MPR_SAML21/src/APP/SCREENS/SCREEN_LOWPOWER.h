/* 
* SCREEN_LOWPOWER.h
*
* Created: 6/10/2016 2:46:53 PM
* Author: rcalderon
*/


#ifndef __SCREEN_LOWPOWER_H__
#define __SCREEN_LOWPOWER_H__

#include "DISP_SCREEN.h"

class SCREEN_LOWPOWER : public DISP_SCREEN
{
//functions
	public:
		void Show(void);
		void ProcessIncomingTouch(uint8_t tag);
		
}; //SCREEN_LOWPOWER

#endif //__SCREEN_LOWPOWER_H__
