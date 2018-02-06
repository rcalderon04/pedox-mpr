/* 
* DS323RTC.h
*
* Created: 3/29/2016 6:37:52 PM
* Author: rcalderon
*/


#ifndef __DS323RTC_H__
#define __DS323RTC_H__

#include "L21_I2C.h"
#include "extint.h"
#include "extint_callback.h"
#include "conf_extint.h"

#include "TimeLib.h"
#include <integer.h>
#include <board.h>
#include <compiler.h>
#include <i2c_common.h>
#include <i2c_master.h>

#include <string.h>

#ifndef DS323_RTC_SERCOM

#define DS323_RTC_SERCOM		EXT3_I2C_MODULE
#define DS323_RTC_PIMUX_PAD0	EXT3_I2C_SERCOM_PINMUX_PAD0
#define DS323_RTC_PIMUX_PAD1	EXT3_I2C_SERCOM_PINMUX_PAD1

#endif //ds323_rtc_sercom

//DS3232 I2C Address
#define RTC_ADDR				0x68

//DS3232 Register Addresses
#define RTC_SECONDS				0x00
#define RTC_MINUTES				0x01
#define RTC_HOURS				0x02
#define RTC_DAY					0x03
#define RTC_DATE				0x04
#define RTC_MONTH				0x05
#define RTC_YEAR				0x06
#define ALM1_SECONDS			0x07
#define ALM1_MINUTES			0x08
#define ALM1_HOURS				0x09
#define ALM1_DAYDATE			0x0A
#define ALM2_MINUTES			0x0B
#define ALM2_HOURS				0x0C
#define ALM2_DAYDATE			0x0D
#define RTC_CONTROL				0x0E
#define RTC_STATUS				0x0F
#define RTC_AGING				0x10
#define TEMP_MSB				0x11
#define TEMP_LSB				0x12
#define SRAM_START_ADDR			0x14    //first SRAM address
#define SRAM_SIZE				236     //number of bytes of SRAM

//Alarm mask bits
#define A1M1					7
#define A1M2					7
#define A1M3					7
#define A1M4					7
#define A2M2					7
#define A2M3					7
#define A2M4					7

//Control register bits
#define EOSC					7
#define BBSQW					6
#define CONV					5
#define RS2						4
#define RS1						3
#define INTCN					2
#define A2IE					1
#define A1IE					0

//Status register bits
#define OSF						7
#define BB32KHZ					6
#define CRATE1					5
#define CRATE0					4
#define EN32KHZ					3
#define BSY						2
#define A2F						1
#define A1F						0

//Square-wave output frequency (TS2, RS1 bits)
enum SQWAVE_FREQS_t {
	SQWAVE_1_HZ, 
	SQWAVE_1024_HZ, 
	SQWAVE_4096_HZ, 
	SQWAVE_8192_HZ, 
	SQWAVE_NONE
};

//Alarm masks
enum ALARM_TYPES_t {
	ALM1_EVERY_SECOND			= 0x0F,
	ALM1_MATCH_SECONDS			= 0x0E,
	ALM1_MATCH_MINUTES			= 0x0C,     //match minutes *and* seconds
	ALM1_MATCH_HOURS			= 0x08,     //match hours *and* minutes, seconds
	ALM1_MATCH_DATE				= 0x00,     //match date *and* hours, minutes, seconds
	ALM1_MATCH_DAY				= 0x10,     //match day *and* hours, minutes, seconds
	ALM2_EVERY_MINUTE			= 0x8E,
	ALM2_MATCH_MINUTES			= 0x8C,     //match minutes
	ALM2_MATCH_HOURS			= 0x88,     //match hours *and* minutes
	ALM2_MATCH_DATE				= 0x80,     //match date *and* hours, minutes
	ALM2_MATCH_DAY				= 0x90,     //match day *and* hours, minutes
};

#define ALARM_1					1                  //constants for calling functions
#define ALARM_2					2

//Other
#define DS1307_CH				7               //for DS1307 compatibility, Clock Halt bit in Seconds register
#define HR1224					6               //Hours register 12 or 24 hour mode (24 hour mode==0)
#define CENTURY					7               //Century bit in Month register
#define DYDT					6               //Day/Date flag bit in alarm Day/Date registers

#define _BV(x)					(1 << x)

class DS3232RTC
{
	public:
	
	DS3232RTC();
	int init(void);
	int init(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1);
	
	time_t get(void);   
	void getTime(tmElements_t &t);
	BYTE setTime(tmElements_t time);
	void setTime (const char* date, const char* time);
	
	BYTE set(time_t t);
	BYTE read(tmElements_t &tm);
	BYTE write(tmElements_t &tm);
	BYTE writeRTC(BYTE addr, BYTE *values, BYTE nBytes);
	BYTE writeRTC(BYTE addr, BYTE value);
	BYTE readRTC(BYTE addr, BYTE *values, BYTE nBytes);
	BYTE readRTC(BYTE addr);
	void setAlarm(ALARM_TYPES_t alarmType, tmElements_t time);
	void setAlarm(ALARM_TYPES_t alarmType, BYTE seconds, BYTE minutes, BYTE hours, BYTE daydate);
	void setAlarm(ALARM_TYPES_t alarmType, BYTE minutes, BYTE hours, BYTE daydate);
	void clearAlarm(BYTE alarmNumber);
		
	void alarmInterrupt(BYTE alarmNumber, bool alarmEnabled);
	bool alarm(BYTE alarmNumber);
	void squareWave(SQWAVE_FREQS_t freq);
	bool oscStopped(bool clearOSF = true);  //defaults to clear the OSF bit if argument not supplied
	int temperature(void);	
	
	uint8_t readControlReg(void);
	uint8_t readStatusReg(void);
	
	void attachInterruptCallback(void (*isr)());
	void detachInterruptCallback();
	void setInterruptPin(uint32_t pin, uint32_t pinmux, uint32_t interrupt);
			
	// public for testing
	struct i2c_master_module dev_inst_ds323rtc;
	
	private:
	uint8_t dec2bcd(uint8_t n);
	static uint8_t bcd2dec(uint8_t n);
	
	uint32_t rtc_interrupt_pin;
	uint32_t rtc_interrupt_pinmux;
	uint32_t rtc_interrupt;
	
	struct i2c_master_config conf;
	
	status_code status;
};

#endif //__DS323RTC_H__
