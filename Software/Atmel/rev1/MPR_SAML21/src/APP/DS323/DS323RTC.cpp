/*
* DS323RTC.cpp
*
* Created: 3/29/2016 6:37:51 PM
* Author: rcalderon
* Company: Intellectual Ventures Laboratory
* Modified: 4/5/2016
* 
*
*
*
EX.	
$	tmElements_t t;
$	DS3232RTC dsRTC = DS3232RTC();
$	dsRTC.init();
$	temp = dsRTC.temperature();
$	dsRTC.squareWave(SQWAVE_NONE);
$	dsRTC.setTime(__DATE__,__TIME__);

$	dsRTC.setInterruptPin(DS3232_INTERRUPT_PIN,DS3232_PINMUX,DS3232_INTERRUPT);
$	dsRTC.alarmInterrupt(ALARM_1,true);
$	dsRTC.attachInterruptCallback(ds_ext_callback); // callback function defined elsewhere
$	dsRTC.clearAlarm(ALARM_1);
$	dsRTC.getTime(t);

$	t.Second = (t.Second + 5) %60;
$	dsRTC.setAlarm(ALM1_MATCH_SECONDS,t);

*/


#include "DS323RTC.h"


static void (*isr_callback)();

// leap year calculator expects year argument as years offset from 1970
#define LEAP_YEAR(Y)     ( ((1970+Y)>0) && !((1970+Y)%4) && ( ((1970+Y)%100) || !((1970+Y)%400) ) )

static  const uint8_t monthDays[]={31,28,31,30,31,30,31,31,30,31,30,31}; // API starts months from 1, this array starts from 0

DS3232RTC::DS3232RTC()
/*
 * DEFAULT CONSTRUCTOR
 */
{
	
}

int DS3232RTC::init()
/*
 * Initialize I2C bus
 */
{
	
	return init(DS323_RTC_SERCOM, DS323_RTC_PIMUX_PAD0, DS323_RTC_PIMUX_PAD1);
	
	//i2c_master_reset(&dev_inst_ds323rtc);	
	//
	///* Initialize and enable device with config. */
	//struct i2c_master_config config;
	//
	///* Initialize config structure and device instance. */
	//i2c_master_get_config_defaults(&config);
	//
	///* Change buffer timeout to something longer. */
	//config.buffer_timeout = 10000;
	//
	//config.pinmux_pad0 = DS323_RTC_PIMUX_PAD0;
	//config.pinmux_pad1 = DS323_RTC_PIMUX_PAD1;
	//
	//// TODO: check RES is OK when multiple devices are connected to same I2C bus
	//// I've had problems with ASF not initializing SPI bus with multiple slaves
	//
	//status_code res = i2c_master_init(&dev_inst_ds323rtc, DS323_RTC_SERCOM, &config);
	//i2c_master_enable(&dev_inst_ds323rtc);
	
}

int DS3232RTC::init(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1)
{
	/*
	//i2c_master_reset(&dev_inst_ds323rtc);
	
	// Initialize and enable device with config. 
	struct i2c_master_config config;
	
	// Initialize config structure and device instance. 
	i2c_master_get_config_defaults(&config);
	
	// Change buffer timeout to something longer. 
	config.buffer_timeout = 10000;
	
	config.pinmux_pad0 = pinmux_pad0;
	config.pinmux_pad1 = pinmux_pad1;
	
	// TODO: check RES is OK when multiple devices are connected to same I2C bus
	// I've had problems with ASF not initializing SPI bus with multiple slaves
	
	status_code res = i2c_master_init(&dev_inst_ds323rtc, sercom, &config);
	if (res != STATUS_ERR_DENIED) {
		i2c_master_enable(&dev_inst_ds323rtc);
	}else {
		//this->dev_inst_ds323rtc.buffer_timeout = conf.buffer_timeout;
		//this->dev_inst_ds323rtc.hw = sercom;
	}
	return (int)res;
	*/
	
	L21_I2C *i2cMaster;
	i2cMaster = L21_I2C::getInstance();
	int res = i2cMaster->init(sercom,pinmux_pad0,pinmux_pad1);
	dev_inst_ds323rtc = i2cMaster->i2c_master_inst;
	
	return (int)res;
	
}

