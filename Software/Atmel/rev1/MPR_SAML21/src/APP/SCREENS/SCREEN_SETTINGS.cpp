/* 
* SCREEN_SETTINGS.cpp
*
* Created: 3/22/2016 12:51:41 PM
* Author: rcalderon
*/


#include "SCREEN_SETTINGS.h"
#include "display.h"
#include "conf_board.h"

// Macros
#define LED_MAX									128
#define LED_MIN									0
#define SET_BACKLIGHT(x)						(uint8_t)(LED_MAX/100 * x)		

void SCREEN_SETTINGS::Show(void)
{
	
	FTImpl.DLStart();
	FTImpl.Clear(1, 1, 1);
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0, 0, 0);
	FTImpl.Clear(1, 1, 1);
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(70, 33, 28, FT_OPT_CENTER, "Brightness");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.Cmd_FGColor(0xFFFFFF);
	FTImpl.Cmd_BGColor(0x002040);
	FTImpl.Cmd_Track(151,19,163,29,TAG_SETTINGS_BRTS_SLDR);
	FTImpl.Tag(TAG_SETTINGS_BRTS_SLDR);
	FTImpl.Cmd_Slider(154,28,153,10,0,backlight,100);
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_BGColor(0x002040);
	FTImpl.Tag(TAG_SETTINGS_DETAIL_TGLE);
	char buf[5];
	if (screen_tgle_state){
		 sprintf(buf,"OFF");
	}else{
		sprintf(buf,"ON");
	}	
	FTImpl.Cmd_Toggle(189, 63, 70, 27, 0, screen_tgle_state, buf);
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(70, 70, 28, FT_OPT_CENTER, "Show Details");
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_BGColor(0x002040);
	FTImpl.Tag(TAG_SETTINGS_SD_REC_TGLE);
	//char buf[5];
	if (data.local_recording_status){
		sprintf(buf,"ON");
		local_rec_tgle_state = 0;
		}else{
		sprintf(buf,"OFF");
		local_rec_tgle_state = 0xFFFF;
	}
	FTImpl.Cmd_Toggle(189, 103, 70, 27, 0, local_rec_tgle_state, buf);
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(80,110,28, FT_OPT_CENTER, "Local Recording");
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_SETTINGS_TO_SETCLOCK);
	FTImpl.Cmd_Button(196, 200, 60, 36, 26, 0, "Set Clock");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_BACKBUTTON);
	FTImpl.Cmd_Button(5, 200, 54, 36, 26, 0, "BACK");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	
	/* REMOVED in VERSION rc-5
	
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_SETTINGS_TO_TOUCHCAL);
	FTImpl.Cmd_Button(133, 200, 60, 36, 26, 0, "Calibrate");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_SETTINGS_TO_SETRESORVOIR);
	FTImpl.Cmd_Button(70, 200, 60, 36, 26, 0, "Set Tank");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	*/
	
	FTImpl.Tag((uint8_t)TAG_POWERDOWN);
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Cmd_Button(259, 200, 60, 36, 26, 0, "Sleep");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(186, 186, 28, FT_OPT_CENTER, "Version");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(313, 186, 28, FT_OPT_CENTERY | FT_OPT_RIGHTX, MPR_VERSION);
	FTImpl.RestoreContext();
	
	
	FTImpl.Display();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
	
}

void SCREEN_SETTINGS::ProcessIncomingTouch(uint8_t tag)
{
	uint32_t traceReg, traceTag;
	float traceValue;
	uint8_t bLight;
	
	switch(tag)	{
		case TAG_BACKBUTTON:
			setActiveScreen(ACTIVE_HOME_SCREEN);
			taskResume_Display();
			break;
		case TAG_SETTINGS_TO_SETCLOCK:
			LPR_CLOCKSET_SCREEN.Activated();
			setActiveScreen(&LPR_CLOCKSET_SCREEN);
			taskResume_Display();
			break;
		case TAG_SETTINGS_DETAIL_TGLE:
			if (!screen_tgle_state) {
				// Engineering screen is active, switch
				ACTIVE_HOME_SCREEN = &LPR_SIMPLE_HOME_SCREEN;
				screen_tgle_state = 0xFFFF;
			}else {
				ACTIVE_HOME_SCREEN = &LPR_HOME_SCREEN;
				screen_tgle_state = 0;
			}
			taskResume_Display();
			break;
		case TAG_SETTINGS_SD_REC_TGLE:
			command_set_local_recording(!data.local_recording_status);
			taskResume_Display();
			break;
		case TAG_SETTINGS_BRTS_SLDR:
			// lower 8 bits are TAG, upper 16 bits are TRACKED VALUE
			traceReg = FTImpl.Read32(REG_TRACKER);
			if (traceReg != 0){
				traceTag = traceTag & 0xff;
				traceValue = traceReg >> 16; 
				// transform to [0,100]
				bLight = traceValue / 65536 * 100;
				display_set_backlight(bLight);
			
				// Try, redraw screen with updated SLIDER value
				taskResume_Display();
			}
			break;
		case TAG_SETTINGS_TO_SETRESORVOIR:
			/*
			setActiveScreen(&LPR_SETRES_SCREEN);
			taskResume_Display();
			*/
			break;
		case TAG_POWERDOWN:
			setActiveScreen(&LPR_LOWPOWER_SCREEN);
			setDisplayPowerState(false);
			taskResume_Display();
			break;
		default:
			break;
	}
}

//void SCREEN_SETTINGS::setBacklight(uint8_t v)
//{
	//backlight = SET_BACKLIGHT(v);
	//FTImpl.Write(REG_PWM_DUTY,backlight);
//}
//
//void SCREEN_SETTINGS::setBacklight(uint16_t v)
//{
	//// decided we only need 8 bit resolution
	//uint8_t bl = (v >> 8) / 256 * 100;
	//backlight = SET_BACKLIGHT(bl);
	//FTImpl.Write(REG_PWM_DUTY,backlight);
//}
