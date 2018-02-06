/* 

*/


#ifndef __SCREEN_HOME_FULL_H__
#define __SCREEN_HOME_FULL_H__

#include "DISP_SCREEN.h"


class SCREEN_HOME_FULL : public DISP_SCREEN
{
	//functions
	public:
		void Show(void);
		void ProcessIncomingTouch(uint8_t tag);

}; //scrn_homescreen

#endif //__SCRN_HOMESCREEN_H__
