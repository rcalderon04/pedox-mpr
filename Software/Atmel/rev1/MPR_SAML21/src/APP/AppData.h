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
#include <stdint.h>

#ifdef LPR_SYSTEM_ARCHITECTURE
const float KEG_VOLUME					= 58.67;		// half barrel, [L]
const float DEVILBISS_LPR_PRESSURE_MAX	= 38.5;			// DEVILBISS (HIGH side pressure maximum)
const float AIRSEP_LPR_PRESSURE_MAX		= 30;			// PSIG //27.11
const float AIRSEP_LPR_BACKPRESSURE_MIN = 16.67;		// PSIA
#endif

//#ifdef MPR_SYSTEM_ARCHITECTURE
//const float MPR_MAX_TANK_PRESSURE			= 149.1;		// PSIG
//const float MPR_HYSTERESIS_RESTART_PRESSURE	= 135;			// PSIG
#ifdef MPR_VERSION_100
const float MPR_MAX_TANK_PRESSURE			= 100;			// PSIG
const float MPR_HYSTERESIS_RESTART_PRESSURE	= 90;			// PSIG
const float MPR_BACKPRESSURE_MIN			= 20;			// PSIG
const float MPR_COMP_START_PRESSURE_MIN		= 12;			// PSIG
const uint8_t MPR_OXYGEN_PERCENT_MIN		= 82;			// O2 %

#else if MPR_VERSION_110

const float MPR_MAX_TANK_PRESSURE			= 149.5;		// PSIG
const float MPR_HYSTERESIS_RESTART_PRESSURE	= 135;			// PSIG
const float MPR_BACKPRESSURE_MIN			= 20;			// PSIG
const float MPR_COMP_START_PRESSURE_MIN		= 12;			// PSIG
const uint8_t MPR_OXYGEN_PERCENT_MIN		= 82;			// O2 %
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

#define LED_ON							false
#define LED_OFF							true

#define API_ALARM_INTERVAL				4		// seconds
#define API_LOG_INTERVAL_ALARM			ALARM_1

#define API_CELLULAR_SEND_INTERVAL		15   // iterations of ALARM

#define API_LOCAL_REC_TIMEOUT			10

#define MAX_RX_BUFFER_LENGTH			100
#define MAX_HDLC_FRAME_LENGTH			10

// ADC conversion constants
const float P_LOW_CUTOFF = 0.365;
const float P0_CONV = (3.3-P_LOW_CUTOFF)/P0_MAX_PSI;
const float P1_CONV = (3.3-P_LOW_CUTOFF)/P1_MAX_PSI;
const float O2_CONV = 100/1;							// 0-1V == 0-100%
const float O2_OFFSET = 5;								// calibrate o2 sensor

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
	float o2_voltage;								// removed 9/7/2016, O2 sensor removed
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
	const char *flowRate		= "SLPM";
	const char *pressure		= "PSIG";
	const char *gasVolume		= "O2 Volume Remaining";
	const char *gasTime			= "O2 Time Remaining";
	const char *kegConfig		= "Number of Kegs";
	const char *mainsStatus		= "MAINS AC Status";
	const char *switchStatus	= "MAINS AC Switch Status";
	const char *temperature		= "Temperature [C]";
	const char *humidity		= "Humidity [%RH]";
	const char *o2Voltage		= "Oxygen [mV]";			// removed 9/7/2016, O2 sensor removed
	const char *alarmStatus		= "Alarm Status";
	const char *alarmO2Status	= "O2 Alarm Status";
	const char *reservoirSize	= "Reservoir Volume [L]";
	const char *mprStatus		= "MPR STATE";
};

struct flags_t {
	volatile bool flagDataCollection	= false;					// data collection interval flag
	volatile bool flagVM				= false;					// UI display screen touch interrupt
	volatile bool flagACMains			= false;					// Power line status Flag	
};

extern APP_HEADERS dHeaders;
extern APP_DATA data;


#endif /* APPDATA_H_ */