void DS3232RTC::attachInterruptCallback(void (*isr)())
/*
 * attach CALLBACK function
 * based on EXTINT ASF module, first call this->setInterruptPin(.....)
 */
{
	extint_register_callback(isr, rtc_interrupt, EXTINT_CALLBACK_TYPE_DETECT);
	extint_chan_enable_callback(rtc_interrupt, EXTINT_CALLBACK_TYPE_DETECT);
	isr_callback = isr;
}

void DS3232RTC::detachInterruptCallback()
{
	extint_unregister_callback(isr_callback,rtc_interrupt, EXTINT_CALLBACK_TYPE_DETECT);
	extint_chan_disable_callback(rtc_interrupt, EXTINT_CALLBACK_TYPE_DETECT);
	isr_callback = NULL;
}

void DS3232RTC::setInterruptPin(uint32_t pin, uint32_t pinmux, uint32_t interrupt)
/*
 * configure PIN for EXTINT, requires ASF
 * 
 */
{
	// configure EXTINT for INT pin
	struct extint_chan_conf config_extint_chan;
	extint_chan_get_config_defaults(&config_extint_chan);
	
	// DS3232 INT pin should be pulled up via external resistor or GPIO, so we 
	// always do that here and detect a falling edge
	config_extint_chan.gpio_pin = pin;
	config_extint_chan.gpio_pin_mux = pinmux;
	config_extint_chan.gpio_pin_pull = EXTINT_PULL_UP;
	config_extint_chan.detection_criteria = EXTINT_DETECT_FALLING;
	config_extint_chan.enable_async_edge_detection = true;
	
	extint_chan_set_config(interrupt, &config_extint_chan);
	
	rtc_interrupt_pin = pin;
	rtc_interrupt_pinmux = pinmux;
	rtc_interrupt = interrupt;
}

void DS3232RTC::getTime(tmElements_t &time)
{
	time_t n = get();
	breakTime(n,time);
	
}

BYTE DS3232RTC::setTime(tmElements_t time)
{
	if (time.Year > 99)
	{
		time.Year = CalendarYrToTm(time.Year);
		}else{
		time.Year = y2kYearToTm(time.Year);
	}
	return (write(time));
}

static uint8_t conv2d(const char* p) {
	uint8_t v = 0;
	if ('0' <= *p && *p <= '9')
	v = *p - '0';
	return 10 * v + *++p - '0';
}

void DS3232RTC::setTime (const char* date, const char* time)
/*
*	Use COMPILER TIME to set date time
*/
{
	// sample input: date = "Dec 26 2009", time = "12:34:56"
	uint8_t yOff = conv2d(date + 9);
	// Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec
	uint8_t m;
	
	switch (date[0]) {
		case 'J': m = date[1] == 'a' ? 1 : m = date[2] == 'n' ? 6 : 7; break;
		case 'F': m = 2; break;
		case 'A': m = date[2] == 'r' ? 4 : 8; break;
		case 'M': m = date[2] == 'r' ? 3 : 5; break;
		case 'S': m = 9; break;
		case 'O': m = 10; break;
		case 'N': m = 11; break;
		case 'D': m = 12; break;
	}
	uint8_t d = conv2d(date + 4);
	uint8_t hh = conv2d(time);
	uint8_t mm = conv2d(time + 3);
	uint8_t ss = conv2d(time + 6);
	
	tmElements_t Time;
	Time.Year   = yOff + 2000;
	Time.Month  = m;
	Time.Day    = d;
	Time.Hour   = hh;
	Time.Minute = mm;
	Time.Second = ss;
	
	setTime(Time);
	
	printf("\r\nsetting clock: %s ___ %s\r\n",date,time);
}

time_t DS3232RTC::get()
/*
*	Reads the current time from the RTC and returns it as a time_t       
*	value. 
*	Returns a zero value if an I2C error occurred (e.g. RTC       
*	not present).                                                        
*/
{
	tmElements_t tm;
	
	if ( read(tm) ) return 0;
	return( makeTime(tm) );
}


