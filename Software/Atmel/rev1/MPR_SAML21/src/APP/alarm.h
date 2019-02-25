/*
 * alarm.h
 *
 * Created: 10/12/2016 11:37:32 AM
 *  Author: rcalderon
 */ 


#ifndef ALARM_H_
#define ALARM_H_

#include "conf_board.h"

#if (MPR_VERSION_CONFIG == 100)

#define LOW_O2_QUAL_ALARM_DIVISOR		16			// 1/16 duty
#define LOW_O2_YIELD_ALARM_DIVISOR		8			// 1/8 duty
#define LOW_O2_ALARM_DIVISOR			1			// CONTINIUOUS
#define NONE_ALARM_DIVISOR				0			// OFF


const float underpressure_multiplier = 0.03;		// 3% of full pressure rating
const float overpressure_multiplier = 1.2;
const float empty_tank_cutoff_time_remaining = 5;	// minutes
const float empty_tank_cutoff_yield_threshold = 15;	// minutes
const float minumum_o2_flow = 0.4;					// LPM
const float ALARM_TANK_EMPTY_RED = (MPR_MAX_TANK_PRESSURE * .03);

enum alarm_state {
	ALARM_NONE = 0,
	ALARM_ALLOW_AIRSEP_CTRL,
	ALARM_STARTUP,
	ALARM_LOW_PRESSURE,
	ALARM_HIGH_PRESSURE,
	ALARM_LOW_02_QUAL,
	ALARM_HIGH_TEMP,
	ALARM_POWER_FAILURE_LOW_O2,
	ALARM_POWER_FAILURE_LOW_O2_YIELD,
	ALARM_SILENCE,
	ALARM_SD_NOT_FOUND,
	ALARM_SD_WRITE_ERROR,
};
#endif

#if (MPR_VERSION_CONFIG == 111)

#define FLOW_CAL_ERR_ALARM_DIVISOR		12			// 1/16 duty
#define LOW_O2_QUAL_ALARM_DIVISOR		12			// 1/16 duty
#define LOW_BATTERY_ALARM_DIVISOR		12			// 1/16 duty
#define LOW_O2_YIELD_ALARM_DIVISOR		8			// 1/8 duty
#define LOW_O2_ALARM_DIVISOR			1			// CONTINIUOUS
#define NONE_ALARM_DIVISOR				0			// OFF


const float underpressure_multiplier			= 0.03;		// 3% of full pressure rating
const float overpressure_multiplier				= 1.2;
const float empty_tank_cutoff_time_remaining	= 5;	// minutes
const float empty_tank_cutoff_yield_threshold	= 15;	// minutes
const float minumum_o2_flow						= 0.4;	// LPM
const float ALARM_TANK_EMPTY_RED				= 20;	// PSIG			//(MPR_MAX_TANK_PRESSURE * .03);
const float compressor_overcurrent				= 5;	// amps
const float compressor_undercurrent				= .2;	// amps
const float compressor_overtemp					= 45;	// Celsius
const float pcb_overtemp						= 50;	// Celsius
const float battery_depletion_yield				= 3.7;	// volts
const float battery_depletion					= 3.55;	// volts
const float battery_depletion_hysteresis		= 3.6;	// volts
const float rotameter_overpressure				= 30;	// psig
const float roatmeter_underpressure				= 15;	// psig

#define failure_bypass_timeout			900			// seconds
#define O2_VENT_TIMEOUT					30			// seconds, allow FANS time to vent chamber in case of O2 leak

// added on FIELD STUDY - Feb 12, 2019, v1.1.1-rc.15
#define O2_ALARM_MIN_PERIOD				2			// minutes, minimum time of continuous low quality alarm
#define O2_TRANSIENT_TIMEOUT			2			// minutes, time after a power outage before O2 alarm can become active



struct oxygen_vent_struct {
	bool was_power_outage = true;
};
extern oxygen_vent_struct oxygenVent;

struct technical_alarm_struct {
	bool failure_bypass_flag = false;
	bool failure_drain_flag = false;
	//tmElements_t failure_bypass_time;
	time_t failure_bypass_time;
};
extern technical_alarm_struct tAlarmStruct;

enum alarm_state {
	ALARM_NONE = 0,
	ALARM_ALLOW_AIRSEP_CTRL,
	ALARM_STARTUP,
	ALARM_LOW_PRESSURE,
	ALARM_HIGH_PRESSURE,
	ALARM_LOW_02_QUAL,
	ALARM_HIGH_TEMP,
	ALARM_POWER_FAILURE_LOW_O2,
	ALARM_POWER_FAILURE_LOW_O2_YIELD,
	ALARM_SILENCE,
	ALARM_SD_NOT_FOUND,
	ALARM_SD_WRITE_ERROR,
	ALARM_COMP_FAILURE,
	ALARM_PCB_OVER_TEMP,
	ALARM_BATTERY_DEPLETION,
	ALARM_BATTERY_DEPLETION_YIELD,
	ALARM_FLOW_CAL_ERR,
	ALARM_FLOW_LOW_PRESSURE
};

#define ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK		1 << 0
#define ALARM_BATTERY_DEPLETION_CRITICAL_MSK		1 << 1
#define ALARM_LOW_02_QUAL_CRITICAL_MSK				1 << 2

#define ALARM_COMP_FAILURE_TECHNICAL_MSK			1 << 0
#define ALARM_PCB_OVER_TEMP_TECHNICAL_MSK			1 << 1
#define ALARM_FLOW_CAL_ERR_TECHNICAL_MSK			1 << 2
#define ALARM_FLOW_LOW_PRESSURE_TECHNICAL_MSK		1 << 3
#endif

#endif /* ALARM_H_ */