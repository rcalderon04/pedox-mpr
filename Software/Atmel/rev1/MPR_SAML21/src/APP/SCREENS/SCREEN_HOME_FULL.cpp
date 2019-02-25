


#include "SCREEN_HOME_FULL.h"
#include "display.h"

// Macros
#define SET_COLOR_BRIGHT_GREEN					FTImpl.ColorRGB(0,255,0);
#define SET_COLOR_RED							FTImpl.ColorRGB(255,15,7);
#define RD(x)

char* convert2str(float input, uint8_t precision)
{
	char buff[10];
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.2f",input);
	return buff;
}

#if (MPR_VERSION_CONFIG == 111)
void SCREEN_HOME_FULL::Show(void)
{
char buff[10];
memcpy(buff,0,sizeof(buff));

FTImpl.DLStart();
FTImpl.Clear(1, 1, 1);
FTImpl.Cmd_DLStart();
FTImpl.ClearColorRGB(0, 0, 0);
FTImpl.Clear(1, 1, 1);
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(2816, 1616);
FTImpl.Vertex2f(5072, 2080);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(2816, 1104);
FTImpl.Vertex2f(5072, 1568);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(2816, 592);
FTImpl.Vertex2f(5072, 1056);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 1056);
FTImpl.Vertex2f(1840, 1312);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 2464);
FTImpl.Vertex2f(1840, 2720);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 2112);
FTImpl.Vertex2f(1840, 2368);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 1760);
FTImpl.Vertex2f(1840, 2016);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(96, 1408);
FTImpl.Vertex2f(1824, 1664);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 176);
FTImpl.Vertex2f(1840, 960);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(2816, 160);
FTImpl.Vertex2f(5072, 544);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.LineWidth(45);
FTImpl.ColorRGB(0, 56, 112);
FTImpl.Begin(FT_LINES);
FTImpl.Vertex2f(0, 2864);
FTImpl.Vertex2f(5104, 2864);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(286, 14, 26, FT_OPT_CENTERX, "minutes");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_FGColor(0x003870);
FTImpl.Cmd_GradColor(0xFFFFFF);

FTImpl.Tag((uint8_t) TAG_MAIN_FULL_TO_SETTINGS);
FTImpl.Cmd_Button(197, 189, 120, 41, 29, 0, "SETTINGS");
FTImpl.Tag(TAG_UNDEFINED);


FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 67, 26, FT_OPT_CENTERX, "LPM");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 29, 26, FT_OPT_CENTERX, "PSIG");
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.PointSize(144);
FTImpl.ColorRGB(255, 15, 7);
FTImpl.Begin(FT_POINTS);
if (data.ac_switch_status)
{
	SET_COLOR_BRIGHT_GREEN;
	}else{
	SET_COLOR_RED;
}
FTImpl.Tag((uint8_t) TAG_MAIN_FULL_SWITCH_STATUS);

FTImpl.Vertex2f(3696, 2256);
FTImpl.End();
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.PointSize(144);
FTImpl.ColorRGB(255, 15, 7);
FTImpl.Begin(FT_POINTS);
if (data.ac_line_status)
{
	SET_COLOR_BRIGHT_GREEN;
	}else{
	SET_COLOR_RED;
}
FTImpl.Tag((uint8_t) TAG_MAIN_FULL_POWER_STATUS);
FTImpl.Vertex2f(3696, 2608);
FTImpl.End();
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(280, 163, 23, FT_OPT_CENTER, "Power");
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(280, 141, 23, FT_OPT_CENTER, "Switch");
FTImpl.RestoreContext();


FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_NUM);
sprintf(buff,"%.1f",data.o2_time_remaining);
FTImpl.Cmd_Text(255, 22, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.psig_pressure_1);
FTImpl.Cmd_Text(62, 47, 27, FT_OPT_CENTER, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.slpm_flow_rate);
FTImpl.Cmd_Text(62, 74, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_FGColor(0x003870);
FTImpl.Cmd_GradColor(0xFFFFFF);
FTImpl.Tag((uint8_t)TAG_POWERDOWN);
FTImpl.Cmd_Button(3, 189, 83, 41, 29, 0, "SLEEP");
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.psig_pressure_0);
FTImpl.Cmd_Text(62, 22, 27, FT_OPT_CENTER, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.0f",data.o2_voltage);
FTImpl.Cmd_Text(62, 140, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.0f",data.psig_pressure_0 / (MPR_MAX_TANK_PRESSURE) * 100);
//sprintf(buff,"%.0f",data.o2_volume_remaining/data.res_volume_max * 100);
FTImpl.Cmd_Text(62, 118, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.system_temperature);
FTImpl.Cmd_Text(13, 96, 27, FT_OPT_CENTERY, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 88, 26, FT_OPT_CENTERX, "C");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 110, 26, FT_OPT_CENTERX, "V%");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 132, 26, FT_OPT_CENTERX, "O2");
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.mpr_state);
FTImpl.Cmd_Text(62, 162, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 154, 26, FT_OPT_CENTERX, "STATE");
FTImpl.RestoreContext();

