/* 
* SCREEN_KEYPAD_SET.cpp
*
* Created: 6/15/2016 11:48:26 AM
* Author: rcalderon
*/


#include "SCREEN_KEYPAD_SET.h"
#include "display.h"
#include <string>
//#include <iostream>

float *temp_value = &data.total_reservoir_volume;
float tempholder = 0;
std::string buff;
float *locationHolder = &tempholder;

void SCREEN_KEYPAD_SET::Show(void)
{
	char buff[10];
	memcpy(buff,0,sizeof(buff));
	
	
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0, 0, 0);
	FTImpl.Clear(1, 1, 1);
	FTImpl.SaveContext();
	
	//float t = *temp_value;
	sprintf(buff,"%.2f",*temp_value);
	
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(175, 28, 31, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(210, 35, 28, FT_OPT_CENTER, "Liters");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(0, 784);
	FTImpl.Vertex2f(5136, 848);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_BACKBUTTON);
	FTImpl.Cmd_Button(7, 199, 110, 35, 29, 0, "BACK");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_SETBUTTON);
	FTImpl.Cmd_Button(200, 199, 110, 35, 29, 0, "SET");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_CLRBUTTON);
	FTImpl.Cmd_Button(70, 154, 85, 31, 30, 0, "CLR");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_1);
	FTImpl.Cmd_Button(5, 57, 58, 44, 31, 0, "1");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_2);
	FTImpl.Cmd_Button(70, 57, 58, 44, 31, 0, "2");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_3);
	FTImpl.Cmd_Button(133, 57, 58, 44, 31, 0, "3");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_4);
	FTImpl.Cmd_Button(196, 57, 58, 44, 31, 0, "4");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_5);
	FTImpl.Cmd_Button(259, 57, 58, 44, 31, 0, "5");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_6);
	FTImpl.Cmd_Button(5, 105, 58, 44, 31, 0, "6");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_7);
	FTImpl.Cmd_Button(70, 105, 58, 44, 31, 0, "7");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_8);
	FTImpl.Cmd_Button(133, 105, 58, 44, 31, 0, "8");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_9);
	FTImpl.Cmd_Button(196, 105, 58, 44, 31, 0, "9");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_0);
	FTImpl.Cmd_Button(259, 105, 58, 44, 31, 0, "0");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_KEY_DOT);
	FTImpl.Cmd_Button(182, 154, 58, 31, 31, 0, ".");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(0, 3040);
	FTImpl.Vertex2f(5136, 3104);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.Display();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}

void SCREEN_KEYPAD_SET::numberHandler(char *num) {
	buff.append(num);
	printf("%s\r\n",buff.c_str());
	tempholder = atof(buff.c_str());
	printf("%f\r\n",tempholder);
	temp_value = &tempholder;

}


void SCREEN_KEYPAD_SET::ProcessIncomingTouch(uint8_t tag)
{
	static EEPROM_INTERFACE confEeprom = EEPROM_INTERFACE();
	switch (tag) {
		case (TAG_BACKBUTTON):
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
			break;
		case (TAG_SETBUTTON):
			// update DATA structure
			set_reservoir_size(tempholder);
			//data.total_reservoir_volume = tempholder;
			// redefine TEMP ptr
			temp_value = &data.total_reservoir_volume;
			
			// store value in eeprom
			confEeprom.write_eeprom(confEeprom.lpr_res,data.total_reservoir_volume);
			printf("Reservoir size redefined: %.2f\r\n",data.total_reservoir_volume);
			
			// move to HOME
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
		break;
		case (TAG_KEY_0):
			numberHandler("0");
			taskResume_Display();
			break;
		case (TAG_KEY_1):
			numberHandler("1");
			taskResume_Display();
			break;
		case (TAG_KEY_2):
			numberHandler("2");
			taskResume_Display();
			break;
		case (TAG_KEY_3):
			numberHandler("3");
			taskResume_Display();
			break;
		case (TAG_KEY_4):
			numberHandler("4");
			taskResume_Display();
			break;
		case (TAG_KEY_5):
			numberHandler("5");
			taskResume_Display();
			break;
		case (TAG_KEY_6):
			numberHandler("6");
			taskResume_Display();
			break;
		case (TAG_KEY_7):
			numberHandler("7");
			taskResume_Display();
			break;
		case (TAG_KEY_8):
			numberHandler("8");
			taskResume_Display();
			break;
		
		case (TAG_KEY_9):
			numberHandler("9");
			taskResume_Display();
			break;
		case (TAG_KEY_DOT):
			numberHandler(".");
			taskResume_Display();
			break;
		case (TAG_CLRBUTTON):
			buff.clear();
			tempholder = 0;
			temp_value = &tempholder;
			taskResume_Display();
		break;
	}
}