BYTE DS3232RTC::set(time_t t)
/*
*	Sets the RTC to the given time_t value and clears the                
*	oscillator stop flag (OSF) in the Control/Status register.           
*	Returns the I2C status (zero if successful).                         
*/
{
	tmElements_t tm;

	breakTime(t, tm);
	return ( write(tm) );
}


BYTE DS3232RTC::read(tmElements_t &tm)
/*
*	Reads the current time from the RTC and returns it in a tmElements_t 
*	structure. 
*	Returns the I2C status (zero if successful).              
*/
{
	uint8_t txBuffer;
	uint8_t rxBuffer[tmNbrFields];
	txBuffer = (uint8_t)RTC_SECONDS;
	
	struct i2c_master_packet write_transfer = {
		.address		= RTC_ADDR,
		.data_length	= 1,
		.data			= &txBuffer,
		.ten_bit_address = false,
		.high_speed		= false,
		.hs_master_code	= 0x0,
	};
	
	struct i2c_master_packet read_transfer = {
		.address		= RTC_ADDR,
		.data_length	= tmNbrFields,
		.data			= rxBuffer,
		.ten_bit_address = false,
		.high_speed		= false,
		.hs_master_code = 0x0,
	};
	
	
	// Write
	status = i2c_master_write_packet_wait_no_stop(&dev_inst_ds323rtc,&write_transfer);
	// read
	status = i2c_master_read_packet_wait(&dev_inst_ds323rtc,&read_transfer);
	
	// decode
	tm.Second = bcd2dec(rxBuffer[tmSecond] & ~_BV(DS1307_CH));
	tm.Minute = bcd2dec(rxBuffer[tmMinute]);
	tm.Hour = bcd2dec(rxBuffer[tmHour] & ~_BV(HR1224));
	tm.Wday = bcd2dec(rxBuffer[tmWday]);
	
	tm.Day = bcd2dec(rxBuffer[tmDay]);
	tm.Month = bcd2dec(rxBuffer[tmMonth]);
	tm.Year = y2kYearToTm(bcd2dec(rxBuffer[tmYear] & ~_BV(CENTURY)));
	return 0;
}


BYTE DS3232RTC::write(tmElements_t &tm)
/*
*	Sets the RTC's time from a tmElements_t structure and clears the     
*	oscillator stop flag (OSF) in the Control/Status register.           
*	Returns the I2C status (zero if successful).                         
*/
{
	// data to write buffer
	uint8_t txBuffer[tmNbrFields];
	
	// data ptr
	uint8_t *txptr = txBuffer;
	
	// offset all other bytes
	txBuffer[tmSecond] = dec2bcd(tm.Second);
	txBuffer[tmMinute] = dec2bcd(tm.Minute);
	txBuffer[tmHour] = dec2bcd(tm.Hour);	//sets 24 hour format (Bit 6 == 0)
	txBuffer[tmWday] = dec2bcd(tm.Wday);
	txBuffer[tmDay] = dec2bcd(tm.Day);
	txBuffer[tmMonth] = dec2bcd(tm.Month);
	txBuffer[tmYear] = dec2bcd(tmYearToY2k(tm.Year));
	
	// write data
	writeRTC(RTC_SECONDS,txptr,tmNbrFields);
	
	

	uint8_t s = readRTC(RTC_STATUS);		//read the status register
	writeRTC(RTC_STATUS, s & ~_BV(OSF));	//clear the Oscillator Stop Flag
	
	return (BYTE)status;
}


