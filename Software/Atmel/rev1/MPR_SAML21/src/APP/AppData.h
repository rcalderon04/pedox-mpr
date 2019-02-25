/*
 * AppData.h
 *
 * Created: 3/21/2016 9:25:44 AM
 *  Author: rcalderon
 */ 


#ifndef APPDATA_H_
#define APPDATA_H_
#include "conf_pinout.h"
#include "conf_board.h"
#include "TimeLib.h"
#include <stdint.h>
#include <vector>
#include <string>

#ifdef LPR_SYSTEM_ARCHITECTURE
const float KEG_VOLUME					= 58.67;		// half barrel, [L]
const float DEVILBISS_LPR_PRESSURE_MAX	= 38.5;			// DEVILBISS (HIGH side pressure maximum)
const float AIRSEP_LPR_PRESSURE_MAX		= 30;			// PSIG //27.11
const float AIRSEP_LPR_BACKPRESSURE_MIN = 16.67;		// PSIA
#endif

//#ifdef MPR_SYSTEM_ARCHITECTURE
//const float MPR_MAX_TANK_PRESSURE			= 149.1;		// PSIG
//const float MPR_HYSTERESIS_RESTART_PRESSURE	= 135;			// PSIG
#if (MPR_VERSION_CONFIG == 100)
const float MPR_MAX_TANK_PRESSURE			= 100;			// PSIG
const float MPR_HYSTERESIS_RESTART_PRESSURE	= 80;			// PSIG
const float MPR_BACKPRESSURE_MIN			= 20;			// PSIG
const float MPR_COMP_START_PRESSURE_MIN		= 12;			// PSIG
const uint8_t MPR_OXYGEN_PERCENT_MIN		= 82;			// O2 %

#elif (MPR_VERSION_CONFIG == 110)

const float MPR_MAX_TANK_PRESSURE			= 149.5;		// PSIG
const float MPR_HYSTERESIS_RESTART_PRESSURE	= 135;			// PSIG
const float MPR_BACKPRESSURE_MIN			= 20;			// PSIG
const float MPR_COMP_START_PRESSURE_MIN		= 12;			// PSIG
const uint8_t MPR_OXYGEN_PERCENT_MIN		= 82;			// O2 %

#elif (MPR_VERSION_CONFIG == 111)

const float MPR_ROTAMETER_OUT_OF_SPEC		= 15;			// PSIG
const float MPR_MAX_TANK_PRESSURE			= 100;			// PSIG
const float MPR_HYSTERESIS_RESTART_PRESSURE	= 85;			// PSIG
const float MPR_BACKPRESSURE_MIN			= 20;			// PSIG
const float MPR_COMP_START_PRESSURE_MIN		= 12;			// PSIG
const uint8_t MPR_OXYGEN_PERCENT_MIN		= 82;			// O2 %
const float MPR_EMPTY_OFFSET				= 15;			// PSIG


#endif



// Unit Constants
const unsigned long STP_PA				= 101325;		// Pascal
const float STP_PSIA					= 14.68;		// PSIA
const float STP_TEMPERATURE				= 273.15;		// kelvin

const float GAS_CONSTANT				= 8.314459;		//(m^3 * PA) / (k * mol)
const uint8_t OXYGEN_MOLAR_MASS			= 32;			// g/mol

// APP details
#define P0_MAX_PSI						150
#define P1_MAX_PSI						50
#define P2_MAX_PSI						50

#define LED_ON							false
#define LED_OFF							true

#define API_ALARM_INTERVAL				6		// seconds
#define API_LOG_INTERVAL_ALARM			ALARM_1

#define API_COMP_OPTIMIZE_TIMEOUT		240		// seconds

#define API_CELLULAR_SEND_INTERVAL		1		// minutes

#define API_LOCAL_REC_TIMEOUT			10

#define MAX_RX_BUFFER_LENGTH			100
#define MAX_HDLC_FRAME_LENGTH			10

// ADC conversion constants
const float P_LOW_CUTOFF = 0.365;
const float P0_CONV = (3.3-P_LOW_CUTOFF)/P0_MAX_PSI;
const float P1_CONV = (3.3-P_LOW_CUTOFF)/P1_MAX_PSI;
const float P2_CONV = (3.3-P_LOW_CUTOFF)/P2_MAX_PSI;

const float O2_CONV = 100/1;							// 0-1V == 0-100%
const float O2_OFFSET = 5;								// calibrate o2 sensor

const float BATT_CONV = 0.769;							// scaled to VIO
const float A_CONV = 0.7326;							// divider circuit 

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
// APP data displayed and logged
struct APP_DATA
{
	float slpm_flow_rate;
	float psig_pressure_0;
	float psig_pressure_1;
	char timestamp[50];
	bool ac_line_status;
	bool ac_switch_status;
	float o2_volume_remaining;
	float o2_time_remaining;
	uint8_t number_of_kegs;
	float total_keg_volume;
	float total_reservoir_volume;
	float res_volume_max;
	float o2_voltage;
	float system_temperature;
	float system_humidity;
	uint8_t alarm_status;
	bool alarm_o2;
	uint8_t local_recording_status;
	uint8_t sd_alarm_status;
	uint8_t mpr_state;
	uint8_t cellular_counter;
	float avg_tank_pressure;
};

