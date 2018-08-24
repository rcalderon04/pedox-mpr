/* 
* SCREEN_CLOCKSET.cpp
*
* Created: 3/21/2016 11:21:01 AM
* Author: sghionea
*/


#include "SCREEN_CLOCKSET.h"
#include "display.h"

void SCREEN_CLOCKSET::Activated()
{
	dsRTC.getTime(rtc_time_for_setting);
	//rtc.getTime(&rtc_time_for_setting);
	//rtc_calendar_get_time(&rtc_instance,&rtc_time_for_setting);
}

void SCREEN_CLOCKSET::Show()
{
	
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,0);
	FTImpl.Clear(1,1,1);
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(TAG_BACKBUTTON);
	FTImpl.Cmd_Button(7,198,128,35,29,0,"BACK");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(TAG_SETBUTTON);
	FTImpl.Cmd_Button(180,198,128,35,29,0,"SET");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(119);
	FTImpl.Cmd_Button(28,77,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(121);
	FTImpl.Cmd_Button(57,77,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(51,42,27,FT_OPT_CENTER,"YEAR");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(129);
	FTImpl.Cmd_Button(97,77,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(131);
	FTImpl.Cmd_Button(126,77,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(125,42,27,FT_OPT_CENTER,"MONTH");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(139);
	FTImpl.Cmd_Button(168,77,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(141);
	FTImpl.Cmd_Button(197,77,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(193,42,27,FT_OPT_CENTER,"DAY");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(149);
	FTImpl.Cmd_Button(238,77,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(151);
	FTImpl.Cmd_Button(267,77,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(263,42,27,FT_OPT_CENTER,"HOUR");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(52,63,29,FT_OPT_CENTER,tmYearToCalendar(rtc_time_for_setting.Year));
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(125,63,29,FT_OPT_NODL|FT_OPT_CENTER,rtc_time_for_setting.Month);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(193,63,29,FT_OPT_NODL|FT_OPT_CENTER,rtc_time_for_setting.Day);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(159);
	FTImpl.Cmd_Button(77,154,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(161);
	FTImpl.Cmd_Button(106,154,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(102,119,27,FT_OPT_CENTER,"MINUTE");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(263,63,29,FT_OPT_NODL|FT_OPT_CENTER,rtc_time_for_setting.Hour);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(169);
	FTImpl.Cmd_Button(171,154,23,20,21,0,"+");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	FTImpl.Tag(171);
	FTImpl.Cmd_Button(200,154,23,20,21,0,"-");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(196,119,27,FT_OPT_CENTER,"SECOND");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(102,140,29,FT_OPT_NODL|FT_OPT_CENTER,rtc_time_for_setting.Minute);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Number(196,140,29,FT_OPT_NODL|FT_OPT_CENTER,rtc_time_for_setting.Second);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Tag(TAG_SETBUTTON);
	FTImpl.Cmd_Text(154,14,29,FT_OPT_CENTER,"SETCLOCK");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.LineWidth(29);
	FTImpl.ColorRGB(0,56,112);
	FTImpl.Begin(FT_LINES);
	FTImpl.Vertex2f(0,448);
	FTImpl.Vertex2f(5120,448);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.Display();
	//FTImpl.Cmd_Swap();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}

void SCREEN_CLOCKSET::ProcessIncomingTouch(uint8_t tag)
{
	//int8_t taginfo;
	//rtc_time_for_setting.year += ((tag-20)) & 0xFF
	printf("Handling clock-setting touches.\r\n");
	switch(tag)	{
		case TAG_SETBUTTON:
			printf("SETTING TIME.\r\n");
			
			rtc_time_for_setting.Year = tmYearToCalendar(rtc_time_for_setting.Year);
			
			dsRTC.setTime(rtc_time_for_setting);
			
			// clear existing alarm, set new alarm
			set_alarm();
			
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
			
			//rtc.setTime(&rtc_time_for_setting);
			//rtc_calendar_set_time(&rtc_instance,&rtc_time_for_setting);
			//LCLRI.screenState = SCR_SUCCESS;
			//vTaskResume(xTaskHandle_DisplayUpdate);
			//vTaskDelay(1000);
						//
			//LCLRI.screenState = ENGRTOOLBOX_MENU;
			//vTaskResume(xTaskHandle_DisplayUpdate);
			break;
		case TAG_BACKBUTTON:
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
			//LCLRI.setActiveScreen(&LCLRI.SCR_ENGRTOOLBOX);
			//LCLRI.taskResume_Display();
			return;
			break;
			
		//case 119: validateInput(2013,2050,&(rtc_time_for_setting.year),1); break;
		
		case 119: rtc_time_for_setting.Year++; break;
		case 121: rtc_time_for_setting.Year--; break;
		case 129: rtc_time_for_setting.Month++; rtc_time_for_setting.Month = rtc_time_for_setting.Month % 13; break;
		case 131: rtc_time_for_setting.Month--; rtc_time_for_setting.Month = rtc_time_for_setting.Month % 13; break;
		case 139: rtc_time_for_setting.Day++; rtc_time_for_setting.Day = rtc_time_for_setting.Day % 32; break;
		case 141: rtc_time_for_setting.Day--; rtc_time_for_setting.Day = rtc_time_for_setting.Day % 32; break;
		case 149: rtc_time_for_setting.Hour++; rtc_time_for_setting.Hour = rtc_time_for_setting.Hour % 24; break;
		case 151: rtc_time_for_setting.Hour--; rtc_time_for_setting.Hour = rtc_time_for_setting.Hour % 24; break;
		case 159: rtc_time_for_setting.Minute++; rtc_time_for_setting.Minute = rtc_time_for_setting.Minute % 60; break;
		case 161: rtc_time_for_setting.Minute--; rtc_time_for_setting.Minute = rtc_time_for_setting.Minute % 60; break;
		case 169: rtc_time_for_setting.Second++; rtc_time_for_setting.Second = rtc_time_for_setting.Second % 60; break;
		case 171: rtc_time_for_setting.Second--; rtc_time_for_setting.Second = rtc_time_for_setting.Second % 60; break;
		default:
			// do nothing
			printf("Shouldn't be here %d\r\n",tag);
			break;
	}
	
	//refresh screen
	//vTaskResume(xTaskHandle_DisplayUpdate);
	taskResume_Display();
	//LCLRI.taskResume_Display();
	
	return;
}