BYTE DS3232RTC::writeRTC(BYTE addr, BYTE *values, BYTE nBytes)
/*
*	Write multiple bytes to RTC RAM.                                     
*	Valid address range is 0x00 - 0xFF, no checking.          
*	(IN)	addr	- DS3232 register address (point to where to write)
*	(IN)	*values - values to be writting 
*	(IN)	nBytes	- number to bytes of *values                                                               
*	Returns the I2C status (zero if successful).                         
*/
{
	uint8_t txBuffer[nBytes+1];
	uint8_t *txptr = txBuffer;

	// prefix data with REG ADDR
	txBuffer[0] = addr;
	for (BYTE i=1; i<nBytes + 1; i++) {
		txBuffer[i] = (*values);
		values = values + 1;
	}
	
	struct i2c_master_packet write_transfer = {
		.address		= RTC_ADDR,
		.data_length	= nBytes+1,
		.data			= txptr,
		.ten_bit_address = false,
		.high_speed		= false,
		.hs_master_code	= 0x0,
	};
	
	// write
	status = i2c_master_write_packet_wait(&dev_inst_ds323rtc,&write_transfer);

	return (BYTE)status;
}


BYTE DS3232RTC::writeRTC(BYTE addr, BYTE value)
/*
*	Write a single byte to RTC RAM.                                      
*	Valid address range is 0x00 - 0xFF, no checking.         
*	(IN)	addr	- DS3232 register address
*	(IN)    value   - values to be written    
*	Returns the I2C status (zero if successful).                         
*/
{
	return ( writeRTC(addr, &value, 1) );
}

BYTE DS3232RTC::readRTC(BYTE addr, BYTE *values, BYTE nBytes)
/*
 *	Read multiple bytes from RTC RAM.
 *	Valid address range is 0x00 - 0xFF, no checking.
 *	(IN)	addr	- DS3232 register address
 *	(OUT)	*values	- pointer to READ BUFFER
 *	(IN)	nBytes	- number to bytes to read
 *	Returns the I2C status (zero if successful).    
 */
{
	uint8_t txBuffer = addr;
	uint8_t rxBuffer[nBytes];
	
	struct i2c_master_packet write_transfer = {
		.address		= RTC_ADDR,
		.data_length	= 1,
		.data			= &txBuffer,
		.ten_bit_address = false,
		.high_speed		= false,
		.hs_master_code	= 0x0,
	};
	
	struct i2c_master_packet read_transfer = {
		.address		= RTC_ADDR,
		.data_length	= nBytes,
		.data			= rxBuffer,
		.ten_bit_address = false,
		.high_speed		= false,
		.hs_master_code = 0x0,
	};
	
	// Write
	status = i2c_master_write_packet_wait_no_stop(&dev_inst_ds323rtc,&write_transfer);
	status = i2c_master_read_packet_wait(&dev_inst_ds323rtc,&read_transfer);
	//BYTE rxptr = &rx
	
	(*values) = (*rxBuffer);
	return (BYTE)status;
}

BYTE DS3232RTC::readRTC(BYTE addr)
/*
 *	Read a single byte from RTC RAM.                                     
 *	Valid address range is 0x00 - 0xFF, no checking.
 *	(IN)	addr	- DS3232 resister address
 *	Returns the BYTE read  
 */
{
	BYTE b;
	
	readRTC(addr, &b, 1);
	return b;
}

void DS3232RTC::setAlarm(ALARM_TYPES_t alarmType, tmElements_t time)
{
	setAlarm(alarmType,time.Second,time.Minute,time.Hour,time.Day);	
}

void DS3232RTC::setAlarm(ALARM_TYPES_t alarmType, BYTE seconds, BYTE minutes, BYTE hours, BYTE daydate)
/*
*	Set an alarm time. Sets the alarm registers only.  To cause the      
*	INT pin to be asserted on alarm match, use alarmInterrupt().         
*	This method can set either Alarm 1 or Alarm 2, depending on the      
*	value of alarmType (use a value from the ALARM_TYPES_t enumeration). 
*	When setting Alarm 2, the seconds value must be supplied but is      
*	ignored, recommend using zero. (Alarm 2 has no seconds register.)   
*/
{
	uint8_t addr;
	
	seconds = dec2bcd(seconds);
	minutes = dec2bcd(minutes);
	hours = dec2bcd(hours);
	daydate = dec2bcd(daydate);
	if (alarmType & 0x01) seconds	|= _BV(A1M1);
	if (alarmType & 0x02) minutes	|= _BV(A1M2);
	if (alarmType & 0x04) hours		|= _BV(A1M3);
	if (alarmType & 0x10) hours		|= _BV(DYDT);
	if (alarmType & 0x08) daydate	|= _BV(A1M4);
	
	if ( !(alarmType & 0x80) ) {    //alarm 1
		addr = ALM1_SECONDS;
		writeRTC(addr++, seconds);
	}
	else {
		addr = ALM2_MINUTES;
	}
	writeRTC(addr++, minutes);
	writeRTC(addr++, hours);
	writeRTC(addr++, daydate);
}

