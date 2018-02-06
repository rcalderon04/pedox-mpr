/*
 * command_set.h
 *
 * Created: 9/8/2016 11:10:00 AM
 *  Author: rcalderon
 */


#ifndef COMMAND_SET_H_
#define COMMAND_SET_H_


enum serial_commands {
	COMMAND_ERROR = 0,
	COMMAND_TIMESYNC,
	COMMAND_RESET,
	COMMAND_RQST_TS,
  COMMAND_RELAY,
	COMMAND_DATA,
	COMMAND_GENERIC_EVENT,
	COMMAND_SET_LOC_REC,
};

enum serial_responses {
	RESPONSE_ERROR = 0,
	RESPONSE_VERSION,
	RESPONSE_RESET,
};


#endif /* COMMAND_SET_H_ */
