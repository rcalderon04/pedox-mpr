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

#define LOW_O2_QUAL_ALARM_DIVISOR		16			// 1/16 duty
#define LOW_BATTERY_ALARM_DIVISOR		16			// 1/16 duty
#define LOW_O2_YIELD_ALARM_DIVISOR		8			// 1/8 duty
#define LOW_O2_ALARM_DIVISOR			1			// CONTINIUOUS
#define NONE_ALARM_DIVISOR				0			// OFF


const float underpressure_multiplier			= 0.03;		// 3% of full pressure rating
const float overpressure_multiplier				= 1.2;
const float empty_tank_cutoff_time_remaining	= 5;	// minutes
const float empty_tank_cutoff_yield_threshold	= 15;	// minutes
const float minumum_o2_flow						= 0.4;					// LPM
const float ALARM_TANK_EMPTY_RED				= 15;	// PSIG			//(MPR_MAX_TANK_PRESSURE * .03);
const float compressor_overcurrent				= 5;	// amps
const float compressor_undercurrent				= .5;	// amps
const float compressor_overtemp					= 45;	// Celsius
const float pcb_overtemp						= 50;	// Celsius
const float battery_depletion_yield				= 3.5;	// volts
const float battery_depletion					= 3.4;	// volts
const float rotameter_overpressure				= 30;	// psig
const float roatmeter_underpressure				= 15;	// psig

#define failure_bypass_timeout			15			// minutes

struct technical_alarm_struct {
	bool failure_bypass_flag = false;
	bool failure_drain_flag = false;
	tmElements_t failure_bypass_time;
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

#endif

#endif /* ALARM_H_ */