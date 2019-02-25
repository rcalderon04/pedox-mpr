/* 
* SCREEN_HOME_SIMPLE.cpp
*
* Created: 7/1/2016 12:14:55 PM
* Author: rcalderon
*/


#include "SCREEN_HOME_SIMPLE.h"
#include "display.h"

#if (MPR_VERSION_CONFIG == 111)
void SCREEN_HOME_SIMPLE::Show(void){
	char buff[10];
	memcpy(buff,0,sizeof(buff));
	
	FTImpl.DLStart();
	FTImpl.Clear(1, 1, 1);
	
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0, 0, 0);
	FTImpl.Clear(1, 1, 1);
	FTImpl.SaveContext();
	FTImpl.LineWidth(45);
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.Begin(FT_LINES);
	FTImpl.Vertex2f(0, 2880);
	FTImpl.Vertex2f(5120, 2880);
	FTImpl.End();
	FTImpl.RestoreContext();
	
	// HIDE time remaining indication when concentrator is ON
	// this data is not valuable when the reservoir is FILLING
	if (!data.ac_switch_status && data.slpm_flow_rate > minumum_o2_flow)
	{
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		
		// SHOW 0 minutes when TANK is "empty", as defined by MPR_EMPTY_OFFSET
		if (data.psig_pressure_0 >= MPR_EMPTY_OFFSET) {
			
			sprintf(buff,"%d",(uint16_t)data.o2_time_remaining);
		} else {
			
			sprintf(buff,"%d",0);
		}
		FTImpl.Cmd_Text(234, 87, 31, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
		
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_Text(266, 89, 26, FT_OPT_CENTERX, "minutes");
		FTImpl.RestoreContext();
	}
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_MAIN_FULL_TO_SETTINGS);
	FTImpl.Cmd_Button(189, 189, 125, 41, 22, 0, "SETTINGS");
	FTImpl.Tag(TAG_UNDEFINED);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.LineWidth(100);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(208, 144);
	FTImpl.Vertex2f(1552, 2672);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 0, 0);
	FTImpl.LineWidth(120);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(256, 192);
	FTImpl.Vertex2f(1504, 2624);
	FTImpl.End();
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.LineWidth(100);

	#ifdef MPR_SYSTEM_ARCHITECTURE
	float pressure_percent	= data.psig_pressure_0 / (MPR_MAX_TANK_PRESSURE);
	#endif
	//float pressure_percent = data.o2_volume_remaining / data.total_reservoir_volume;
	float pixel_value = RES_PIX_MAX_HEIGHT - (RES_PIX_RANGE * pressure_percent);
	if (pressure_percent <= RES_LOW_INDICATION_VALUE) {
		SET_COLOR_RED;
		}else {
		SET_COLOR_GREEN;
	}
	if (pixel_value > RES_PIX_MAX_HEIGHT) {pixel_value = RES_PIX_MAX_HEIGHT;}
	
	if (pixel_value < RES_PIX_MIN_HEIGHT) {pixel_value = RES_PIX_MIN_HEIGHT;}
	
	FTImpl.Begin(FT_RECTS);
	
	FTImpl.Vertex2f(256, (uint16_t)pixel_value);
	FTImpl.Vertex2f(1504, RES_PIX_MAX_HEIGHT);
	FTImpl.End();
	FTImpl.RestoreContext();
	
	if (data.sd_alarm_status != ALARM_NONE) {
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_Text(36, 193, 26, FT_OPT_CENTERX, "SD ERROR");
		FTImpl.RestoreContext();
	}
	
	if (data.alarm_status || (data.technical_alarm_status & ALARM_FLOW_CAL_ERR_TECHNICAL_MSK)) {
		// display SILENCE button during audible alarm condition (critical alarm)
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_FGColor(0xAA0000);
		FTImpl.Cmd_GradColor(0xFFFFFF);
		
		FTImpl.Tag(TAG_MAIN_FULL_ALARM_SILENCE);
		FTImpl.Cmd_Button(78, 189, 101, 41, 29, 0, "SILENCE");
		FTImpl.Tag(TAG_UNDEFINED);
		FTImpl.RestoreContext();
		
	}
	
	if (data.user_notification) {
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		memcpy(buff,0,sizeof(buff));
		sprintf(buff,"ALARM %d",(uint16_t)data.user_notification);
		FTImpl.Cmd_Text(4, 212, 26, FT_OPT_CENTERY, buff);
		FTImpl.RestoreContext();
	}
	
	FTImpl.Display();

	FTImpl.DLEnd();
	FTImpl.Finish();
}
#endif // MPR V111

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
void SCREEN_HOME_SIMPLE::Show(void){
	char buff[10];
	memcpy(buff,0,sizeof(buff));
	
	FTImpl.DLStart();
	FTImpl.Clear(1, 1, 1);
		
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0, 0, 0);
	FTImpl.Clear(1, 1, 1);
	FTImpl.SaveContext();
	FTImpl.LineWidth(45);
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.Begin(FT_LINES);
	FTImpl.Vertex2f(0, 2880);
	FTImpl.Vertex2f(5120, 2880);
	FTImpl.End();
	FTImpl.RestoreContext();
	
	// HIDE time remaining indication when concentrator is ON
	// this data is not valuable when the reservoir is FILLING
	if (!data.ac_switch_status && data.slpm_flow_rate > 0.1)
	{
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		
		sprintf(buff,"%d",(uint16_t)data.o2_time_remaining);
		FTImpl.Cmd_Text(234, 87, 31, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
		
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_Text(266, 89, 26, FT_OPT_CENTERX, "minutes");
		FTImpl.RestoreContext();
	}
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_MAIN_FULL_TO_SETTINGS);
	FTImpl.Cmd_Button(189, 189, 125, 41, 22, 0, "SETTINGS");
	FTImpl.Tag(TAG_UNDEFINED);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.LineWidth(100);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(208, 144);
	FTImpl.Vertex2f(1552, 2672);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 0, 0);
	FTImpl.LineWidth(120);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(256, 192);
	FTImpl.Vertex2f(1504, 2624);
	FTImpl.End();
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.LineWidth(100);
	#ifdef LPR_SYSTEM_ARCHITECTURE
	float pressure_percent = data.psig_pressure_1 / (AIRSEP_LPR_PRESSURE_MAX);
	#endif
	#ifdef MPR_SYSTEM_ARCHITECTURE
	float pressure_percent	= data.psig_pressure_0 / (MPR_MAX_TANK_PRESSURE);
	#endif
	//float pressure_percent = data.o2_volume_remaining / data.total_reservoir_volume;
	float pixel_value = RES_PIX_MAX_HEIGHT - (RES_PIX_RANGE * pressure_percent);
	if (pressure_percent <= RES_LOW_INDICATION_VALUE) {
		SET_COLOR_RED;
	}else {
		SET_COLOR_GREEN;
	}
	if (pixel_value > RES_PIX_MAX_HEIGHT) {pixel_value = RES_PIX_MAX_HEIGHT;}
	
	if (pixel_value < RES_PIX_MIN_HEIGHT) {pixel_value = RES_PIX_MIN_HEIGHT;}
		
	FTImpl.Begin(FT_RECTS);
	
	FTImpl.Vertex2f(256, (uint16_t)pixel_value);
	FTImpl.Vertex2f(1504, RES_PIX_MAX_HEIGHT);
	FTImpl.End();
	
	FTImpl.RestoreContext();
	if (data.sd_alarm_status != ALARM_NONE) {
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_Text(36, 193, 26, FT_OPT_CENTERX, "SD ERROR");
		FTImpl.RestoreContext();
	}
		
	if (data.alarm_status || (data.technical_alarm_status & ALARM_FLOW_CAL_ERR_TECHNICAL_MSK)) {
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_FGColor(0xAA0000);
		FTImpl.Cmd_GradColor(0xFFFFFF);
		
		FTImpl.Tag(TAG_MAIN_FULL_ALARM_SILENCE);
		FTImpl.Cmd_Button(78, 189, 101, 41, 29, 0, "SILENCE");
		FTImpl.Tag(TAG_UNDEFINED);
		FTImpl.RestoreContext();
		
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		sprintf(buff,"ALARM %d",(uint16_t)data.alarm_status);
		FTImpl.Cmd_Text(36, 221, 26, FT_OPT_CENTER, buff);
		
	}
	
	FTImpl.Display();

	FTImpl.DLEnd();
	FTImpl.Finish();
	
	
}
#endif // MPR V100 V110

void SCREEN_HOME_SIMPLE::ProcessIncomingTouch(uint8_t tag){
	switch(tag) {
		case TAG_MAIN_FULL_TO_SETTINGS:
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
			break;
			
		case TAG_MAIN_FULL_ALARM_SILENCE:
			set_alarm_state(ALARM_SILENCE);
			break;
	}
}


