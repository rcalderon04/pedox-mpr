/*
 * display.h
 *
 * Created: 2/9/2016 2:22:42 PM
 *  Author: sghionea
 */ 


#ifndef DISPLAY_H_
#define DISPLAY_H_

#include "AppData.h"
#include "appscreens.h"


// Screen application classes
// HOME SCREEN
extern SCREEN_HOME_FULL LPR_HOME_SCREEN;
extern SCREEN_HOME_SIMPLE LPR_SIMPLE_HOME_SCREEN;
extern SCREEN_SETTINGS LPR_SETTINGS_SCREEN;
extern SCREEN_CLOCKSET LPR_CLOCKSET_SCREEN;
extern SCREEN_LOWPOWER LPR_LOWPOWER_SCREEN;
extern SCREEN_KEYPAD_SET LPR_SETRES_SCREEN;

// Active Screen
extern DISP_SCREEN *ACTIVE_SCREEN;			// Current screen
extern DISP_SCREEN *ACTIVE_HOME_SCREEN;		// Current HOME screen (swappable)

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"


//#define DISPLAY_RESOLUTION_WVGA
#define DISPLAY_RESOLUTION_WQVGA
#define RESISTANCE_THRESHOLD					(1200)

enum touchTags	{
	TAG_NOTOUCH = 0,
	TAG_BACKBUTTON,
	TAG_SETBUTTON,
	TAG_CLRBUTTON,
	TAG_CANCELBUTTON,
	TAG_TIMEOFDAY,
	TAG_TEMPERATURE,
	TAG_UIBUTTON_TOOLBOX,
	TAG_UIBUTTON_HEATERS,
	TAG_UIBUTTON_POWER,
	TAG_ENGRTOOLBOX_SETCLOCK,
	TAG_ENGRTOOLBOX_TOUCHCAL,
	TAG_MAIN_FULL_GASREMAINING_NUM,
	TAG_MAIN_FULL_GASREMAINING_GUAGE,			// DEPRECATED
	TAG_MAIN_FULL_GASREMAINING,
	TAG_MAIN_FUL_FLOWRATE_NUM,
	TAG_MAIN_FULL_PRESSURE_NUM,
	TAG_MAIN_FULL_SWITCH_STATUS,
	TAG_MAIN_FULL_POWER_STATUS,
	TAG_MAIN_FULL_TO_SETTINGS,
	TAG_MAIN_FULL_ALARM_SILENCE,
	TAG_SETTINGS_TO_SETCLOCK,
	TAG_SETTINGS_TO_TOUCHCAL,
	TAG_SETTINGS_BRTS_SLDR,
	TAG_SETTINGS_DETAIL_TGLE,
	TAG_SETTINGS_SD_REC_TGLE,
	TAG_SETTINGS_TO_SETRESORVOIR,
	TAG_POWERDOWN,
	TAG_POWERUP,
	TAG_KEY_0,
	TAG_KEY_1,
	TAG_KEY_2,
	TAG_KEY_3,
	TAG_KEY_4,
	TAG_KEY_5,
	TAG_KEY_6,
	TAG_KEY_7,
	TAG_KEY_8,
	TAG_KEY_9,
	TAG_KEY_DOT,
	TAG_UNDEFINED = 255
};

// GUI display touch screen TAG
//#define TAG_MAIN_FULL_GASREMAINING_NUM			1
//#define TAG_MAIN_FULL_GASREMAINING_GUAGE		2
//#define TAG_MAIN_FUL_FLOWRATE_NUM				3
//#define TAG_MAIN_FULL_PRESSURE_NUM				4
//#define TAG_MAIN_FULL_SWITCH_STATUS				5
//#define TAG_MAIN_FULL_POWER_STATUS				6
//#define TAG_MAIN_FULL_TO_SETTINGS				7


//enum display_state_t {
	//MAIN_FULL,
	//MAIN_SIMPLE,
	//SPLASH,
	//SETTINGS,
	//SETCLOCK
//};
//
//// GUI state handler
//extern display_state_t GUI_STATE;


typedef struct touchscreen_info_t	{
	uint8_t tag;
	bool touchNeedsProcessing;
} touchscreen_info_t;

static struct touchscreen_info_t TOUCHSCREEN_INFO;
static struct touchscreen_info_t LAST_TOUCHSCREEN_INFO;
//extern void (*touchscreenTagHandler) (void);
extern void (*touchscreenTagReceiver) (uint8_t tag);
//typedef void (*touchscreenTagReceiver) (uint8_t tag);

// Screen logic handler
void taskResume_Display(void);
void setActiveScreen(DISP_SCREEN *activeScreen);


void display_sandbox(void);
void display_ftdilogo(void);

void display_init(void);
//void display_set_backlight(uint16_t value);
void display_set_backlight(uint8_t value);
void setDisplayPowerState(bool state);

void display_home_full(void);

void load_fonts(void);
void display_splash(void);
void isr_display();
void RegisterForTouches(void);
void UnregisterForTouches(void);
void display_spinner_waiting(void);
void display_homescreen1(struct appdata data);
void display_engineering_toolbox();
void display_calibrate(void);

void display_touchcalibrate();

void display_success();
void display_clocksetting(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);
void display_clocksetting2(uint32_t date, uint32_t time);
void display_refreshsensors(void);

#ifdef __cplusplus
}
#endif

#endif /* DISPLAY_H_ */