if (data.alarm_status || (data.technical_alarm_status & ALARM_FLOW_CAL_ERR_TECHNICAL_MSK)) {
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_FGColor(0xAA0000);
FTImpl.Cmd_GradColor(0xFFFFFF);
FTImpl.Tag(TAG_MAIN_FULL_ALARM_SILENCE);
FTImpl.Cmd_Button(90, 189, 103, 41, 29, 0, "SILENCE");
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();
}

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.alarm_status);
FTImpl.Cmd_Text(205, 59, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%x",data.technical_alarm_status);
FTImpl.Cmd_Text(257, 59, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.warning_alarm_status);
FTImpl.Cmd_Text(309, 59, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.compressor_temperature);
FTImpl.Cmd_Text(75, 96, 27, FT_OPT_CENTERY, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.ac_load_0);
FTImpl.Cmd_Text(201, 85, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.ac_load_1);
FTImpl.Cmd_Text(240, 85, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.ac_load_2);
FTImpl.Cmd_Text(275, 85, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.ac_load_3);
FTImpl.Cmd_Text(311, 85, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.2f",data.battery_voltage);
FTImpl.Cmd_Text(293, 116, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 0, 0);
FTImpl.Cmd_Text(196, 43, 26, FT_OPT_CENTER, "C");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(248, 43, 26, FT_OPT_CENTER, "T");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(299, 43, 26, FT_OPT_CENTER, "W");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(306, 116, 26, FT_OPT_CENTER, "V");
FTImpl.RestoreContext();
FTImpl.Display();
//FTImpl.Cmd_Swap();

FTImpl.DLEnd();
FTImpl.Finish();
}
///////////////////////////////////////////////////////////////////////////////
/*
FTImpl.DLStart();
FTImpl.Clear(1, 1, 1);
FTImpl.Cmd_DLStart();
FTImpl.ClearColorRGB(0, 0, 0);
FTImpl.Clear(1, 1, 1);
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 2464);
FTImpl.Vertex2f(1840, 2720);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 2112);
FTImpl.Vertex2f(1840, 2368);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 1760);
FTImpl.Vertex2f(1840, 2016);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 1408);
FTImpl.Vertex2f(1840, 1664);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 1056);
FTImpl.Vertex2f(1840, 1312);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(112, 176);
FTImpl.Vertex2f(1840, 960);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(0, 56, 112);
FTImpl.LineWidth(16);
FTImpl.Begin(FT_RECTS);
FTImpl.Vertex2f(2800, 176);
FTImpl.Vertex2f(4976, 2720);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.LineWidth(45);
FTImpl.ColorRGB(0, 56, 112);
FTImpl.Begin(FT_LINES);
FTImpl.Vertex2f(0, 2880);
FTImpl.Vertex2f(5120, 2880);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(286, 14, 26, FT_OPT_CENTERX, "minutes");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_FGColor(0x003870);
FTImpl.Cmd_GradColor(0xFFFFFF);

FTImpl.Tag((uint8_t) TAG_MAIN_FULL_TO_SETTINGS);
FTImpl.Cmd_Button(189, 189, 125, 41, 29, 0, "SETTINGS");
FTImpl.Tag(TAG_UNDEFINED);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 67, 26, FT_OPT_CENTERX, "LPM");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 29, 26, FT_OPT_CENTERX, "PSIG");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.PointSize(144);

if (data.ac_switch_status)
{
	SET_COLOR_BRIGHT_GREEN;
	}else{
	SET_COLOR_RED;
}

FTImpl.Begin(FT_POINTS);
FTImpl.Tag((uint8_t) TAG_MAIN_FULL_SWITCH_STATUS);
FTImpl.Vertex2f(3600, 2096);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.PointSize(144);

if (data.ac_line_status)
{
	SET_COLOR_BRIGHT_GREEN;
	}else{
	SET_COLOR_RED;
}

FTImpl.Begin(FT_POINTS);
FTImpl.Tag((uint8_t) TAG_MAIN_FULL_POWER_STATUS);
FTImpl.Vertex2f(3600, 2480);
FTImpl.End();
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(274, 155, 23, FT_OPT_CENTER, "Power");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(274, 131, 23, FT_OPT_CENTER, "Switch");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_NUM);
sprintf(buff,"%.1f",data.o2_time_remaining);
FTImpl.Cmd_Text(255, 22, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.Tag(TAG_UNDEFINED);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.psig_pressure_0);
FTImpl.Cmd_Text(62, 47, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.slpm_flow_rate);
FTImpl.Cmd_Text(62, 74, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_FGColor(0x003870);
FTImpl.Cmd_GradColor(0xFFFFFF);
FTImpl.Tag((uint8_t)TAG_POWERDOWN);
FTImpl.Cmd_Button(7, 189, 125, 41, 29, 0, "SLEEP");
FTImpl.Tag(TAG_UNDEFINED);
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.psig_pressure_1);
FTImpl.Cmd_Text(62, 22, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);


FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.0f",data.o2_voltage);
FTImpl.Cmd_Text(62, 140, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.0f",data.o2_volume_remaining/data.res_volume_max * 100);
FTImpl.Cmd_Text(62, 118, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.Tag(TAG_UNDEFINED);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.system_temperature);
FTImpl.Cmd_Text(20, 96, 27, FT_OPT_CENTERY, buff);
//FTImpl.Cmd_Text(62, 96, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%.1f",data.compressor_temperature);
FTImpl.Cmd_Text(85, 96, 27, FT_OPT_CENTERY,buff);
FTImpl.RestoreContext();


FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 88, 26, FT_OPT_CENTERX, "C");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 110, 26, FT_OPT_CENTERX, "V%");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 132, 26, FT_OPT_CENTERX, "O2");
FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);

memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.mpr_state);
FTImpl.Cmd_Text(62, 162, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);

FTImpl.RestoreContext();
FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
FTImpl.Cmd_Text(139, 154, 26, FT_OPT_CENTERX, "STATE");
FTImpl.RestoreContext();

if (data.alarm_status != ALARM_NONE) {
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0xAA0000);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag(TAG_MAIN_FULL_ALARM_SILENCE);
	FTImpl.Cmd_Button(175, 67, 137, 41, 29, 0, "SILENCE");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
}

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.alarm_status);
FTImpl.Cmd_Text(199, 50, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.technical_alarm_status);
FTImpl.Cmd_Text(254, 50, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();

FTImpl.SaveContext();
FTImpl.ColorRGB(255, 255, 255);
memcpy(buff,0,sizeof(buff));
sprintf(buff,"%d",data.warning_alarm_status);
FTImpl.Cmd_Text(302, 50, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
FTImpl.RestoreContext();


FTImpl.Display();
FTImpl.Cmd_Swap();

FTImpl.DLEnd();
FTImpl.Finish();
}
*/
#endif

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
void SCREEN_HOME_FULL::Show(void)
{
	char buff[10];
	memcpy(buff,0,sizeof(buff));
	
	FTImpl.DLStart();
	FTImpl.Clear(1, 1, 1);
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0, 0, 0);
	FTImpl.Clear(1, 1, 1);
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 2464);
	FTImpl.Vertex2f(1840, 2720);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 2112);
	FTImpl.Vertex2f(1840, 2368);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 1760);
	FTImpl.Vertex2f(1840, 2016);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 1408);
	FTImpl.Vertex2f(1840, 1664);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 1056);
	FTImpl.Vertex2f(1840, 1312);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(112, 176);
	FTImpl.Vertex2f(1840, 960);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(2800, 176);
	FTImpl.Vertex2f(4976, 2720);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.LineWidth(45);
	FTImpl.ColorRGB(0, 56, 112);
	FTImpl.Begin(FT_LINES);
	FTImpl.Vertex2f(0, 2880);
	FTImpl.Vertex2f(5120, 2880);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(286, 14, 26, FT_OPT_CENTERX, "minutes");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_TO_SETTINGS);
	FTImpl.Cmd_Button(189, 189, 125, 41, 29, 0, "SETTINGS");
	FTImpl.Tag(TAG_UNDEFINED);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 67, 26, FT_OPT_CENTERX, "SLPM");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 29, 26, FT_OPT_CENTERX, "PSIG");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.PointSize(144);
	
	if (data.ac_switch_status)
	{
		SET_COLOR_BRIGHT_GREEN;
		}else{
		SET_COLOR_RED;
	}
	
	FTImpl.Begin(FT_POINTS);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_SWITCH_STATUS);
	FTImpl.Vertex2f(3600, 2096);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.PointSize(144);
	
	if (data.ac_line_status)
	{
		SET_COLOR_BRIGHT_GREEN;
		}else{
		SET_COLOR_RED;
	}
	
	FTImpl.Begin(FT_POINTS);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_POWER_STATUS);
	FTImpl.Vertex2f(3600, 2480);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(274, 155, 23, FT_OPT_CENTER, "Power");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(274, 131, 23, FT_OPT_CENTER, "Switch");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_NUM);
	sprintf(buff,"%.1f",data.o2_time_remaining);
	FTImpl.Cmd_Text(255, 22, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	FTImpl.Tag(TAG_UNDEFINED);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.1f",data.psig_pressure_0);
	FTImpl.Cmd_Text(62, 47, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.1f",data.slpm_flow_rate);
	FTImpl.Cmd_Text(62, 74, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_FGColor(0x003870);
	FTImpl.Cmd_GradColor(0xFFFFFF);
	FTImpl.Tag((uint8_t)TAG_POWERDOWN);
	FTImpl.Cmd_Button(7, 189, 125, 41, 29, 0, "SLEEP");
	FTImpl.Tag(TAG_UNDEFINED);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.1f",data.psig_pressure_1);
	FTImpl.Cmd_Text(62, 22, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.0f",data.o2_voltage);
	FTImpl.Cmd_Text(62, 140, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING);
	memcpy(buff,0,sizeof(buff));	
	sprintf(buff,"%.0f",data.o2_volume_remaining/data.res_volume_max * 100);
	FTImpl.Cmd_Text(62, 118, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	FTImpl.Tag(TAG_UNDEFINED);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%.1f",data.system_temperature);
	FTImpl.Cmd_Text(62, 96, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 88, 26, FT_OPT_CENTERX, "C");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 110, 26, FT_OPT_CENTERX, "V%");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 132, 26, FT_OPT_CENTERX, "O2");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	
	memcpy(buff,0,sizeof(buff));
	sprintf(buff,"%d",data.mpr_state);
	FTImpl.Cmd_Text(62, 162, 27, FT_OPT_CENTERY | FT_OPT_RIGHTX, buff);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(139, 154, 26, FT_OPT_CENTERX, "STATE");
	FTImpl.RestoreContext();
	
	if (data.alarm_status != ALARM_NONE) {
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_FGColor(0x003870);
		FTImpl.Cmd_GradColor(0xFFFFFF);
		FTImpl.Tag(TAG_MAIN_FULL_ALARM_SILENCE);
		FTImpl.Cmd_Button(180, 71, 125, 41, 29, 0, "SILENCE");
		FTImpl.Tag(TAG_UNDEFINED);
		FTImpl.RestoreContext();
	}
	
	FTImpl.Display();
	FTImpl.Cmd_Swap();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}
#endif // MPR V100 V110
/*
void SCREEN_HOME_FULL::Show(void)
{
		char buff[10];
		memcpy(buff,0,sizeof(buff));
		
		FTImpl.DLStart();
		FTImpl.Cmd_DLStart();
		FTImpl.ClearColorRGB(0,0,0);
		FTImpl.Clear();
		
		//	FTImpl.TagMask(0);
		
		FTImpl.SaveContext();
		FTImpl.ColorRGB(0,56,112);
		FTImpl.LineWidth(16);
		FTImpl.Begin(FT_RECTS);
		FTImpl.Vertex2f(32,1888);
		FTImpl.Vertex2f(5120,2688);
		FTImpl.End();
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		
		
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_BGColor(541065216);
		//FTImpl.TagMask(1);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_GUAGE);
		FTImpl.Cmd_Gauge(84,58,57,FT_OPT_NOBACK,5,5,data.o2_volume_remaining,data.res_volume_max);
		//FTImpl.TagMask(0);
		
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.LineWidth(45);
		FTImpl.ColorRGB(0,56,112);
		FTImpl.Begin(FT_LINES);
		FTImpl.Vertex2f(0,2880);
		FTImpl.Vertex2f(5120,2880);
		FTImpl.End();
		
		
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		//	FTImpl.TagMask(1);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_NUM);
		
		//sprintf(buff,"%.2f",data.o2_time_remaining);
		sprintf(buff,"%.2f",data.o2_time_remaining);
		FTImpl.Cmd_Text(252,56,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,buff);
		//FTImpl.Cmd_Text(252,56,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,convert2str(data.o2_time_remaining,2));
		//FTImpl.Cmd_Number(245,56,31,FT_OPT_MONO|FT_OPT_CENTERY|FT_OPT_RIGHTX|FT_OPT_NODL,data.o2_time_remaining);
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_Text(280,58,26,FT_OPT_CENTERX,"minutes");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_FGColor(946864128);
		FTImpl.Cmd_GradColor(1099511562240);
		//	FTImpl.TagMask(1);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_TO_SETTINGS);
		FTImpl.Cmd_Button(190,189,125,41,29,0,"Settings");
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		//	FTImpl.TagMask(1);
		FTImpl.Tag((uint8_t) TAG_MAIN_FUL_FLOWRATE_NUM);
		
		memcpy(buff,0,sizeof(buff));
		sprintf(buff,"%.1f",data.slpm_flow_rate);
		FTImpl.Cmd_Text(63,141,31,FT_OPT_CENTERY|FT_OPT_CENTERX,buff);
		//FTImpl.Cmd_Text(63,141,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,convert2str(data.slpm_flow_rate,2));
		//FTImpl.Cmd_Number(63,145,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,(uint32_t)data.slpm_flow_rate);
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_Text(49,99,26,FT_OPT_CENTERX,"SLPM");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		//	FTImpl.TagMask(1);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_PRESSURE_NUM);
		
		memcpy(buff,0,sizeof(buff));
		sprintf(buff,"%.1f",data.psig_pressure_1);
		FTImpl.Cmd_Text(175,141,31,FT_OPT_CENTERY|FT_OPT_CENTERX,buff);
		//FTImpl.Cmd_Text(175,141,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,convert2str(data.psig_pressure,2));
		//FTImpl.Cmd_Number(162,145,31,FT_OPT_SIGNED | FT_OPT_CENTER, data.psig_pressure);
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_Text(162,99,26,FT_OPT_CENTERX,"PSIG");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.PointSize(144);
		
		if (data.ac_switch_status)
		{
			SET_COLOR_BRIGHT_GREEN;
			}else{
			SET_COLOR_RED;
		}
		//FTImpl.ColorRGB(255,15,7);
		//	FTImpl.TagMask(1);
		FTImpl.Begin(FT_POINTS);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_SWITCH_STATUS);
		FTImpl.Vertex2f(3600,2096);
		FTImpl.End();
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.PointSize(144);
		
		if (data.ac_line_status)
		{
			SET_COLOR_BRIGHT_GREEN;
			}else{
			SET_COLOR_RED;
		}
		
		//FTImpl.ColorRGB(255,15,7);
		//	FTImpl.TagMask(1);
		FTImpl.Begin(FT_POINTS);
		FTImpl.Tag((uint8_t) TAG_MAIN_FULL_POWER_STATUS);
		FTImpl.Vertex2f(3600,2480);
		FTImpl.End();
		//	FTImpl.TagMask(0);
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_Text(274,155,23,FT_OPT_CENTER,"Power");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		FTImpl.ColorRGB(255,255,255);
		FTImpl.Cmd_Text(274,131,23,FT_OPT_CENTER,"Switch");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		
		FTImpl.ColorRGB(255, 255, 255);
		FTImpl.Cmd_FGColor(0x003870);
		FTImpl.Cmd_GradColor(0xFFFFFF);
		FTImpl.Tag((uint8_t)TAG_POWERDOWN);
		FTImpl.Cmd_Button(7, 189, 125, 41, 23, 0, "Display Off");
		FTImpl.RestoreContext();
		FTImpl.SaveContext();
		
		FTImpl.Display();
		
		//delay_ms(40);
		//FTImpl.Cmd_Swap();
		
		FTImpl.DLEnd();
		FTImpl.Finish();
}
*/
void SCREEN_HOME_FULL::ProcessIncomingTouch(uint8_t tag)
{
	switch(tag)	{
		case TAG_MAIN_FULL_TO_SETTINGS:
			setActiveScreen(&LPR_SETTINGS_SCREEN);
			taskResume_Display();
			
		case TAG_UIBUTTON_TOOLBOX:
			//setActiveScreen(&)
			//LCLRI.setActiveScreen(&LCLRI.SCR_ENGRTOOLBOX);
			//LCLRI.taskResume_Display();
			break;
		case TAG_UIBUTTON_POWER:
			//LCLRI.setActiveScreen(&LCLRI.SCR_INFO_PWR);
			//LCLRI.taskResume_Display();
			break;
		case TAG_TEMPERATURE:
			//LCLRI.taskResume_Read_Sensors();
			break;
		case TAG_POWERDOWN:
			setActiveScreen(&LPR_LOWPOWER_SCREEN);
			setDisplayPowerState(false);
			taskResume_Display();
			break;
		case TAG_MAIN_FULL_ALARM_SILENCE:
			set_alarm_state(ALARM_SILENCE);
			break;
		default:
			// do nothing
			break;
	}
}

