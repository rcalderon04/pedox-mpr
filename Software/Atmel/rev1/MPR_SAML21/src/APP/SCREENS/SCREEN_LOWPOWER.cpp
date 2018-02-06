/* 
* SCREEN_LOWPOWER.cpp
*
* Created: 6/10/2016 2:46:52 PM
* Author: rcalderon
*/


#include "SCREEN_LOWPOWER.h"
#include "display.h"

void SCREEN_LOWPOWER::Show(void){
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,0);
	FTImpl.Clear();
	FTImpl.SaveContext();
	FTImpl.RestoreContext();
	
	FTImpl.Tag((uint8_t)TAG_POWERUP);
	FTImpl.Cmd_Button(0, 0, 320, 240, 23, 0, "Display On");
	
	FTImpl.Display();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}
void SCREEN_LOWPOWER::ProcessIncomingTouch(uint8_t tag) {

	switch (tag){
		case (TAG_POWERUP):
			// POWERED DOWN, all we can do is power up
			setActiveScreen(ACTIVE_HOME_SCREEN);
			
			taskResume_Display();
			
			setDisplayPowerState(true);
			break;
	}
	
}
