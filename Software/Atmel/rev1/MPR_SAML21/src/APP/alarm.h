/*
 * alarm.h
 *
 * Created: 10/12/2016 11:37:32 AM
 *  Author: rcalderon
 */ 


#ifndef ALARM_H_
#define ALARM_H_

const float empty_tank_cutoff_pressure = 0.03;		// 3% of full pressure rating
const float overpressure_multiplier = 1.2;
const float empty_tank_cutoff_time_remaining = 5;	// minutes
const float empty_tank_cutoff_yield_threshold = 15;	// minutes
const float minumum_o2_flow = 0.4;					// LPM
const float ALARM_TANK_EMPTY_RED = (MPR_MAX_TANK_PRESSURE * empty_tank_cutoff_pressure);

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




#endif /* ALARM_H_ */