// SD file Headers, CSV header
struct APP_HEADERS
{
	const char *timestamp		= "Timestamp";
	const char *flowRate		= "LPM";
	const char *pressure		= "PSIG";
	const char *gasVolume		= "O2 Volume Remaining";
	const char *gasTime			= "O2 Time Remaining";
	const char *kegConfig		= "Number of Kegs";
	const char *mainsStatus		= "MAINS AC Status";
	const char *switchStatus	= "MAINS AC Switch Status";
	const char *temperature		= "Temperature [C]";
	const char *humidity		= "Humidity [%RH]";
	const char *o2Voltage		= "Oxygen [mV]";			// removed 9/7/2016, O2 sensor removed
	const char *o2percent		= "Oxygen [%]";
	const char *alarmStatus		= "Alarm Status";
	const char *alarmO2Status	= "O2 Alarm Status";
	const char *reservoirSize	= "Reservoir Volume [L]";
	const char *mprStatus		= "MPR STATE";
};
#endif

#if (MPR_VERSION_CONFIG == 111)
// APP data displayed and logged
struct APP_DATA
{
	
	// Recorded information
	float slpm_flow_rate;
	float psig_pressure_0;
	float psig_pressure_1;
	float psig_pressure_2;
	char timestamp[50];
	bool ac_line_status;
	bool ac_switch_status;
	float o2_volume_remaining;
	float o2_time_remaining;
	uint8_t number_of_kegs;
	float total_keg_volume;
	float total_reservoir_volume;
	float res_volume_max;
	float o2_voltage;
	float system_temperature;
	float system_humidity;
	float compressor_temperature;
	uint8_t alarm_status;
	bool alarm_o2;
	uint8_t local_recording_status;
	uint8_t sd_alarm_status;			// *** need to change: secondary_alarm_status
	uint8_t technical_alarm_status;
	uint8_t warning_alarm_status;
	uint8_t mpr_state;
	uint8_t cellular_counter;
	float avg_tank_pressure;
	float ac_load_0;
	float ac_load_1;
	float ac_load_2;
	float ac_load_3;
	float battery_voltage;
	uint8_t user_notification;
	
	// helper data storage
	tmElements_t callbackTime;
};

// SD file Headers, CSV header
struct APP_HEADERS
{
	const char *timestamp		= "Timestamp";
	const char *flowRate		= "LPM";
	const char *tank_pressure	= "Reservoir [PSIG]";
	const char *patient_pressure = "Patient [PSIG]";
	const char *aux_pressure	= "Aux [PSIG]";
	const char *gasVolume		= "O2 Volume Remaining";
	const char *gasTime			= "O2 Time Remaining";
	const char *kegConfig		= "Number of Kegs";
	const char *mainsStatus		= "MAINS AC Status";
	const char *switchStatus	= "MAINS AC Switch Status";
	const char *pcb_temperature	= "PCB Temperature [C]";
	const char *humidity		= "Humidity [%RH]";
	const char *o2percent		= "Oxygen [%]";
	const char *alarmStatus		= "Critical Alarm";
	const char *techStatus		= "Technical Alarm";
	const char *warnStatus		= "Warning Alarm";
	const char *alarmO2Status	= "O2 Alarm Status";
	const char *reservoirSize	= "Reservoir Volume [L]";
	const char *mprStatus		= "MPR STATE";
	const char *batt_volt		= "Battery [V]";
	const char *comp_temp		= "Compressor Temperature [C]";
	const char *ac0				= "AC0 [A]";
	const char *ac1				= "AC1 [A]";
	const char *ac2				= "AC2 [A]";
	const char *ac3				= "AC3 [A]";
};

struct AC_LOAD {	
	float irms = 0;
	float irms_raw = 0;
	//const uint8_t LM_SIZE = 10;
	const uint8_t LM_SIZE = 20;
	float LM[20];
	uint8_t index = 0;
	float sum = 0;
	uint8_t count = 0;
};

struct SYSTEM_TIME {
	time_t callback_time;
	time_t oxygen_vent_start_time = 0;
	time_t low_quality_oxygen_start_time = 0;
	time_t oxygen_concentrator_start_time = 0;
};
extern SYSTEM_TIME sys_time;


struct CELLULAR_DATA {
	bool awake = true;
	std::vector<std::string> data;
};
extern CELLULAR_DATA cellular;

#endif

struct flags_t {
	volatile bool flagDataCollection	= false;					// data collection interval flag
	volatile bool flagVM				= false;					// UI display screen touch interrupt
	volatile bool flagACMains			= false;					// Power line status Flag	
};

extern APP_HEADERS dHeaders;
extern APP_DATA data;
extern AC_LOAD ac_rms_0;
extern AC_LOAD ac_rms_1;
extern AC_LOAD ac_rms_2;
extern AC_LOAD ac_rms_3;


#endif /* APPDATA_H_ */