void DS3232RTC::clearAlarm(BYTE alarmNumber){
	uint8_t status, newstatus;
	status = readRTC(RTC_STATUS);
	newstatus = status & ~(1 << alarmNumber - 1);
	
	writeRTC(RTC_STATUS,newstatus);
}

/*----------------------------------------------------------------------*
* Set an alarm time. Sets the alarm registers only.  To cause the      *
* INT pin to be asserted on alarm match, use alarmInterrupt().         *
* This method can set either Alarm 1 or Alarm 2, depending on the      *
* value of alarmType (use a value from the ALARM_TYPES_t enumeration). *
* However, when using this method to set Alarm 1, the seconds value    *
* is set to zero. (Alarm 2 has no seconds register.)                   *
*----------------------------------------------------------------------*/
void DS3232RTC::setAlarm(ALARM_TYPES_t alarmType, BYTE minutes, BYTE hours, BYTE daydate)
{
	setAlarm(alarmType, 0, minutes, hours, daydate);
}


void DS3232RTC::alarmInterrupt(BYTE alarmNumber, bool interruptEnabled)
/*
*	Enable or disable an alarm "interrupt" which asserts the INT pin     
*	on the RTC.   
*	(IN)	alarmNumber			- DS3232 internal alarm number 
*	(IN)	interruptEnabled	- to enable or not                                         
*/
{
	uint8_t controlReg, mask;
	
	controlReg = readRTC(RTC_CONTROL);
	mask = _BV(A1IE) << (alarmNumber - 1);
	if (interruptEnabled)
	controlReg |= mask;
	else
	controlReg &= ~mask;
	writeRTC(RTC_CONTROL, controlReg);
}


bool DS3232RTC::alarm(BYTE alarmNumber)
/*
*	Returns true or false depending on whether the given alarm has been  
*	triggered, and resets the alarm flag bit.               
*	(IN)	alarmNumber	- DS3232 internal alarm number         
*	NOTE: Had issues with this function scrambling the stored TIME    
*/
{
	uint8_t statusReg, mask;
	
	statusReg = readRTC(RTC_STATUS);
	mask = _BV(A1F) << (alarmNumber - 1);
	if (statusReg & mask) {
		statusReg &= ~mask;
		writeRTC(RTC_STATUS, statusReg);
		return true;
	}
	else {
		return false;
	}
}

uint8_t DS3232RTC::readStatusReg(void)
/*read status register, return BYTE*/
{
	return readRTC(RTC_STATUS);
}

uint8_t DS3232RTC::readControlReg(void)
/*read control register, return BYTE*/
{
	return readRTC(RTC_CONTROL);
}


void DS3232RTC::squareWave(SQWAVE_FREQS_t freq)
/*
*	Enable or disable the square wave output.                            
*	Use a value from the SQWAVE_FREQS_t enumeration for the parameter.   
*	(IN)	freq	- predefined output frequency 
*/
{
	uint8_t controlReg;

	controlReg = readRTC(RTC_CONTROL);
	if (freq >= SQWAVE_NONE) {
		controlReg |= _BV(INTCN);
	}
	else {
		controlReg = (controlReg & 0xE3) | (freq << RS1);
	}
	writeRTC(RTC_CONTROL, controlReg);
}


bool DS3232RTC::oscStopped(bool clearOSF)
/*
*	Returns the value of the oscillator stop flag (OSF) bit in the       
*	control/status register which indicates that the oscillator is or    
*	was stopped, and that the timekeeping data may be invalid.           
*	Optionally clears the OSF bit depending on the argument passed.      
*/
{
	uint8_t s = readRTC(RTC_STATUS);    //read the status register
	bool ret = s & _BV(OSF);            //isolate the osc stop flag to return to caller
	if (ret && clearOSF) {              //clear OSF if it's set and the caller wants to clear it
		writeRTC( RTC_STATUS, s & ~_BV(OSF) );
	}
	return ret;
}

int DS3232RTC::temperature(void)
/*
*	Returns the temperature in Celsius times four.                       
*/
{
	union int16_byte {
		int i;
		BYTE b[2];
	} rtcTemp;
	
	rtcTemp.b[0] = readRTC(TEMP_LSB);
	rtcTemp.b[1] = readRTC(TEMP_MSB);
	return rtcTemp.i / 64;
}

/*----------------------------------------------------------------------*
* Decimal-to-BCD conversion                                            *
*----------------------------------------------------------------------*/
uint8_t DS3232RTC::dec2bcd(uint8_t n)
{
	return n + 6 * (n / 10);
}

/*----------------------------------------------------------------------*
* BCD-to-Decimal conversion                                            *
*----------------------------------------------------------------------*/
uint8_t __attribute__ ((noinline)) DS3232RTC::bcd2dec(uint8_t n)
{
	return n - 6 * (n >> 4);
}

time_t makeTime(tmElements_t &tm){
	// assemble time elements into time_t
	// note year argument is offset from 1970 (see macros in time.h to convert to other formats)
	// previous version used full four digit year (or digits since 2000),i.e. 2009 was 2009 or 9
	
	int i;
	uint32_t seconds;

	// seconds from 1970 till 1 jan 00:00:00 of the given year
	seconds= tm.Year*(SECS_PER_DAY * 365);
	for (i = 0; i < tm.Year; i++) {
		if (LEAP_YEAR(i)) {
			seconds +=  SECS_PER_DAY;   // add extra days for leap years
		}
	}
	
	// add days for this year, months start from 1
	for (i = 1; i < tm.Month; i++) {
		if ( (i == 2) && LEAP_YEAR(tm.Year)) {
			seconds += SECS_PER_DAY * 29;
			} else {
			seconds += SECS_PER_DAY * monthDays[i-1];  //monthDay array starts from 0
		}
	}
	seconds+= (tm.Day-1) * SECS_PER_DAY;
	seconds+= tm.Hour * SECS_PER_HOUR;
	seconds+= tm.Minute * SECS_PER_MIN;
	seconds+= tm.Second;
	return (time_t)seconds;
}

void breakTime(time_t timeInput, tmElements_t &tm){
	// break the given time_t into time components
	// this is a more compact version of the C library localtime function
	// note that year is offset from 1970 !!!

	uint8_t year;
	uint8_t month, monthLength;
	uint32_t time;
	unsigned long days;

	time = (uint32_t)timeInput;
	tm.Second = time % 60;
	time /= 60; // now it is minutes
	tm.Minute = time % 60;
	time /= 60; // now it is hours
	tm.Hour = time % 24;
	time /= 24; // now it is days
	tm.Wday = ((time + 4) % 7) + 1;  // Sunday is day 1
	
	year = 0;
	days = 0;
	while((unsigned)(days += (LEAP_YEAR(year) ? 366 : 365)) <= time) {
		year++;
	}
	tm.Year = year; // year is offset from 1970
	
	days -= LEAP_YEAR(year) ? 366 : 365;
	time  -= days; // now it is days in this year, starting at 0
	
	days=0;
	month=0;
	monthLength=0;
	for (month=0; month<12; month++) {
		if (month==1) { // February
			if (LEAP_YEAR(year)) {
				monthLength=29;
				} else {
				monthLength=28;
			}
			} else {
			monthLength = monthDays[month];
		}
		
		if (time >= monthLength) {
			time -= monthLength;
			} else {
			break;
		}
	}
	tm.Month = month + 1;  // jan is month 1
	tm.Day = time + 1;     // day of month
}