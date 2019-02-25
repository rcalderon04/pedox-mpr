/*
* API.cpp
*
* Created: 2/29/2016 3:16:06 PM
*  Author: rcalderon
*/
#include "API.h"


#include "display.h"
#include "reset.h"
#include "rtc_calendar.h"
#include "delay.h"

void (*touchscreenTagReceiver)(uint8_t) = touchScreenHandler;

#define LPR_HEADER "Start LPR"
#define MPR_HEADER "Start MPR"

// ZEPHYR flow meter
HW_ZEPHYR flowMeter = HW_ZEPHYR();

// RTC
DS3232RTC dsRTC = DS3232RTC();
//DATE_TIME rtc;

// SD interface
SD_DATA_LOGGER logger = SD_DATA_LOGGER();

// Temperature/Humidity sensor
SHT31 sht = SHT31();
SHT31 compressor_enviro = SHT31();


// ADC interface
//L21_ADC adc19 = L21_ADC(19);	// used in main.cpp
//L21_ADC adc18 = L21_ADC(18);
// create ADC object
L21_ADC adc = L21_ADC(O2_ADC_CH);


// external processor COMM interface
EXT_COMM particle = EXT_COMM();
EXT_COMM cdc_uart = EXT_COMM();

HDLC hdlc = HDLC(&send_character,&hdlc_command_router,MAX_HDLC_FRAME_LENGTH);

// Globals
char logFile[100];							// SD card file name holder

// Need to move these into CLASS
struct tcc_module tcc_instance;
struct tcc_config config_tcc;


uint8_t comm_rx_buffer[50];					// USART buffer
volatile uint8_t * rxPtr = comm_rx_buffer;	// volatile pointer for callback
std::vector<uint8_t> rxBuff;				// vector for USART parsing

APP_DATA data;								// global data structure
APP_HEADERS dHeaders;						// global data header, for SD
flags_t flags;								// global flag structure
technical_alarm_struct tAlarmStruct;		// technical alarm logic holder
oxygen_vent_struct oxygenVent;				// oxygen vent holder
SYSTEM_TIME sys_time;	

AC_LOAD ac_rms_0;
AC_LOAD ac_rms_1; 
AC_LOAD ac_rms_2;
AC_LOAD ac_rms_3;								// AC load structure

CELLULAR_DATA cellular;						// wireless data structure

void rtcCallback(){
	flags.flagDataCollection = true;
}

float get_discharge_mass_flow(float density, float pressure) 
/*
 *	calculate gas discharge through an orifice. Orifice restriction and tube length resistance are constants 
 *	empirically determined on the device
 *	(IN)		density - [kg/m^3]
 *	(IN)		pressure - Pascals [Pa -- kg/(m*s^2)]
 *	(RETURN)	mass flow through orifice, based on system discharge coefficient
 
 *  qm=(Cd/sqrt(1-beta^4)))*epsilon*(pi/4)*d^2*sqrt(2*rho*(p2-pq))
*/
{
	/* LPR SETUP
	static float discharge_coeff = \
		.752239 / (sqrt(1-pow(.000508f/.003175f,4))) * ((PI * pow(.000508f,2))/4); 
	*/
	
	// empirically determined from A001
	static float discharge_coeff = \
		1.25 / (sqrt(1-pow(.000508f/.003175f,4))) * 0.8262993 * (PI/4) * pow(.000508f,2);
	return (discharge_coeff * sqrt(2*density*(pressure - (float)STP_PA)));
}

float get_oxygen_mass(APP_DATA *appData, float pressure) 
/*
 *	(IN)		pressure - Pascals [kg/(m*s^2)]
 *	(RETURN)	[kg] of oxygen
*/
{
	// using PASCALS, so volume needs to be in m^3
	float molesOxy = (pressure * (appData->total_reservoir_volume / 1000.0f)) / (GAS_CONSTANT * (appData->system_temperature + STP_TEMPERATURE));
	return (molesOxy * (float)OXYGEN_MOLAR_MASS) / 1000.0f;
}

float get_oxygen_density(APP_DATA *appData, float pressure) {
	return pressure * OXYGEN_MOLAR_MASS / (GAS_CONSTANT * (appData->system_temperature + STP_TEMPERATURE));
}

float get_gas_volume_remaining(APP_DATA *appData, float pressure)
/*
 *	PV = nRT		get gas volume @ STP
 *	uses measured TEMPERATURE and RESERVOIR VOLUME for Ideal gas law and conversion to STP
 *	(IN)		p2	- pressure to be evaluated  [PSIA]
 *	(RETURN)	liters remaining [L]
*/
{
	if (appData->psig_pressure_1 != 0) {
		return (( pressure * appData->total_reservoir_volume * STP_TEMPERATURE) / \
			((appData->system_temperature + STP_TEMPERATURE) * STP_PSIA));
	}
	return -1;
}

float psi_to_pascals(float psi)
/*
 *	(IN)		psi - psi to convert [PSIA]
 *	(RETURN)	Pascals
*/
{
	return (psi  * 6894.76f);
}

#if (MPR_VERSION_CONFIG == 111)
float get_gas_time_remaining(APP_DATA &appData)
/*
 *	HELPER FUNCTION, stores O2 gas volume and time time remaining (based on flow rate)
 *	these functions are only useful when TANK constants are properly set
 *	NOTE: gas time remaining is a piecewise function as the system has a pressure regulator. Thus time remaining is linear
 *		until pressure regulator minimum backpressure and SQRT (mass flow) after. Operating region is based on TANK PRESSURE
 *		and pressure regulator
 *
 *	(IN)		appData - structure to application data
 *	(RETURN)	float	- O2 time remaining (minutes)
 */
{
	float time_linear_region = 0;
	float oxyMass = 0;
	float oxyDensity = 0;
	float massFlow = 0;
	float linearVolume = 0;
	float expVolume = 0;
	
	// Change a few lines so EMPTY can be different than 1ATM
	// MPR_EMPTY_OFFSET
	// need to check accuracy
	
	float expRegionPressure = (appData.psig_pressure_0 + STP_PSIA);
	// removed 1ATM so we don't use residual oxygen ATM, which cannot be removed
	
	//if (appData.psig_pressure_0 >= (MPR_BACKPRESSURE_MIN - STP_PSIA)) {
	if (appData.psig_pressure_0 >= MPR_BACKPRESSURE_MIN) {
		// use linear region calculation
		
		// Linear region threshold is PRESSURE REGULATOR BACKPRESSURE
		//linearVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 + STP_PSIA) - MPR_BACKPRESSURE_MIN);
		linearVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 - MPR_BACKPRESSURE_MIN));
		
		// Standard Liters / SLPM
		time_linear_region = linearVolume / appData.slpm_flow_rate;
		
		// liters
		//expVolume = get_gas_volume_remaining(&appData,MPR_BACKPRESSURE_MIN - STP_PSIA);
		expVolume = get_gas_volume_remaining(&appData,MPR_BACKPRESSURE_MIN - MPR_EMPTY_OFFSET);
		
		expRegionPressure = MPR_BACKPRESSURE_MIN + STP_PSIA;
	} else {
		// liters
		//expVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 + STP_PSIA) - STP_PSIA);
		expVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 - MPR_EMPTY_OFFSET));
	}

	// SQRT REGION
	
	// kg
	oxyMass = get_oxygen_mass(&appData,psi_to_pascals(expRegionPressure));
	// kg/m^3
	oxyDensity = oxyMass / (appData.total_reservoir_volume / 1000.0f);
	// kg/s
	massFlow = get_discharge_mass_flow(oxyDensity,psi_to_pascals(expRegionPressure));
	
	
	// liters
	appData.o2_volume_remaining = linearVolume + expVolume;
	// L/s
	float volFlowRate = (massFlow / oxyDensity) * 1000.0f;
	// minutes
	float expTimeRemaining = (expVolume / volFlowRate) / 60.0f;
	// minutes
	appData.o2_time_remaining = (expTimeRemaining + time_linear_region);
	return appData.o2_time_remaining;
}
#endif 

#if (MPR_VERSION_CONFIG == 110 || MPR_VERSION_CONFIG == 100)
float get_gas_time_remaining(APP_DATA &appData)
/*
 *	HELPER FUNCTION, stores O2 gas volume and time time remaining (based on flow rate)
 *	these functions are only useful when TANK constants are properly set
 *	NOTE: gas time remaining is a piecewise function as the system has a pressure regulator. Thus time remaining is linear
 *		until pressure regulator minimum backpressure and SQRT (mass flow) after. Operating region is based on TANK PRESSURE
 *		and pressure regulator
 *
 *	(IN)		appData - structure to application data
 *	(RETURN)	float	- O2 time remaining (minutes)
 */
{
	float time_linear_region = 0;
	float oxyMass = 0;
	float oxyDensity = 0;
	float massFlow = 0;
	float linearVolume = 0;
	float expVolume = 0;
	
	#ifdef PEDOX_V1_SETUP
	float expRegionPressure = (appData.psig_pressure_1 + STP_PSIA);
	
	if (appData.psig_pressure_1 >= (AIRSEP_LPR_BACKPRESSURE_MIN - STP_PSIA)) {
		// use linear region calculation
		
		// Linear region threshold is PRESSURE REGULATOR BACKPRESSURE
		linearVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_1 + STP_PSIA) - AIRSEP_LPR_BACKPRESSURE_MIN);
		// Standard Liters / SLPM
		time_linear_region = linearVolume / appData.slpm_flow_rate;
		
		// liters
		expVolume = get_gas_volume_remaining(&appData,AIRSEP_LPR_BACKPRESSURE_MIN - STP_PSIA);
		
		expRegionPressure = AIRSEP_LPR_BACKPRESSURE_MIN;
	} else {
		// liters
		expVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_1 + STP_PSIA) - STP_PSIA);
	}
	
	#endif
	
	#ifdef MPR_SYSTEM_ARCHITECTURE
	float expRegionPressure = (appData.psig_pressure_0 + STP_PSIA);
	
	if (appData.psig_pressure_0 >= (MPR_BACKPRESSURE_MIN - STP_PSIA)) {
		// use linear region calculation
		
		// Linear region threshold is PRESSURE REGULATOR BACKPRESSURE
		linearVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 + STP_PSIA) - MPR_BACKPRESSURE_MIN);
		// Standard Liters / SLPM
		time_linear_region = linearVolume / appData.slpm_flow_rate;
		
		// liters
		expVolume = get_gas_volume_remaining(&appData,MPR_BACKPRESSURE_MIN - STP_PSIA);
		
		expRegionPressure = MPR_BACKPRESSURE_MIN;
	} else {
		// liters
		expVolume = get_gas_volume_remaining(&appData,(appData.psig_pressure_0 + STP_PSIA) - STP_PSIA);
	}
	#endif	
	// SQRT REGION
	
	// kg
	oxyMass = get_oxygen_mass(&appData,psi_to_pascals(expRegionPressure));
	// kg/m^3
	oxyDensity = oxyMass / (appData.total_reservoir_volume / 1000.0f);
	// kg/s
	massFlow = get_discharge_mass_flow(oxyDensity,psi_to_pascals(expRegionPressure));
	
	
	// liters
	appData.o2_volume_remaining = linearVolume + expVolume;
	// L/s
	float volFlowRate = (massFlow / oxyDensity) * 1000.0f;
	// minutes
	float expTimeRemaining = (expVolume / volFlowRate) / 60.0f;
	// minutes
	appData.o2_time_remaining = (expTimeRemaining + time_linear_region);
	return appData.o2_time_remaining;
}
#endif


void set_reservoir_size(float resVolume) 
/*
 * Set Oxygen Storage reservoir size
 * (IN)	resVolume - volume of reservoir [Liters]
 */
{
	// total volume (system can be daisy chained)
	data.total_reservoir_volume = resVolume;
	
	data.res_volume_max = MPR_MAX_TANK_PRESSURE * data.total_reservoir_volume / STP_PSIA;
}


void write_csv(char *dataArray)
{
	// check RECORDING FLAG
	if (data.local_recording_status) {
		
		char buff[strlen(dataArray) +1];
		for(size_t i = 0; i < strlen(dataArray); i++)
		{
			//char tbuff[20];
			//sprintf(tbuff,"%d",dataArray[i]);
			strcat(buff,&dataArray[i]);
			if (i < strlen(dataArray))
			{
				strcat(buff,",");
			
				}else {
				strcat(buff, "\n");
			}
		}

		//dataArray[strlen(dataArray)] = "\n";
		int res = logger.write(logFile,buff);
	} else {
		// auto initiate TIMER to reestablish RECORDING
		
	}
		
}

int write_app_data_to_particle(char * buff, tmElements_t sysTime) {
	
	int res = 0;
	// check elapsed time
	
	static time_t lastSendTime = makeTime(sysTime);
	time_t currentTime = makeTime(sysTime);
	
	unsigned long int elapsedMinutes = (currentTime - lastSendTime)/60;
	
	wdt_reset_count();
	
	buff[strlen(buff)-1] = 0;
	
	if (elapsedMinutes >= API_CELLULAR_SEND_INTERVAL) {
		// Query particle sleep status
		char b[6];
		sprintf(b,"%d\n",QUERY_PARTICLE_AWAKE);
		particle.write(b);
		
		// ADD TO BUFFER
		memcpy(b,0,sizeof(b));
		sprintf(b,",%d\n",COMMAND_DATA);
		strcat(buff,b);
		
		//cellular.data[cellular.data_size_counter] = buff;
		cellular.data.push_back(buff);
		
		if (cellular.data.size() > 10) {
			cellular.data.erase(cellular.data.begin());
			//cellular.it = cellular.data.cbegin();
		}
		
		
		
		// make this a VECTOR, to hold all data
		if (cellular.awake) {
			cellular.awake = false;
			
			// send BUFFER
			for (uint8_t i = 0; i < cellular.data.size(); i++) {
				//printf("%s\r\n", cellular.data.at(i).c_str());
				
				printf("\r\nsending data to wireless [%d / %d] \r\n",i+1,cellular.data.size());
				printf("%s\r\n",cellular.data[i].c_str());
				
				particle.write(cellular.data[i].c_str());
		
				delay_ms(1000);
			}
			
			// command cellular to sleep
			char bb[10];
			sprintf(bb,",%d\n",COMMAND_PARTICLE_SLEEP);
			particle.write(bb);
			
			cellular.data.clear();
		}
		
		// update LAST SEND TIME
		lastSendTime = makeTime(sysTime);
	}
	
	// end critical section
	//cpu_irq_leave_critical();
	
	//buff[strlen(buff)-1] = 0;
	strcat(buff,"\r\n");
	printf(buff);
	
	
	return res;
	
}

int write_app_data_to_particle(char * buff) {
	int res = 0;
	static uint8_t cellular_send_count = 5;
	
	// enter critical section, SD write, USART write
	//cpu_irq_enter_critical();
	wdt_reset_count();
	
	buff[strlen(buff)-1] = 0;
	
	// TESTING, write to SERIAL
	if (!cellular_send_count--) {
		cellular_send_count = 5;
		char toParticle[150];
		char b[6];
		sprintf(b,",%d\n",COMMAND_DATA);
		strcpy(toParticle,buff);
		strcat(buff,b);
		particle.write(buff);
		printf("writing to particle...\r\n");
	}
	
	// end critical section
	//cpu_irq_leave_critical();
	
	//buff[strlen(buff)-1] = 0;
	strcat(buff,"\r\n");
	printf(buff);
	
	
	return res;
	
}

void command_particle_to_sleep() 

{
	static char buff[6];
	sprintf(buff,"slp,%d\n",COMMAND_PARTICLE_SLEEP);
	particle.write(buff);
	printf("writing to particle...\r\n");
	printf(buff);
}

int write_csv(char * buff, char * head) {
	int res = 0;
		
	// enter critical section, SD write, USART write
	//cpu_irq_enter_critical();
	wdt_reset_count();
	
	// check RECORDING FLAG
	if (data.local_recording_status) {
		if (!bod33_is_detected()) {
			// check for low level VDD, dont write to file system to prevent corruption
			
			// Disable SCREEN interrupts during FILE ACCESS
			//extint_chan_disable_callback(FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
			
			if(!logger.exists(logFile))
			{
				/*
				char head[200];
				sprintf(head,"%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",dHeaders.timestamp,dHeaders.flowRate,dHeaders.pressure, \
				dHeaders.pressure, \
				dHeaders.gasVolume, dHeaders.gasTime, dHeaders.mainsStatus, dHeaders.switchStatus,\
				dHeaders.reservoirSize,dHeaders.temperature,dHeaders.humidity, \
				dHeaders.alarmStatus, dHeaders.alarmO2Status);
				*/
				
				res = logger.write(logFile,head);
				if (res) {
					printf("%s :: log file not found, write error :: %d\r\n",logFile,res);
					return (res);
				}
				
			}
			res	= logger.write(logFile,buff);
			
			port_pin_set_output_level(LED1, LED_OFF);
			
			if (res) printf("%s :: log file data write error :: %d", logFile,res);
			
		} else {
			port_pin_set_output_level(LED1, LED_ON);
			// clear interrupt flag
			bod33_clear_detected();
		}
		
			// re-enable SCREEN TOUCH interrupt
			//extint_chan_enable_callback(FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		
	} else {
		
	}
	
	return res;
}

#if (MPR_VERSION_CONFIG == 100)
int write_csv(APP_DATA d)
{
	char buff[100];
	static uint8_t cellular_send_count = 5;
	int res = 0;
	
	sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%d,%d\n",d.timestamp,d.slpm_flow_rate,d.psig_pressure_0, \
		d.psig_pressure_1, \
		d.o2_volume_remaining, d.o2_time_remaining, d.ac_line_status, d.ac_switch_status, \
		d.total_reservoir_volume,d.system_temperature,d.system_humidity,\
		d.alarm_status, d.alarm_o2);
	
	// enter critical section, SD write, USART write
	//cpu_irq_enter_critical();
	wdt_reset_count();
	
	// check RECORDING FLAG
	if (data.local_recording_status) {
		if (!bod33_is_detected()) {
			
			// check for low level VDD, dont write to file system to prevent corruption
			if(!logger.exists(logFile))
			{
				char head[200];
				sprintf(head,"%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",dHeaders.timestamp,dHeaders.flowRate,dHeaders.pressure, \
				dHeaders.pressure, \
				dHeaders.gasVolume, dHeaders.gasTime, dHeaders.mainsStatus, dHeaders.switchStatus,\
				dHeaders.reservoirSize,dHeaders.temperature,dHeaders.humidity, \
				dHeaders.alarmStatus, dHeaders.alarmO2Status);
				res = logger.write(logFile,head);
				if (res) {
					printf("%s :: log file not found, write error :: %d\r\n",logFile,res);
					return (res);
				}
			
			} 
			res	= logger.write(logFile,buff);
		
			port_pin_set_output_level(LED1, LED_OFF);
			if (res) printf("%s :: log file data write error :: %d", logFile,res);
		
		} else {
				port_pin_set_output_level(LED1, LED_ON);
				// clear interrupt flag
				bod33_clear_detected();
		}
	
	} else {
			
	}
	
	buff[strlen(buff)-1] = 0;
	
	// TESTING, write to SERIAL
	if (!cellular_send_count--) {
		cellular_send_count = 5;
		char toParticle[100];
		char b[6];
		sprintf(b,",%d\n",COMMAND_DATA);
		strcpy(toParticle,buff);
		strcat(buff,b);
		particle.write(buff);
		printf("writing to particle...\r\n");
	}
	
	// end critical section
	//cpu_irq_leave_critical();
	
	//buff[strlen(buff)-1] = 0;
	strcat(buff,"\r\n");
	printf(buff);
	
	
	return res;
}

#endif

#ifdef PEDOX_V1_SETUP

void init_rtc()
{
	struct rtc_calendar_time time;
	struct rtc_calendar_alarm_time alarm;
	
	//system_interrupt_enable(SYSTEM_INTERRUPT_MODULE_RTC);
		
	rtc.init();

	// Software reset is only achieved when DEBUGGING
	// general reprogramming pulls RESET line, so reset is EXTERNAL RESET
	if (SYSTEM_RESET_CAUSE_SOFTWARE == system_get_reset_cause())
	// set RTC to compile time of THIS FILE
		rtc.setTime(__DATE__,__TIME__);
	
	rtc.getTime(&time);
	
	// setup RTC alarm
	alarm.time = time;
	alarm.time.second = alarm.time.second + 10;
	alarm.time.second = alarm.time.second % 60;
	
	// attach ISR and enable alarm
	rtc.attachInterrupt(rtcCallback);
	//rtc.attachInterrupt(acquireLogCallback);
	rtc.setAlarm(&alarm,RTC_CALENDAR_ALARM_MASK_SEC);
	
	// create LOGFILE name
	sprintf(logFile,"0:MPRdata_%d_%d_%d.txt",time.month,time.day,time.year);
	
	// debug, print current time
	printf("\n%d/%d/%u %d:%d:%d\r\n",time.month,time.day,time.year,time.hour,time.minute,time.second);
}
#endif

void init_ds_rtc(){
	
	if (!dsRTC.init()){
		printf("RTC not configured properly");
	}
	
	dsRTC.squareWave(SQWAVE_NONE);
	if (SYSTEM_RESET_CAUSE_SOFTWARE == system_get_reset_cause())
		dsRTC.setTime(__DATE__,__TIME__);
	
	dsRTC.setInterruptPin(DS3232_INTERRUPT_PIN,DS3232_PINMUX,DS3232_INTERRUPT);
	dsRTC.alarmInterrupt(API_LOG_INTERVAL_ALARM,true);
	dsRTC.attachInterruptCallback(acquireLogCallback);
	//dsRTC.attachInterruptCallback(rtcCallback);
	dsRTC.clearAlarm(API_LOG_INTERVAL_ALARM);
}

#if (MPR_VERSION_CONFIG == 111)
void set_alarm_state(alarm_state as) {
	static enum alarm_state prev_state = ALARM_NONE;
	if (as != ALARM_SILENCE) {
		if (as != prev_state) {
		prev_state = as;
			//data.alarm_status = static_cast<uint8_t>(as);
			//data.alarm_status = ALARM_NONE;
			//data.alarm_status = as;//reinterpret_cast<uint8_t>(as);
			switch (as) {
				case (ALARM_NONE):
					buzzer_ctrl(NONE_ALARM_DIVISOR);
					break;
				case (ALARM_LOW_02_QUAL):
					buzzer_ctrl(LOW_O2_QUAL_ALARM_DIVISOR);
					break;
				case (ALARM_POWER_FAILURE_LOW_O2):
					// CREATE CONTINIUOUS ALARM
					buzzer_ctrl(LOW_O2_ALARM_DIVISOR);
					break;
				case (ALARM_BATTERY_DEPLETION):
					buzzer_ctrl(LOW_BATTERY_ALARM_DIVISOR);
					break;
				case (ALARM_FLOW_CAL_ERR):
					buzzer_ctrl(FLOW_CAL_ERR_ALARM_DIVISOR);
					break;
				case (ALARM_POWER_FAILURE_LOW_O2_YIELD):
				// downgraded to WARNING
					break;
				default:
				break;
			}
		}
	} else {
		// SILENCE
		// disable buzzer, keep data status of alarm
		tcc_disable(&tcc_instance);
		//config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);		// PULL LOW
		//config_tcc.counter.oneshot = false;
		//tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
		//tcc_enable(&tcc_instance);
		printf("ALARM SILENCED\r\n");
	}
}
#endif

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
void set_alarm_state(alarm_state as) {
	static enum alarm_state prev_state = ALARM_NONE;
	if (as != ALARM_SILENCE) {
		if (as != prev_state) {
		prev_state = as;
			data.alarm_status = static_cast<uint8_t>(as);
			switch (as) {
				case (ALARM_NONE):
					buzzer_ctrl(NONE_ALARM_DIVISOR);
					/*
					tcc_disable(&tcc_instance);
					config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0x0000);		// PULL LOW
					config_tcc.counter.oneshot = false;
					tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
					tcc_enable(&tcc_instance);
					*/
					break;
				case (ALARM_LOW_02_QUAL):
					buzzer_ctrl(LOW_O2_QUAL_ALARM_DIVISOR);
					/*
					tcc_disable(&tcc_instance);
					config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 16);	// duty cycle 1/16
					config_tcc.counter.oneshot = false;
					//config_tcc.pins.enable_wave_out_pin[6] = true;
					tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
					tcc_enable(&tcc_instance);
					*/
					break;
				case (ALARM_POWER_FAILURE_LOW_O2):
					// CREATE CONTINIUOUS ALARM
					buzzer_ctrl(LOW_O2_ALARM_DIVISOR);
					/*
					tcc_disable(&tcc_instance);
					config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);		// PULL HIGH
					config_tcc.counter.oneshot = false;
					tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
					tcc_enable(&tcc_instance);
					*/
					break;
				case (ALARM_POWER_FAILURE_LOW_O2_YIELD):
					buzzer_ctrl(LOW_O2_YIELD_ALARM_DIVISOR);
					/*
					tcc_disable(&tcc_instance);
					config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 8);		// PULL HIGH 1/8
					config_tcc.counter.oneshot = false;
					tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
					tcc_enable(&tcc_instance);
					*/
					break;
				default:
				break;
			}
		}
	} else {
		// SILENCE
		// disable buzzer, keep data status of alarm
		tcc_disable(&tcc_instance);
		//config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);		// PULL LOW
		//config_tcc.counter.oneshot = false;
		//tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
		//tcc_enable(&tcc_instance);
		printf("ALARM SILENCED\r\n");
	}
}
#endif

void buzzer_ctrl(int divisor)
/*
 * Set buzzer state - duty cycle control via PWM GPIO
 *	(IN)		divisor: divide 32bit counter by DIVISOR - Result is TIME ON
 *	(RETURN)	Void
*/
{
	tcc_disable(&tcc_instance);
	
	if (divisor) {
		
		config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / divisor);	// 1/divisor = duty cycle  
		
		//config_tcc.pins.enable_wave_out_pin[6] = true;
		
	} else {
		
		config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0x0000);		// PULL LOW
		
	}
	
	config_tcc.counter.oneshot = false;
	tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
	tcc_enable(&tcc_instance);
}


#ifdef LPR_SYSTEM_ARCHITECTURE
// PEDOX_V1_SETUP for control of AIRSEP device alarms
void set_airsep_alarm_state(alarm_state as) {
	static enum alarm_state prev_state = ALARM_NONE;
	if (as != prev_state) {
		prev_state = as;
		data.alarm_status = static_cast<uint8_t>(as);
		switch (as) {
			case (ALARM_NONE):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0x0000);	// PULL HIGH
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_ALLOW_AIRSEP_CTRL):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);	// PULL LOW
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_STARTUP):
				// ONE SHOT - alarm sounds
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);
				config_tcc.counter.oneshot = true;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_LOW_PRESSURE):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 4);	// 25% duty cycle
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_HIGH_PRESSURE):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 4);	// 25% duty cycle
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_LOW_02_QUAL):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 20);
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_HIGH_TEMP):
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 4);	// 25% duty cycle
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
			case (ALARM_POWER_FAILURE_LOW_O2):
				// CREATE CONTINIUOUS ALARM
				tcc_disable(&tcc_instance);
				config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF);	// PULL LOW
				config_tcc.counter.oneshot = false;
				tcc_init(&tcc_instance, CONF_PWM_MODULE_1, &config_tcc);
				tcc_enable(&tcc_instance);
				break;
		}
	}
}

#endif //LPR_SYSTEM_ARCHITECTURE

void set_alarm()
/*
 * implementation specific to DS3232 external RTC
 * DS3232 will have a ALARM MATCH callback already set, so we just set the new
 * alarm match condition. For API, this is a constant value API_ALARM_INTERVAL
 */
{
	tmElements_t t;
	
	wdt_reset_count();
	
	// clear alarm, release INT line
	dsRTC.clearAlarm(API_LOG_INTERVAL_ALARM);
	
	// increment ALARM, re grab current TIME, note we are not including time to get data from sensors
	// this would be CONSTANT SPACING, not CONSTANT INTERVAL ()
	dsRTC.getTime(t);
	printf("current time: %d,%d,%d\r\n",t.Hour,t.Minute,t.Second);
	t.Second = (t.Second + API_ALARM_INTERVAL) % 60;
	dsRTC.setAlarm(ALM1_MATCH_SECONDS, t.Second,0,0,0);
	printf("alarm set for: %d,%d,%d\r\n",t.Hour,t.Minute,t.Second);
}

#ifdef PEDOX_V1_SETUP

void set_L21_rtc_alarm()
{
	struct rtc_calendar_time time;
	struct rtc_calendar_alarm_time alarm;
	// increment ALARM, re grab current TIME, note we are not including time to get data from sensors
	// this would be CONSTANT SPACING, not CONSTANT INTERVAL ()
	rtc.getTime(&time);
	alarm.time = time;
	
	alarm.time.second = alarm.time.second + API_ALARM_INTERVAL;
	alarm.time.second = alarm.time.second % 60;
	rtc.setAlarm(&alarm,RTC_CALENDAR_ALARM_MASK_SEC);
}
#endif

#if (MPR_VERSION_CONFIG == 111)
void eval_state(){
/*
 *	PRIMARY STATE LOGIC
 *	defines system state based on input sensors
 */
	
	//data.ac_line_status 
	static float pressure_threshold = MPR_MAX_TANK_PRESSURE;
	static float initial_compressor_start_threshold = MPR_COMP_START_PRESSURE_MIN;
		
	if (!(data.ac_switch_status && data.ac_line_status) || tAlarmStruct.failure_drain_flag) {
		set_state(DRAIN);
		initial_compressor_start_threshold = MPR_COMP_START_PRESSURE_MIN;
		pressure_threshold = MPR_MAX_TANK_PRESSURE;
	
	} else if ((sys_time.callback_time - sys_time.oxygen_vent_start_time) < O2_VENT_TIMEOUT) {
		// Prevent AC LOADS during TIMEOUT period
		printf("AC LOADS blocked by O2_VENT_TIMEOUT \r\n");
		
		//oxygenVent.was_power_outage = true;
	}else if (tAlarmStruct.failure_bypass_flag) {
		// Technical Alarm creating STATE change to BYPASS
		printf("technical bypass\r\n");
		set_state(BYPASS);
	}else{
		/*
		Want to minimize Compressor switching, either use a window average or use a 
		hysteresis system (max pressure, min turn on)
		*/
		//if (data.psig_pressure_0 < MPR_MAX_TANK_PRESSURE) {
		printf("avg_p: %.2f\r\n",data.avg_tank_pressure);
		
		/*
		PRESSURE_THRESHOLD - HYSTERESIS set to limit compressor switching
		MPR_COMP_START_PRESSURE_MIN - input oxygen from concentrator will FILL tank (through compressor) while
		tank pressure is low (<12 @10lpm). So, no need to turn compressor ON prior, thus lowering compressor runtime
		*/
		if (data.avg_tank_pressure < pressure_threshold && data.psig_pressure_0 > initial_compressor_start_threshold){
			initial_compressor_start_threshold = MPR_COMP_START_PRESSURE_MIN - 5;
			#ifdef COMPRESSOR_OP_TEST
			
			set_state(FILL);
			fill_rate_calc(data.avg_tank_pressure,false,sys_time.callback_time);
			pressure_threshold = MPR_MAX_TANK_PRESSURE;
			
			#else
			
			if (fill_rate_calc(data.avg_tank_pressure,false,sys_time.callback_time)){
				set_state(FILL);
				pressure_threshold = MPR_MAX_TANK_PRESSURE;
				
				//printf("SETTING PRESSURE THRESHOLD: %.2f \r\n",pressure_threshold);
				
				} else {
				
				set_state(BYPASS);
			}
			#endif
			} else if( data.alarm_status == ALARM_LOW_02_QUAL) {
				// do not fill tank with poor quality O2
				//set_state(BYPASS);
			}else{
				//		- reached maximum storage pressure
				//		- set hysteresis pressure
				//		- set state to BYPASS
				set_state(BYPASS);
				pressure_threshold = MPR_HYSTERESIS_RESTART_PRESSURE;
				//printf("SETTING PRESSURE THRESHOLD: %.2f \r\n",pressure_threshold);

		}
	}
}
#endif

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
void eval_state(){
/*
 *	PRIMARY STATE LOGIC
 *	defines system state based on input sensors
 */
	
	//data.ac_line_status 
	static float pressure_threshold = MPR_MAX_TANK_PRESSURE;
	if (!(data.ac_switch_status && data.ac_line_status)) {
		set_state(DRAIN);
	}else{
		/*
		Want to minimize Compressor switching, either use a window average or use a 
		hysteresis system (max pressure, min turn on)
		*/
		//if (data.psig_pressure_0 < MPR_MAX_TANK_PRESSURE) {
		printf("avg_p: %.2f\r\n",data.avg_tank_pressure);
		/*
		PRESSURE_THRESHOLD - HYSTERESIS set to limit compressor switching
		MPR_COMP_START_PRESSURE_MIN - input oxygen from concentrator will FILL tank (through compressor) while 
		tank pressure is low (<12 @10lpm). So, no need to turn compressor ON prior, thus lowering compressor runtime
		*/
		if (data.avg_tank_pressure < pressure_threshold && data.psig_pressure_0 > MPR_COMP_START_PRESSURE_MIN){
			
			#ifdef COMPRESSOR_OP_TEST
				set_state(FILL);
			#else
				if (fill_rate_calc(data.avg_tank_pressure,false)){
					set_state(FILL);
					pressure_threshold = MPR_MAX_TANK_PRESSURE;
				} else {
					set_state(BYPASS);
				}
			#endif

		} else if( data.alarm_status == ALARM_LOW_02_QUAL) {
			// do not fill tank with poor quality O2
			//set_state(BYPASS);
		}else{
			set_state(BYPASS);
			pressure_threshold = MPR_HYSTERESIS_RESTART_PRESSURE;
		}
	}
}
#endif

void set_state(state_machine_t mpr_state) {
/*
 *	sets system peripherals based on determined system state
 */

	static enum state_machine_t prev_state = DRAIN;
	if (mpr_state != prev_state) {
		prev_state = mpr_state;
		data.mpr_state = static_cast<uint8_t>(mpr_state);
		switch (mpr_state) {
			case (DRAIN):
				printf("STATE: DRAIN\r\n");
				// shut off all loads
				for (uint8_t i = 0; i < 4; i++) {
					port_pin_set_output_level(ac_loads_array[i],false);
				}
				//open tank solenoid
				port_pin_set_output_level(SOL_RESERVOIR_ISOLATION,false);
				//port_pin_set_output_level(SSR0,false);
				//port_pin_set_output_level(SSR1,false);
				//port_pin_set_output_level(SSR2,false);
				//port_pin_set_output_level(SSR3,false);
				
				// reset FILL buffer for logic
				fill_rate_calc(0,true,sys_time.callback_time);
				break;
			case (FILL):
				printf("STATE: FILL\r\n");
				// bleed compressor
				// start compressor, while open to ambient
				// start concentrators
				// block tank
				
				port_pin_set_output_level(SOL_HIGH_PRESSURE_RELIEF,true);
				delay(500);
				port_pin_set_output_level(COMPRESSOR_CTRL,true);
				port_pin_set_output_level(SOL_HIGH_PRESSURE_RELIEF,false);
				
				
				port_pin_set_output_level(CONCENTRATOR_CTRL_1,true);
				delay_ms(500);
				port_pin_set_output_level(CONCENTRATOR_CTRL_2,true);
				//delay_ms(500);
				
				delay(1000);
				
				//open tank solenoid
				port_pin_set_output_level(SOL_RESERVOIR_ISOLATION,false);
				break;
			case (BYPASS):
				printf("STATE: BYPASS\r\n");
				//disable compressor
				port_pin_set_output_level(COMPRESSOR_CTRL,false);
				//close tank solenoid
				port_pin_set_output_level(SOL_RESERVOIR_ISOLATION,true);
				
				// Turn ON Concentrator
				port_pin_set_output_level(CONCENTRATOR_CTRL_1,true);
				delay_ms(500);
				port_pin_set_output_level(CONCENTRATOR_CTRL_2,true);
				delay_ms(500);
				// reset FILL buffer for logic
				fill_rate_calc(0,true,sys_time.callback_time);
				
				break;
		}
	}
}

//#if (MPR_VERSION_CONFIG < 111)
//void set_state(state_machine_t mpr_state) {
///*
 //*	sets system peripherals based on determined system state
 //*/
//
	//static enum state_machine_t prev_state = DRAIN;
	//if (mpr_state != prev_state) {
		//prev_state = mpr_state;
		//data.mpr_state = static_cast<uint8_t>(mpr_state);
		//switch (mpr_state) {
			//case (DRAIN):
				//printf("STATE: DRAIN\r\n");
				//// shut off all loads
				//port_pin_set_output_level(SSR0,false);
				//port_pin_set_output_level(SSR1,false);
				//port_pin_set_output_level(SSR2,false);
				//port_pin_set_output_level(SSR3,false);
				//
				//// reset FILL buffer for logic
				//fill_rate_calc(0,true);
				//break;
			//case (FILL):
				//printf("STATE: FILL\r\n");
				//// bleed compressor
				//// start compressor, while open to ambient
				//// start concentrators
				//// block tank
				//
				//port_pin_set_output_level(SOL0,true);
				//delay(500);
				//port_pin_set_output_level(SSR1,true);
				//port_pin_set_output_level(SOL0,false);
				//
				//
				//port_pin_set_output_level(SSR0,true);
				//delay_ms(500);
				//port_pin_set_output_level(SSR2,true);
				//delay_ms(500);
				//delay(1000);
				////open tank solenoid
				//port_pin_set_output_level(SSR3,false);
				//break;
			//case (BYPASS):
				//printf("STATE: BYPASS\r\n");
				////disable compressor
				//port_pin_set_output_level(SSR1,false);
				////close tank solenoid
				//port_pin_set_output_level(SSR3,true);
				//
				//// Turn ON Concentrator
				//port_pin_set_output_level(SSR0,true);
				//delay_ms(500);
				//port_pin_set_output_level(SSR2,true);
				//delay_ms(500);
				//
				//// reset FILL buffer for logic
				//fill_rate_calc(0,true);
				//
				//break;
		//}
	//}
//}
//#endif

void updateTimestamp(tmElements_t *time)
/*	SINGLE LOCATION, timestamp update
 *	param[in] - time, tmElements_t time structure
 */
{
	sprintf(data.timestamp,"%04d%02d%02dT%02d%02d%02d",tmYearToCalendar(time->Year),time->Month,time->Day,time->Hour,time->Minute,time->Second);

	// update LOG file name
	sprintf(logFile,"0:MPRdata_%d_%d_%d.txt",time->Month,time->Day,tmYearToCalendar(time->Year));
	
}

/*
uint8_t writeConfigFile(char *filePath, char *key, char *value) {
	
}
*/
uint8_t parseConfigFile(char *filePath, char *key,char (&buf)[50])
/*
*	parse FILEPATH for KEY, return value 
*	KEY=VALUE ie. config_size=121
*	note: 
*	param[in] filePath	- file to search for KEY
*	param[in] key		- KEY to value for return
*	param[out] buf		- buffer to store results
*/
{
	if(logger.exists(filePath)) {
		char outbuf[30];
		logger.read(filePath,outbuf);
		char *pch = strtok(outbuf,"=");
		while (pch != NULL) {
			//puts(pch);
			char *strptr = strstr(pch,key);
			if (strptr != NULL){
				pch = strtok(NULL,"=");
				//puts("found: ");
				//puts(pch);puts("\r\n");
				// remove trailing carriage return and line feed
				char *newLine = strstr(pch,"\r\n");
				if (newLine != NULL) {
					memset(newLine,NULL,2);
				}
				//strncpy(buf,pch,strlen(pch)-2);
				strcpy(buf,pch);
				//puts(buf);
				return 0;
				}else {
				pch = strtok(NULL,"=");
			}
		}
		return 1;
	}
	return 2;
}

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
void acquireLogCallback()
/*
 * MAIN data logging callback
 * 1. gather data from EXTERNAL HARDWARE
 * 2. LOG data to SD
 * 3. increment ALARM
 */
{
	//struct rtc_calendar_time time;
	//struct rtc_calendar_alarm_time alarm;
	//rtc.getTime(&time);
	//setMIDPWR(true);
	
	printf("TRIGGER!\r\n");
	// reset watchdog timer
	wdt_reset_count();
	
	if ( dsRTC.alarm(API_LOG_INTERVAL_ALARM) )  {
	
		tmElements_t time;
		dsRTC.getTime(time);
	
		//////////////////////////////////////////////////////////////////////////
		//get data from Hardware
		data.slpm_flow_rate = flowMeter.readFlow();
		#ifdef LPR_SYSTEM_ARCHITECTURE
		data.psig_pressure_0 = transducer_0.readPressure();
		data.psig_pressure_1 = transducer_1.readPressure();
		#endif
		#ifdef MPR_SYSTEM_ARCHITECTURE
		
			float t = read_adc(P0_ADC_CH);
			data.psig_pressure_0 = conv_adc_to_p(t,P0_CONV);
			t = read_adc(P1_ADC_CH);
			data.psig_pressure_1 = conv_adc_to_p(t,P1_CONV);
			t = read_adc(O2_ADC_CH);
			data.o2_voltage = conv_adc_to_o2(t,O2_CONV);
		
			data.avg_tank_pressure = running_average(data.psig_pressure_0);
		#endif
		
		updateTimestamp(&time);
		//sprintf(data.timestamp,"%04d%02d%02dT%02d%02d%02d",time.Month,time.Day,tmYearToCalendar(time.Year),time.Hour,time.Minute,time.Second);
		
		// read O2 sensor
		//data.o2_voltage = read_adc();
	
		// read on-board SHT3x
		data.system_temperature = sht.readTemperature();
		data.system_humidity = sht.readHumidity();
	
		get_gas_time_remaining(data);
	
		checkVAC();
		
		// need to change code for on-board buzzer
		check_for_alarms();
		eval_state();
		
		//////////////////////////////////////////////////////////////////////////
		// SD LOGGING
		char buff[150]; // make sure this is large enough
		
		sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%d,%d,%.2f,%d\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
		data.psig_pressure_1, \
		data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
		data.total_reservoir_volume,data.system_temperature,data.system_humidity,\
		data.alarm_status, data.alarm_o2,data.o2_voltage,data.mpr_state);
		
		if (logger.SD_isConnected())
		{
			char head[250]; // make sure this is large enough
			sprintf(head,"%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",dHeaders.timestamp,dHeaders.flowRate,dHeaders.pressure, \
			dHeaders.pressure, \
			dHeaders.gasVolume, dHeaders.gasTime, dHeaders.mainsStatus, dHeaders.switchStatus,\
			dHeaders.reservoirSize,dHeaders.temperature,dHeaders.humidity, \
			dHeaders.alarmStatus, dHeaders.alarmO2Status,dHeaders.o2percent,dHeaders.mprStatus);
			
			//if (write_csv(data))
			if (write_csv(buff,head))
			{
				// write Error
				port_pin_set_output_level(LED3, LED_OFF);
				delay_ms(100);
				port_pin_set_output_level(LED3, LED_ON);
				delay_ms(100);
			
				data.sd_alarm_status = ALARM_SD_WRITE_ERROR;
			} else {
				// success
				port_pin_set_output_level(LED3, LED_OFF);
				data.sd_alarm_status = ALARM_NONE;
			}
		} else {
			// alert, card not detected
			port_pin_set_output_level(LED3, LED_ON);
			data.sd_alarm_status = ALARM_SD_NOT_FOUND;
		}
		//////////////////////////////////////////////////////////////////////////
		// PARTICLE LOGGING
		sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%d,%d,%d,%d,%.2f,%d\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
		data.psig_pressure_1, \
		data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
		data.total_reservoir_volume,data.system_temperature,data.system_humidity,\
		data.alarm_status, data.alarm_o2, data.sd_alarm_status,data.local_recording_status,data.o2_voltage,data.mpr_state);
		
		// SEND data to PARTICLE
		write_app_data_to_particle(buff);
		/*
		data.cellular_counter += 1;
		if (data.cellular_counter >= API_CELLULAR_SEND_INTERVAL) {
			
			data.cellular_counter = 0;
		}
		*/
		//////////////////////////////////////////////////////////////////////////
		
		/*
		printf("%s,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%d,%d,%.2f,%.2f\r\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
			data.psig_pressure_1, data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
			data.number_of_kegs,data.system_temperature,data.system_humidity);
		*/
	
		// Update display
		taskResume_Display();

		// clear alarm, release INT line
		//dsRTC.clearAlarm(API_LOG_INTERVAL_ALARM);
	
		//set_L21_rtc_alarm();
		set_alarm();
	
		wdt_reset_count();
		//setMIDPWR(false);
	
		if (dsRTC.alarm(ALARM_2)) {
			data.local_recording_status = 1;
			dsRTC.clearAlarm(ALARM_2);
			printf("ALARM2 TRIGGER, LOCAL RECORDING: %d\r\n",data.local_recording_status);
		}
	} else if (dsRTC.alarm(ALARM_2)) {
		// handle ALARM 2 logic
		// system will auto start RECORDING
		data.local_recording_status = 1;
		dsRTC.clearAlarm(ALARM_2);
	}
		
}
#endif

#if (MPR_VERSION_CONFIG == 111)
void acquireLogCallback()
/*
 * MAIN data logging callback
 * 1. gather data from EXTERNAL HARDWARE
 * 2. LOG data to SD
 * 3. increment ALARM
 */
{
		
	printf("TRIGGER!\r\n");
	
	// reset watchdog timer
	wdt_reset_count();
	
	if ( dsRTC.alarm(API_LOG_INTERVAL_ALARM) )  {
	
		tmElements_t time;
		dsRTC.getTime(time);
		//data.callbackTime = time;
		sys_time.callback_time = makeTime(time);
		
		// check AC MAINS status
		checkVAC();
		
		// Internal FANS are tied to SWITCH power, so oxygen vent is dependent on switch logic
		if (data.ac_switch_status && oxygenVent.was_power_outage) {
			
			// start TIMER to allow chamber venting
			sys_time.oxygen_vent_start_time = sys_time.callback_time;
			
			// start TIMER to allow concentrator startup time	
			sys_time.oxygen_concentrator_start_time = sys_time.callback_time;
			
			oxygenVent.was_power_outage = false;
		
		} else if (!data.ac_switch_status) {
			oxygenVent.was_power_outage = true;
		}
		
		set_alarm();
	
		//get data from Hardware
		data.slpm_flow_rate = flowMeter.readFlow();
		
		
		
		if (data.ac_switch_status) {
			
			//manually set reference to 3V3, for calculations
			//adc.adc_conv.reference = 3.3;
			
			// AC load invalid when AC Mains OFF
			ac_rms_0.irms_raw = read_adc_current(L0_ADC_CH);
			ac_rms_1.irms_raw  = read_adc_current(L1_ADC_CH);
			ac_rms_2.irms_raw  = read_adc_current(L2_ADC_CH);
			ac_rms_3.irms_raw  = read_adc_current(L3_ADC_CH);
			
			irms_running_average(ac_rms_0.irms_raw, &ac_rms_0);
			irms_running_average(ac_rms_1.irms_raw, &ac_rms_1);
			irms_running_average(ac_rms_2.irms_raw, &ac_rms_2);
			irms_running_average(ac_rms_3.irms_raw, &ac_rms_3);
			
			data.ac_load_0 = ac_rms_0.irms;
			data.ac_load_1 = ac_rms_1.irms;
			data.ac_load_2 = ac_rms_2.irms;
			data.ac_load_3 = ac_rms_3.irms;
			
		} else {
			// update ADC external reference for calculations
			// v1.1.1-rc11, moved update reference to ONLY when SWITCH STATUS active
			//update_adc_reference(50);	
			
			irms_running_average(0, &ac_rms_0);
			irms_running_average(0, &ac_rms_1);
			irms_running_average(0, &ac_rms_2);
			irms_running_average(0, &ac_rms_3);
			
			data.ac_load_0 = 0;
			data.ac_load_1 = 0;
			data.ac_load_2 = 0;
			data.ac_load_3 = 0;
		}
		
		float t = read_adc(P0_ADC_CH,50);
		data.psig_pressure_0 = conv_adc_to_p(t,P0_CONV);
			
		t = read_adc(P1_ADC_CH,50);
		data.psig_pressure_1 = conv_adc_to_p(t,P1_CONV);
			
		t = read_adc(P2_ADC_CH,50);
		data.psig_pressure_2 = conv_adc_to_p(t,P2_CONV);
			
		t = read_adc(O2_ADC_CH,20);
		data.o2_voltage = conv_adc_to_o2(t,O2_CONV);
		
		t = read_adc(B0_ADC_CH,50);
		data.battery_voltage = conv_adc_to_batt(t,BATT_CONV);
	
		//printf("REFERENCE: %.2f; BATTERY: %.2f \r\n",adc.adc_conv.reference,data.battery_voltage);
		
		

		data.avg_tank_pressure = running_average(data.psig_pressure_0);
		
		updateTimestamp(&time);
		//sprintf(data.timestamp,"%04d%02d%02dT%02d%02d%02d",time.Month,time.Day,tmYearToCalendar(time.Year),time.Hour,time.Minute,time.Second);
	
		// read on-board SHT3x
		data.system_temperature = sht.readTemperature();
		data.system_humidity = sht.readHumidity();
		
		// compressor chamber
		data.compressor_temperature = compressor_enviro.readTemperature();
		
	
		// compute oxygen time remaining
		get_gas_time_remaining(data);
		
		// check for critical alarms
		check_for_alarms();
		
		// check for technical alarms
		check_for_technical_alarms();
		
		
		/*
			* Set audible buzzer, by priority of ALARMs
			CHANGED: v1.1.1-rc.15
		*/
		if (data.alarm_status & ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK) {
			set_alarm_state(ALARM_POWER_FAILURE_LOW_O2);
			} else if (data.alarm_status & ALARM_BATTERY_DEPLETION_CRITICAL_MSK) {
			set_alarm_state(ALARM_BATTERY_DEPLETION);
			} else if (data.alarm_status & ALARM_LOW_02_QUAL_CRITICAL_MSK) {
			set_alarm_state(ALARM_LOW_02_QUAL);
			} else if (data.technical_alarm_status & ALARM_FLOW_CAL_ERR_TECHNICAL_MSK) {
			set_alarm_state(ALARM_FLOW_CAL_ERR);
			} else {
			set_alarm_state(ALARM_NONE);
		}
				
		/* TO ERASE!!!!!
		
		// technical alarm TIMEOUT flag - sets system timeout sequence for compressor error
		if ((data.technical_alarm_status & ALARM_COMP_FAILURE_TECHNICAL_MSK) && !tAlarmStruct.failure_bypass_flag) {
			tAlarmStruct.failure_bypass_flag = true;
			tAlarmStruct.failure_bypass_time = time;
		}
		if (tAlarmStruct\
		.failure_bypass_flag) {
			
			// Maintain Alarm compressor failure alarm during BYPASS period
			// this isn't most elegant way since other alarms could trigger a BYPASS
			// but for now this alarm is the only way to enter BYPASS
			data.technical_alarm_status |= ALARM_COMP_FAILURE_TECHNICAL_MSK;
			
			// check elapsed time
			time_t sTime = makeTime(tAlarmStruct.failure_bypass_time);
			time_t nTime = makeTime(time);
			
			unsigned long int elapsedSeconds = (nTime - sTime);
			
			// re-establish ALARM ID, so that it's clear in DATA LOG
			//data.technical_alarm_status &= ALARM_COMP_FAILURE_TECHNICAL_MSK;
			
			printf("bypass from technical alarm remaining time: %d seconds\r\n",failure_bypass_timeout - elapsedSeconds );
			// reset bypass flag when ELAPSED TIMEOUT and COMPRESSOR TEMPERATURE within operating range
			if (elapsedSeconds >= failure_bypass_timeout && data.compressor_temperature <= compressor_overtemp) {
				tAlarmStruct.failure_bypass_flag = false;
			}
		}
		*/
				
		// technical alarm FLAG - PCB over-temperature, switch to DRAIN mode
		if (data.technical_alarm_status & 0x2) {
			tAlarmStruct.failure_drain_flag = true;
		} else {
			tAlarmStruct.failure_drain_flag = false;
		}
		
		// check for warning alarms
		check_for_warning_alarms();
		
		// combine alarms into user notification
		create_user_notification();
		
		// Control operational state
		eval_state();
		
		//////////////////////////////////////////////////////////////////////////
		// SD LOGGING
		/*
		char buff[150]; 
		
		sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%d,%d,%.2f,%d\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
		data.psig_pressure_1, \
		data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
		data.total_reservoir_volume,data.system_temperature,data.system_humidity,\
		data.alarm_status, data.alarm_o2,data.o2_voltage,data.mpr_state);
		*/
		 
		char buff[350];	// make sure this is large enough
		sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%d,%d,%d\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
		data.psig_pressure_1, data.psig_pressure_2, data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \ 
		data.total_reservoir_volume,data.system_temperature,data.system_humidity, data.compressor_temperature, data.o2_voltage, data.battery_voltage, \
		data.ac_load_0, data.ac_load_1, data.ac_load_2, data.ac_load_3, data.mpr_state, data.alarm_status, data.technical_alarm_status, \
		data.warning_alarm_status);
		
		if (logger.SD_isConnected())
		{
			/*
			char head[250]; // make sure this is large enough
			sprintf(head,"%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",dHeaders.timestamp,dHeaders.flowRate,dHeaders.tank_pressure, \
			dHeaders.patient_pressure, \
			dHeaders.gasVolume, dHeaders.gasTime, dHeaders.mainsStatus, dHeaders.switchStatus,\
			dHeaders.reservoirSize,dHeaders.pcb_temperature,dHeaders.humidity, \
			dHeaders.alarmStatus, dHeaders.alarmO2Status,dHeaders.o2percent,dHeaders.mprStatus);
			*/
			char head[350]; // make sure this is large enough
			sprintf(head,"%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s,%s\n",dHeaders.timestamp,dHeaders.flowRate,dHeaders.tank_pressure, \
			dHeaders.patient_pressure, dHeaders.aux_pressure, dHeaders.gasVolume, dHeaders.gasTime, dHeaders.mainsStatus, dHeaders.switchStatus,\
			dHeaders.reservoirSize,dHeaders.pcb_temperature,dHeaders.humidity, dHeaders.comp_temp,dHeaders.o2percent,dHeaders.batt_volt, \
			dHeaders.ac0, dHeaders.ac1, dHeaders.ac2, dHeaders.ac3, dHeaders.mprStatus,dHeaders.alarmStatus, dHeaders.techStatus, dHeaders.warnStatus);			
			
			//if (write_csv(data))
			if (write_csv(buff,head))
			{
				// write Error
				port_pin_set_output_level(LED3, LED_OFF);
				delay_ms(100);
				port_pin_set_output_level(LED3, LED_ON);
				delay_ms(100);
			
				data.sd_alarm_status = ALARM_SD_WRITE_ERROR;
			} else {
				// success
				port_pin_set_output_level(LED3, LED_OFF);
				data.sd_alarm_status = ALARM_NONE;
			}
		} else {
			// alert, card not detected
			port_pin_set_output_level(LED3, LED_ON);
			data.sd_alarm_status = ALARM_SD_NOT_FOUND;
		}
		//////////////////////////////////////////////////////////////////////////
		/*
		// PARTICLE LOGGING
		sprintf(buff,"%s,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%.2f,%.2f,%.2f,%d,%d,%d,%d,%.2f,%d\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
		data.psig_pressure_1, \
		data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
		data.total_reservoir_volume,data.system_temperature,data.system_humidity,\
		data.alarm_status, data.alarm_o2, data.sd_alarm_status,data.local_recording_status,data.o2_voltage,data.mpr_state);
		*/
		
		// SEND data to PARTICLE
		write_app_data_to_particle(buff, time);
			
		// Particle to SLEEP, power saving
		//command_particle_to_sleep();
		
		/*
		data.cellular_counter += 1;
		if (data.cellular_counter >= API_CELLULAR_SEND_INTERVAL) {
			
			data.cellular_counter = 0;
		}
		*/
		//////////////////////////////////////////////////////////////////////////
		
		/*
		printf("%s,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%d,%d,%.2f,%.2f\r\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0, \
			data.psig_pressure_1, data.o2_volume_remaining, data.o2_time_remaining, data.ac_line_status, data.ac_switch_status, \
			data.number_of_kegs,data.system_temperature,data.system_humidity);
		*/
	
		// Update display
		taskResume_Display();
	
		//set_alarm();
	
		// watchdog reset
		wdt_reset_count();
	
		// reset LOCAL LOGGING alarm, if triggered
		if (dsRTC.alarm(ALARM_2)) {
			data.local_recording_status = 1;
			dsRTC.clearAlarm(ALARM_2);
			printf("ALARM2 TRIGGER, LOCAL RECORDING: %d\r\n",data.local_recording_status);
		}
	} else if (dsRTC.alarm(ALARM_2)) {
		// handle ALARM 2 logic
		// system will auto start RECORDING
		data.local_recording_status = 1;
		dsRTC.clearAlarm(ALARM_2);
	}
		
}

uint32_t rms_accumulator(float adc_reading, uint32_t *value_holder, uint8_t index) {
	
}
#endif

void init_flowMeter()
{
	flowMeter.init();
	
	flowMeter.setGasType(CONCENTRATOR_92_O2_CAL);	
	flowMeter.setFullScaleFlow(HW_ZEPHYR_FS_20_SLPM);
	
	// delay after POR
	delay_ms(500);
	// junk reads
	flowMeter.readFlow();
	flowMeter.readFlow();
	flowMeter.POR();
	delay_ms(30);
	//sn = flowMeter.getSerialNumber();
	//flowMeter.getSerialNumber();
	flowMeter.readFlow();
	flowMeter.readFlow();
}

void init_pressureSensor()
{
	//transducer.init();
	// for multi-transducer setup
	#ifdef PEDOX_V1_SETUP
	transducer_0.init(HW_SPI_CS_0);
	transducer_1.init(HW_SPI_CS_1);
	#endif
}

void init_SD()
{	
	logger.begin();
	logger.displayCardInfo();
}

#ifdef PEDOX_V1_SETUP
void simple_app()
{
	struct rtc_calendar_time time;
	struct rtc_calendar_alarm_time alarm;
	
	//system_interrupt_enable(SYSTEM_INTERRUPT_MODULE_RTC);
	
	rtc.init();

	// Software reset is only achieved when DEBUGGING
	// general reprogramming pulls RESET line, so reset is EXTERNAL RESET
	if (SYSTEM_RESET_CAUSE_SOFTWARE == system_get_reset_cause())
	// set RTC to compile time of THIS FILE
	rtc.setTime(__DATE__,__TIME__);
	
	rtc.getTime(&time);
	
	flowMeter.init();
	
	// delay after POR
	delay_ms(500);
	// junk reads
	flowMeter.readFlow();
	flowMeter.readFlow();
	flowMeter.POR();
	delay_ms(30);
	//sn = flowMeter.getSerialNumber();
	//flowMeter.getSerialNumber();
	flowMeter.readFlow();
	flowMeter.readFlow();
	
	#ifdef PEDOX_V1_SETUP
	transducer_1.init();
	#endif
	//logger.begin();
	// create LOGFILE name
	sprintf(logFile,"0:LPRdata_%d_%d_%d.txt",time.month,time.day,time.year);
	
	while(1){
		rtc.getTime(&time);
		
		data.slpm_flow_rate = flowMeter.readFlow();
		#ifdef PEDOX_V1_SETUP
		data.psig_pressure_0 = transducer_1.readPressure();
		#endif
		
		sprintf(data.timestamp,"%d/%d/%u %d:%d:%d",time.month,time.day,time.year,time.hour,time.minute,time.second);
		
		if (logger.SD_isConnected())
		{
			if (write_csv(data))
			{
				// write Error
				port_pin_set_output_level(EXT2_IOXPLAINED_LED, LED_OFF);
				delay_ms(100);
				port_pin_set_output_level(EXT2_IOXPLAINED_LED, LED_ON);
				delay_ms(100);
				
				} else {
				// success
				port_pin_set_output_level(EXT2_IOXPLAINED_LED, LED_OFF);
			}
			} else {
			// alert, card not detected
			port_pin_set_output_level(EXT2_IOXPLAINED_LED, LED_ON);
		}
		
		printf("%s,%.2f,%.2f\r\n",data.timestamp,data.slpm_flow_rate,data.psig_pressure_0);
	}
}
#endif

void init_lpr()
{
	// initialize bus, setup file system
	// NOTE: SPI initialization does not work if bus is already configured
	// Other (custom) devices are setup to do this check, so configure SD card first.
	init_SD();
	
	// initialize bus
	init_flowMeter();
	
	// initialize bus
	init_pressureSensor();
	
	// start DISPLAY
	display_init();
	
	//config_adc();
	
	// initialize TEMP/HUMIDITY
	sht.begin(SHT31_DEFAULT_ADDR);
	
	compressor_enviro.begin(SHT31_ADDR_01);
	
	//init_rtc();
	
	// init data structure
	data.ac_line_status = false;
	data.ac_switch_status = false;
	data.psig_pressure_0 = 0;
	data.psig_pressure_1 = 0;
	data.slpm_flow_rate = 0;
	data.o2_time_remaining = 0;
	data.local_recording_status = 1;
	// only for test setup, normally we will use LITERS
	//data.number_of_kegs = 1;
	//float v = KEG_VOLUME * (float)data.number_of_kegs;
	
	float resSize = 0;
	
	EEPROM_INTERFACE confeeprom = EEPROM_INTERFACE();
	uint8_t stat_error = confeeprom.init();
	if (stat_error) {
		confeeprom.write_eeprom(confeeprom.mpr_res,confeeprom.mpr_res.default_value);
		printf("EEPROM error...writing default value (%.2f)\r\n",confeeprom.mpr_res.default_value);
		resSize = confeeprom.mpr_res.default_value;
		} else {
		confeeprom.read_eeprom(confeeprom.mpr_res,resSize);
		printf("EEPROM read...reservoir size (%.2f)\r\n",resSize);
	}
	/*
	if (stat_error) {
		confeeprom.write_eeprom(confeeprom.lpr_res,confeeprom.lpr_res.default_value);
		printf("EEPROM error...writing default value (%.2f)\r\n",confeeprom.lpr_res.default_value);
		resSize = confeeprom.lpr_res.default_value;
	} else {
		confeeprom.read_eeprom(confeeprom.lpr_res,resSize);
		printf("EEPROM read...reservoir size (%.2f)\r\n",resSize);
	}
	*/
	/*
	char buf[50];
	float resSize = 0;
	uint8_t res = parseConfigFile("CONFIG.txt","lpr_res_size_l",buf);
	switch (res) {
		case (0):
		resSize = atof(buf);
		printf("config file found....\r\nsetting resSize = %.3f\r\n",resSize);
		break;
		case (1):
		printf("KEY value not found in CONFIG file...\r\n");
		break;
		case(2):
		printf("CONFIG file not found...\r\n");
		break;	
	}
	*/
	set_reservoir_size(resSize);
	
	// initialize, set callback, set alarm timer
	init_ds_rtc();
	tmElements_t t;
	dsRTC.getTime(t);
	//updateTimestamp(&t)
	
	// create LOGFILE name
	sprintf(logFile,"0:MPRdata_%d_%d_%d.txt",t.Month,t.Day,tmYearToCalendar(t.Year));
	printf("setting log file: %s\r\n",logFile);
	
	// set alarm
	set_alarm();
	
	// initialize EXT_COMMUNICATION
	particle.begin(PARTICLE_USART,PARTICLE_MUX_SETTING,\
	PARTICLE_PINMUX_PAD0,PARTICLE_PINMUX_PAD1,PARTICLE_BAUDRATE);
	
	particle.configure_usart_callbacks(usart_write_callback,usart_read_callback);
	usart_asyc_read(&particle);
	
	char s[17];
	sprintf(s,"reset/mpr,%d\n",static_cast<int>(COMMAND_GENERIC_EVENT));
	particle.write(s);
	printf("writing to particle :: %s\r\n",s);
	
	
	// configure BOD module
	config_supply_manager();
	
	wdt_reset_count();
	
	// Turn off
	// SETUP COMPLETE, all LEDs should be off during proper operation
	port_pin_set_output_level(LED2, LED_OFF);
}

void init_app()
{
	reset_notify();
	
	config_led();
	
	config_gpio();
	
	// Buzzer test - ON
	buzzer_ctrl(LOW_O2_ALARM_DIVISOR);
	
	config_adc();
	
	free_i2c();
	
	config_wdt();
		
	init_lpr();
	
	// Buzzer test - OFF
	buzzer_ctrl(NONE_ALARM_DIVISOR);
		
	while(1) {
		
		if (flags.flagDataCollection) {
			flags.flagDataCollection = false;
			acquireLogCallback();
		}
		
	}
}

void free_i2c() 
{
	struct port_config pin_conf;
	port_get_config_defaults(&pin_conf);
	
	/* Edit config to set the pin as output */
	pin_conf.direction = PORT_PIN_DIR_OUTPUT;
	
	/* Set config */
	port_pin_set_config(SCL_I2C, &pin_conf);
	port_pin_set_output_level(SCL_I2C, true);
	
	port_get_config_defaults(&pin_conf);
	
	/* Edit config to set the pin as output */
	pin_conf.direction = PORT_PIN_DIR_INPUT;
	
	/* Set config */
	port_pin_set_config(SDA_I2C, &pin_conf);
	
	// toggle SCL to free SDA
	while (!port_pin_get_input_level(SDA_I2C)) {
		port_pin_set_output_level(SCL_I2C, false);
		delay_ms(1);
		port_pin_set_output_level(SCL_I2C, true);
		delay_ms(2);
	}	
		
}

#if (MPR_VERSION_CONFIG == 111)
uint8_t check_for_alarms() 
/*
		Critical Alarm Section (priority)
		*	STRUCTURE
		*						- TANK EMPTY WITH NO POWER, ALARM
		*						- TANK ALMOST EMPTY WITH NO POWER, ALARM
		*						- LOW QUALITY OXYGEN, ALARM
		*						- NO ALARM
		
*/
{
	static float battery_voltage_threshold = battery_depletion;
	
	uint8_t critical_alarm = ALARM_NONE;
	
	unsigned long int elapsedMinutes = (sys_time.callback_time - sys_time.oxygen_concentrator_start_time)/60;
	static bool was_alarm_previous = false;
	if (elapsedMinutes >= O2_TRANSIENT_TIMEOUT) {
		if (data.o2_voltage < MPR_OXYGEN_PERCENT_MIN && data.slpm_flow_rate > minumum_o2_flow && OXGYEN_SENSOR_CONFIG) {
			// ALARM - LOW QUALITY OXYGEN
			
			if (!was_alarm_previous) {
				sys_time.low_quality_oxygen_start_time = sys_time.callback_time;
			}
			
			was_alarm_previous = true;
			elapsedMinutes = (sys_time.callback_time - sys_time.low_quality_oxygen_start_time)/60;
			
			if (elapsedMinutes >= O2_ALARM_MIN_PERIOD) {
				critical_alarm |= ALARM_LOW_02_QUAL_CRITICAL_MSK;
			}
			
		} else {
			was_alarm_previous = false;
		}
	}
	
	if (!data.ac_line_status && data.battery_voltage < battery_voltage_threshold) {
		// ALARM - LOW BATTERY
		
		//set_alarm_state(ALARM_BATTERY_DEPLETION);
		
		critical_alarm |= ALARM_BATTERY_DEPLETION_CRITICAL_MSK;
		
		battery_voltage_threshold = battery_depletion_hysteresis;
		
		//battery_voltage_threshold = battery_depletion_hysteresis;
	} else {
		battery_voltage_threshold = battery_depletion;
	}
	/*
	if (data.battery_voltage > battery_voltage_threshold) {
		battery_voltage_threshold = battery_depletion;
	}
	*/
	if (!data.ac_line_status && data.psig_pressure_0 < ALARM_TANK_EMPTY_RED) {
		// ALARM - RED ALERT - TANK EMPTY
		
		//set_alarm_state(ALARM_POWER_FAILURE_LOW_O2);
		
		critical_alarm |= ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK;
	}
	
	
	data.alarm_status = static_cast<uint8_t>(critical_alarm);
	
	//if (critical_alarm == ALARM_NONE) {
		//// ALARM - NONE
		//set_alarm_state(ALARM_NONE);
		//return 0;
	//} else {
		//// set Audible alarm based on priority
		//if (critical_alarm & ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK) {
			//set_alarm_state(ALARM_POWER_FAILURE_LOW_O2);
		//} else if (critical_alarm & ALARM_BATTERY_DEPLETION_CRITICAL_MSK) {
			//set_alarm_state(ALARM_BATTERY_DEPLETION);
		//} else if (critical_alarm & ALARM_LOW_02_QUAL_CRITICAL_MSK) {
			//set_alarm_state(ALARM_LOW_02_QUAL);
		//}
	//}
	
	return 1;
	 
	 
	 
		/*
		if (!data.ac_line_status && data.psig_pressure_0 < ALARM_TANK_EMPTY_RED) {
			// ALARM - RED ALERT - TANK EMPTY
			set_alarm_state(ALARM_POWER_FAILURE_LOW_O2);
			data.alarm_status |= ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK;
			
		} 
		else if (data.battery_voltage < battery_depletion)
		{
			set_alarm_state(ALARM_BATTERY_DEPLETION);
			crit_alarm |= ALARM_BATTERY_DEPLETION_CRITICAL_MSK;
		}

		else if (data.o2_voltage < MPR_OXYGEN_PERCENT_MIN && data.slpm_flow_rate > minumum_o2_flow && OXGYEN_SENSOR_CONFIG) {
			// ALARM - LOW QUALITY OXYGEN
			set_alarm_state(ALARM_LOW_02_QUAL);
			crit_alarm |= ALARM_LOW_02_QUAL_CRITICAL_MSK;
		} 
		else {
			// ALARM - NONE
			set_alarm_state(ALARM_NONE);
			return 0;
		}
		
		data.alarm_status = crit_alarm;
		
		return 1;
		
		*/
}

uint8_t check_for_technical_alarms()  
/*
		Technical Alarms - added in MPR V 111
*/
{
	uint8_t tech_alarm = 0b0000;
	//if (data.mpr_state == FILL && (data.ac_load_0 > compressor_overcurrent || data.ac_load_0 < compressor_undercurrent || data.compressor_temperature > compressor_overtemp)){
	
	if ((ac_rms_1.irms_raw > compressor_overcurrent || data.compressor_temperature > compressor_overtemp) || \
			tAlarmStruct.failure_bypass_flag) {
		// Compressor on AND (compressor outside current range OR compressor overtemp)
		//data.technical_alarm_status = ALARM_COMP_FAILURE;
		printf("TEMP: %.2f, Amps: %.2f\r\n",data.compressor_temperature, data.ac_load_1);
		tech_alarm |= ALARM_COMP_FAILURE_TECHNICAL_MSK;
		
		// technical alarm TIMEOUT flag - sets system timeout sequence for compressor error
		if (!tAlarmStruct.failure_bypass_flag) {
			tAlarmStruct.failure_bypass_flag = true;
			//tAlarmStruct.failure_bypass_time = time;
			tAlarmStruct.failure_bypass_time = sys_time.callback_time;
		}
		if (tAlarmStruct.failure_bypass_flag) {
			
			// check elapsed time
			unsigned long int elapsedSeconds = (sys_time.callback_time - tAlarmStruct.failure_bypass_time);
			
			// re-establish ALARM ID, so that it's clear in DATA LOG
			//data.technical_alarm_status &= ALARM_COMP_FAILURE_TECHNICAL_MSK;
			
			printf("bypass from technical alarm remaining time: %d seconds\r\n",failure_bypass_timeout - elapsedSeconds );
			// reset bypass flag when ELAPSED TIMEOUT and COMPRESSOR TEMPERATURE within operating range
			if (elapsedSeconds >= failure_bypass_timeout && data.compressor_temperature <= compressor_overtemp) {
				tAlarmStruct.failure_bypass_flag = false;
			}
		}
	} 
	
	if (data.system_temperature > pcb_overtemp) {
		//data.technical_alarm_status = ALARM_PCB_OVER_TEMP;
		tech_alarm |= ALARM_PCB_OVER_TEMP_TECHNICAL_MSK;
	} 
	if (data.psig_pressure_1 > rotameter_overpressure || data.psig_pressure_1 <= roatmeter_underpressure){
		// 
		//data.technical_alarm_status = ALARM_FLOW_CAL_ERR;
		//tech_alarm |= 1 << 2;
		tech_alarm |= ALARM_FLOW_CAL_ERR_TECHNICAL_MSK;
	} 
	
	// NEED TO IMPLIMENT ALARM_FLOW_LOW_PRESSURE
	/*
	if (data.mpr_state == FILL && data.)
		tech_alarm |= ALARM_FLOW_LOW_PRESSURE_TECHNICAL_MSK;
	*/
	
	data.technical_alarm_status = tech_alarm;
}

uint8_t check_for_warning_alarms()
/*
		Warning alarm section - Added V 111
*/
{
	if (data.battery_voltage <= battery_depletion_yield) {
			data.warning_alarm_status = ALARM_BATTERY_DEPLETION_YIELD;
	}
	
	else if (data.o2_time_remaining <= empty_tank_cutoff_yield_threshold && !data.ac_line_status && data.slpm_flow_rate > minumum_o2_flow) {
		// ALARM - YEILD - TANK NEAR EMPTY
		data.warning_alarm_status = ALARM_POWER_FAILURE_LOW_O2_YIELD;
	}
	else {
		data.warning_alarm_status = ALARM_NONE;
	}
}

uint8_t create_user_notification() 
/*
	Combine alarm conditions to create USER NOTIFICATION
	
	1 (Highest Severity): Transfer Patient to backup 
	2: Monitor Patient, transfer if needed
	3: Notify staff immediately
*/
{
	//if (data.alarm_status == ALARM_POWER_FAILURE_LOW_O2) {
	if (data.alarm_status & ALARM_POWER_FAILURE_LOW_O2_CRITICAL_MSK){
		// CASE 1
		data.user_notification = 1;
	}
	//else if (	data.alarm_status == ALARM_BATTERY_DEPLETION || \
				data.alarm_status == ALARM_LOW_02_QUAL) {
	else if (	data.alarm_status & ALARM_BATTERY_DEPLETION_CRITICAL_MSK || \
				data.alarm_status & ALARM_LOW_02_QUAL_CRITICAL_MSK || \
				data.technical_alarm_status & ALARM_FLOW_CAL_ERR_TECHNICAL_MSK || \
				data.technical_alarm_status & ALARM_FLOW_LOW_PRESSURE_TECHNICAL_MSK) {
		// CASE 2				
		data.user_notification = 2;
	}
	else if (	data.technical_alarm_status & ALARM_PCB_OVER_TEMP_TECHNICAL_MSK || \
				data.technical_alarm_status & ALARM_COMP_FAILURE_TECHNICAL_MSK ) {
		// CASE 3
		data.user_notification = 3;
	} 
	else {
		data.user_notification = 0;
	}
	
}
#endif	// V 111

#if (MPR_VERSION_CONFIG == 100 || MPR_VERSION_CONFIG == 110)
uint8_t check_for_alarms() 

{
		/*
		 *	STRUCTURE
		 *						- TANK EMPTY WITH NO POWER, ALARM
		 *						- TANK ALMOST EMPTY WITH NO POWER, ALARM
		 *						- LOW QUALITY OXYGEN, ALARM
		 *						- NO ALARM
		 */
		if (!data.ac_line_status && data.psig_pressure_0 < ALARM_TANK_EMPTY_RED) {
			// ALARM - RED ALERT - TANK EMPTY
			set_alarm_state(ALARM_POWER_FAILURE_LOW_O2);
			return 1;
		}else if (data.o2_time_remaining <= empty_tank_cutoff_yield_threshold && !data.ac_line_status && data.slpm_flow_rate > minumum_o2_flow) {
			// ALARM - YEILD - TANK NEAR EMPTY
			set_alarm_state(ALARM_POWER_FAILURE_LOW_O2_YIELD);
			return 1;
		}else if (data.o2_voltage < MPR_OXYGEN_PERCENT_MIN && data.slpm_flow_rate > minumum_o2_flow && OXGYEN_SENSOR_CONFIG) {
			// ALARM - LOW QUALITY OXYGEN
			set_alarm_state(ALARM_LOW_02_QUAL);
			return 1;
		} else {
			// ALARM - NONE
			set_alarm_state(ALARM_NONE);
			return 0;
		}
}
#endif	// V 110

void checkVAC(){
	// check VAC state, update data structure
	// INPUT LINES HAVE EXTERNAL PULL-UP, invert logic since this is active LOW
	data.ac_line_status = !port_pin_get_input_level(VAC_PRE_INTERRUPT_PIN);
	data.ac_switch_status = !port_pin_get_input_level(VAC_POST_INTERRUPT_PIN);
	
	// change LCD backlight if on battery power
	if (data.ac_line_status) {
		set_power_state(FULL_POWER);
	} else {
		set_power_state(LOW_POWER);
	}
}

void set_power_state(power_state p) 
/*
 *	Optimize battery power consumption, 
 *	currently only LCD backlight implemented 
 */
{
	static enum power_state prev_state = FULL_POWER;
	if (p != prev_state) {
		prev_state = p;
		//data.mpr_state = static_cast<uint8_t>(p);
		switch (p){
			case (FULL_POWER):
				display_set_backlight(85);
				break;
			case (LOW_POWER):
				display_set_backlight(10);
				break;
		}
	}
}

void vacLogicCallback() {
	flags.flagACMains = true; // indicate status change
	//!port_pin_get_input_level(VAC_POST_INTERRUPT_PIN);
	
}

void config_led()
{
	#ifdef XPLAINED_SETUP
		struct port_config pin_conf;
		port_get_config_defaults(&pin_conf);

		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;

		/* Set config on Slave Select pin */
		port_pin_set_config(EXT2_IOXPLAINED_LED, &pin_conf);
		port_pin_set_output_level(EXT2_IOXPLAINED_LED, LED_ON);
	#endif
	#ifdef	blah
		struct port_config pin_conf;
		port_get_config_defaults(&pin_conf);

		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;

		/* Set config on Slave Select pin */
		port_pin_set_config(LED3, &pin_conf);
		port_pin_set_output_level(LED3, LED_OFF);
		
		port_pin_set_config(LED2, &pin_conf);
		port_pin_set_output_level(LED2, LED_OFF);
		
		port_pin_set_config(LED1, &pin_conf);
		port_pin_set_output_level(LED1, LED_OFF);
		
		// cycle
		uint32_t cycleDelay = 200;
		port_pin_set_output_level(LED3, LED_ON);
		delay_ms(cycleDelay);
		port_pin_set_output_level(LED3, LED_OFF);
		port_pin_set_output_level(LED1, LED_ON);
		delay_ms(cycleDelay);
		port_pin_set_output_level(LED1, LED_OFF);
		port_pin_set_output_level(LED2, LED_ON);
		delay_ms(cycleDelay);
		port_pin_set_output_level(LED2, LED_OFF);
		port_pin_set_output_level(LED1, LED_ON);
		delay_ms(cycleDelay);
		port_pin_set_output_level(LED1, LED_OFF);
		port_pin_set_output_level(LED3, LED_ON);
		delay_ms(cycleDelay);
		port_pin_set_output_level(LED3, LED_OFF);
		port_pin_set_output_level(LED2, LED_ON);
		
	#endif
}

void wdt_callback(){
	printf("watchdog\r\n");
}
void config_wdt() {
	struct wdt_conf conf;
	wdt_get_config_defaults(&conf);
	/* Set the Watchdog configuration settings */
	conf.always_on				= false;
	conf.enable					= true;
	
	conf.timeout_period       = WDT_PERIOD_16384CLK;
	conf.early_warning_period = WDT_PERIOD_8192CLK;
	
	/* Initialize and enable the Watchdog with the user settings */
	wdt_set_config(&conf);

	//wdt_register_callback(wdt_callback,WDT_CALLBACK_EARLY_WARNING);
	//wdt_enable_callback(WDT_CALLBACK_EARLY_WARNING);
}

void config_gpio() {
	#ifdef	MPR_SYSTEM_ARCHITECTURE
		// GPIO
		struct port_config pin_conf;
		port_get_config_defaults(&pin_conf);
		/*
		struct tc_config config_tc;
		struct tc_module tc_instance;
		tc_get_config_defaults(&config_tc);
		config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
		//config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV256;
		config_tc.wave_generation = TC_WAVE_GENERATION_NORMAL_PWM;
		config_tc.pwm_channel[0].enabled = true;
		config_tc.pwm_channel[0].pin_out = PIN_PB12E_TC0_WO0 ;
		config_tc.pwm_channel[0].pin_mux = MUX_PB12E_TC0_WO0;
		config_tc.counter_16_bit.compare_capture_channel[0] = (0xFFFF / 4);

		
		tc_init(&tc_instance,TC0,&config_tc);
		tc_enable(&tc_instance);
				*/
		// CONFIG BUZZER control
		
		tcc_get_config_defaults(&config_tcc, CONF_PWM_MODULE_2);
		config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
		config_tcc.counter.period = 0xFFFF;
		config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;		
		
		config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0x0000);	// ALWAYS HIGH (0x0000)
		config_tcc.counter.oneshot = false;
		config_tcc.compare.wave_polarity[CONF_PWM_CHANNEL_0] = TCC_WAVE_POLARITY_0; // invert waveform, active HIGH TCC_WAVE_POLARITY_1
		config_tcc.pins.enable_wave_out_pin[CONF_PWM_OUTPUT] = true;
		config_tcc.pins.wave_out_pin[CONF_PWM_OUTPUT]        = BUZZER_CTRL_PIN;
		config_tcc.pins.wave_out_pin_mux[CONF_PWM_OUTPUT]    = CONF_BUZZ_OUT_MUX;
		tcc_init(&tcc_instance, CONF_PWM_MODULE_2, &config_tcc);
		tcc_enable(&tcc_instance);
			
		/*
		tcc_get_config_defaults(&config_tcc, CONF_PWM_MODULE_0);
		config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
		config_tcc.counter.period = 0xFFFF;
		config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;		

		config_tcc.compare.match[0] = (0xFFFF / 2);	// ALWAYS HIGH (0x0000)
		config_tcc.counter.oneshot = false;
		config_tcc.compare.wave_polarity[0] = TCC_WAVE_POLARITY_0; // invert waveform, active HIGH TCC_WAVE_POLARITY_1
		config_tcc.pins.enable_wave_out_pin[0] = true;
		config_tcc.pins.wave_out_pin[0]        = PIN_PA13F_TCC0_WO7;
		config_tcc.pins.wave_out_pin_mux[0]    = MUX_PA13F_TCC0_WO7;
		tcc_init(&tcc_instance, CONF_PWM_MODULE_0, &config_tcc);
		tcc_enable(&tcc_instance);
		*/
		
		#ifdef PEDOX_V2_SETUP
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		//pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		//port_pin_set_config(BUZZER_CTRL_PIN, &pin_conf);
		//port_pin_set_output_level(BUZZER_CTRL_PIN, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL0, &pin_conf);
		port_pin_set_output_level(SOL0, false);

		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		
		/* Set config */
		port_pin_set_config(SOL2, &pin_conf);
		port_pin_set_output_level(SOL2, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL3, &pin_conf);
		port_pin_set_output_level(SOL3, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL4, &pin_conf);
		port_pin_set_output_level(SOL4, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL5, &pin_conf);
		port_pin_set_output_level(SOL5, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR0, &pin_conf);
		port_pin_set_output_level(SSR0 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR1, &pin_conf);
		port_pin_set_output_level(SSR1 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR2, &pin_conf);
		port_pin_set_output_level(SSR2 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR3, &pin_conf);
		port_pin_set_output_level(SSR3 ,false);
		
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(FT_VM800_PWRDWN_PIN, &pin_conf);
		port_pin_set_output_level(FT_VM800_PWRDWN_PIN, true);
		
		
		port_get_config_defaults(&pin_conf);

		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_INPUT;
		pin_conf.input_pull = PORT_PIN_PULL_NONE;
		
		/* Set config on Slave Select pin */
		port_pin_set_config(VAC_PRE_INTERRUPT_PIN, &pin_conf);
		
		
		port_get_config_defaults(&pin_conf);

		// Edit config to set the pin as output 
		pin_conf.direction = PORT_PIN_DIR_INPUT;
		pin_conf.input_pull = PORT_PIN_PULL_NONE;
		
		// Set config on Slave Select pin
		port_pin_set_config(VAC_POST_INTERRUPT_PIN, &pin_conf);
		
		/*
		struct extint_chan_conf config_extint_chan;
		extint_chan_get_config_defaults(&config_extint_chan);
		
		// VAC POST SWITCH
		config_extint_chan.gpio_pin = VAC_POST_INTERRUPT_PIN;
		config_extint_chan.gpio_pin_mux = VAC_POST_PINMUX;
		config_extint_chan.gpio_pin_pull = EXTINT_PULL_NONE;
		config_extint_chan.detection_criteria = EXTINT_DETECT_BOTH;
		config_extint_chan.enable_async_edge_detection = true;

		extint_chan_set_config(VAC_POST_INTERRUPT, &config_extint_chan);
		
		// register callback
		extint_register_callback(checkVAC, VAC_POST_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		extint_chan_enable_callback(VAC_POST_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		*/
		
		system_interrupt_priority_level eic_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_EIC);
		printf("EIC Priority: %d\r\n",(int)eic_level);
		
		//port_pin_set_output_level(MID_PWR_CTRL, false);
		/*
		// INTERRUPTS
		struct extint_chan_conf config_extint_chan;
		extint_chan_get_config_defaults(&config_extint_chan);
	
		// VAC PRE SWITCH
		config_extint_chan.gpio_pin = VAC_PRE_INTERRUPT_PIN;
		config_extint_chan.gpio_pin_mux = VAC_PRE_PINMUX;
		config_extint_chan.gpio_pin_pull = EXTINT_PULL_NONE;
		config_extint_chan.detection_criteria = EXTINT_DETECT_BOTH;
		config_extint_chan.enable_async_edge_detection = true;

		extint_chan_set_config(VAC_PRE_INTERRUPT, &config_extint_chan);
		
		// VAC POST SWITCH
		config_extint_chan.gpio_pin = VAC_POST_INTERRUPT_PIN;
		config_extint_chan.gpio_pin_mux = VAC_POST_PINMUX;
		config_extint_chan.gpio_pin_pull = EXTINT_PULL_NONE;
		config_extint_chan.detection_criteria = EXTINT_DETECT_BOTH;
		config_extint_chan.enable_async_edge_detection = true;

		extint_chan_set_config(VAC_POST_INTERRUPT, &config_extint_chan);
		
		// register callback
		extint_register_callback(checkVAC, VAC_PRE_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		extint_chan_enable_callback(VAC_PRE_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		
		extint_register_callback(checkVAC, VAC_POST_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		extint_chan_enable_callback(VAC_POST_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
		*/
		#endif
		
		#ifdef PEDOX_V4_SETUP
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		//pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		//port_pin_set_config(BUZZER_CTRL_PIN, &pin_conf);
		//port_pin_set_output_level(BUZZER_CTRL_PIN, false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL0, &pin_conf);
		port_pin_set_output_level(SOL0, false);

		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SOL1, &pin_conf);
		port_pin_set_output_level(SOL1, false);

		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR0, &pin_conf);
		port_pin_set_output_level(SSR0 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR1, &pin_conf);
		port_pin_set_output_level(SSR1 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR2, &pin_conf);
		port_pin_set_output_level(SSR2 ,false);
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(SSR3, &pin_conf);
		port_pin_set_output_level(SSR3 ,false);
		
		
		port_get_config_defaults(&pin_conf);
		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_OUTPUT;
		
		/* Set config */
		port_pin_set_config(FT_VM800_PWRDWN_PIN, &pin_conf);
		port_pin_set_output_level(FT_VM800_PWRDWN_PIN, true);
		
		
		port_get_config_defaults(&pin_conf);

		/* Edit config to set the pin as output */
		pin_conf.direction = PORT_PIN_DIR_INPUT;
		pin_conf.input_pull = PORT_PIN_PULL_NONE;
		
		/* Set config on Slave Select pin */
		port_pin_set_config(VAC_PRE_INTERRUPT_PIN, &pin_conf);
		
		
		port_get_config_defaults(&pin_conf);

		// Edit config to set the pin as output 
		pin_conf.direction = PORT_PIN_DIR_INPUT;
		pin_conf.input_pull = PORT_PIN_PULL_NONE;
		
		// Set config on Slave Select pin
		port_pin_set_config(VAC_POST_INTERRUPT_PIN, &pin_conf);
		
		system_interrupt_priority_level eic_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_EIC);
		printf("EIC Priority: %d\r\n",(int)eic_level);
		
		#endif
	#endif
}


/*
float read_adc(){
	
	// read ADC channels, I dont like WAITING for read to finish
	adc18.read_asyc();
	
	while (L21_ADC::adc_read_done == false) {
	}
		
	return adc18.getValue();
}
*/

void update_adc_reference(uint16_t numsamples) 
/*
	update external reference by measuring internal BANDGAP reference
	this is create accurate ADC calculations, even if EXTERNAL REFERENCE drops
*/
{
	adc.set_positive_pin(ADC_POSITIVE_INPUT_SCALEDCOREVCC);
	
	adc.read_asyc(numsamples);
	while (L21_ADC::adc_read_done == false) {
	}
	
	// constants are calculated from Polynomial fit,
	float adc_ref = adc.getAdcBitValue(); 
	
	adc.adc_conv.reference = ( adc_ref - 584.8849)/(-93.4617);
	
	// constants if BANDGAP is used
	// I had an issue trying to configure bandgap, READ COMPLETE callback would never trigger
	// datasheet says SAMPLE CONTROL register needs to the same as INPUT CHANNEL for bandgap to work
	// but i couldn't get it to work by manually setting the bits. ASF does not provide an interface function
	//adc.adc_conv.reference = ( adc_ref - 2650.0)/(-427.736);
}

float read_adc(uint8_t ch) {
	// read ADC channels, I dont like WAITING for read to finish
	adc.set_positive_pin(ch);
	adc.read_asyc();
	
	while (L21_ADC::adc_read_done == false) {
	}
	
	return adc.getValue();
}

float read_adc(uint8_t ch, uint16_t numsamples) {
	// read ADC channels, I dont like WAITING for read to finish
	adc.set_positive_pin(ch);
	adc.read_asyc(numsamples);
	
	while (L21_ADC::adc_read_done == false) {
	}
	
	return adc.getValue();
}

float read_adc_current(uint8_t ch) 
/*
	INPUT:	(uint8_t) ch - ADC channel number
	RETURN: (float) - Irms current, convert output voltage of current transformer
*/
{
	static const uint16_t numSamples = 80;
	// read ADC channels, I dont like WAITING for read to finish
	adc.set_positive_pin(ch);
	adc.read_asyc(numSamples);
	
	while (L21_ADC::adc_read_done == false) {
	}
	static float value[numSamples];
	
	// get ADC storage array
	adc.getValueArray(value);
	float sum = 0;
	for (int i = 0; i < numSamples; i++) {
		// convert according to DATASHEET
		sum += pow(((value[i] / A_CONV - 2.5)),2);
	}
	sum /= (float)numSamples; //500.0f
	
	sum = sqrt(sum);
	return (sum / 0.047f);
}

void config_adc(){
	
	// create ADC object
	//L21_ADC adc = L21_ADC(O2_ADC_CH);
	
	// 3.3V reference
	adc.setAdcRef(ADC_REFERENCE_INTVCC2);
	adc.adc_conv.reference = 3.3;
	// 12 bit
	adc.setResolution(12);
	adc.setOffsetCorrection(0x8FF);
	// max samples
	adc.adcNumSamples = 500;
	// initialize ADC system peripheral
	adc.init();
	// register static callback
	adc.configure_adc_callbacks();
	
	
	system_interrupt_priority_level adc_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_ADC);
	system_interrupt_priority_level eic_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_EIC);
	printf("ADC Priority: %d\r\n",(int)adc_level);
	printf("EIC Priority: %d\r\n",(int)eic_level);
	
	// force EIC to priority 1, so ADC is level 0
	// this is because we use ADC callback within a EIC interrupt
	system_interrupt_set_priority(SYSTEM_INTERRUPT_MODULE_EIC,SYSTEM_INTERRUPT_PRIORITY_LEVEL_1);
	
	/*
	adc18.setAdcRef(ADC_REFERENCE_INTREF);
	adc18.setResolution(12);
	adc18.setOffsetCorrection(0b1111);
	adc18.adcNumSamples = 5;
	adc18.init();
	
	adc18.configure_adc_callbacks();
	
	
	system_interrupt_priority_level adc_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_ADC);
	system_interrupt_priority_level eic_level = system_interrupt_get_priority(SYSTEM_INTERRUPT_MODULE_EIC);
	printf("ADC Priority: %d\r\n",(int)adc_level);
	printf("EIC Priority: %d\r\n",(int)eic_level);
	
	// force EIC to priority 1, so ADC is level 0
	// this is because we use ADC callback within a EIC interrupt
	system_interrupt_set_priority(SYSTEM_INTERRUPT_MODULE_EIC,SYSTEM_INTERRUPT_PRIORITY_LEVEL_1);
	/*
	adc1.setAdcRef(ADC_REFERENCE_INTVCC1);
	adc1.setResolution(ADC_RESOLUTION_12BIT);
	
	adc13.setAdcRef(ADC_REFERENCE_INTVCC1);
	adc13.setResolution(ADC_RESOLUTION_12BIT);
	
	adc18.setAdcRef(ADC_REFERENCE_INTVCC1);
	adc18.setResolution(ADC_RESOLUTION_12BIT);
	
	// ADC registers cannot handle multiple configurations to be set
	// so, everytime we SWITCH between ADC input reading, L21_ADC.configure_adc()
	// needs to be called
	adc1.init();
	adc13.init();
	adc18.init();
	*/
}

void reset_notify()
{
	// Why are we being reset now
	printf("Reset Cause: ");
	switch(system_get_reset_cause()) {
		case SYSTEM_RESET_CAUSE_BACKUP:							printf("BACKUP"); break;
		case SYSTEM_RESET_CAUSE_BOD12:							printf("BOD12"); break;
		case SYSTEM_RESET_CAUSE_BOD33:							printf("BOD33"); break;
		case SYSTEM_RESET_CAUSE_EXTERNAL_RESET:					printf("EXTERNAL RESET"); break;
		case SYSTEM_RESET_CAUSE_POR:							printf("POR"); break;
		case SYSTEM_RESET_CAUSE_SOFTWARE:						printf("SOFTWARE-initiated"); break;
		case SYSTEM_RESET_CAUSE_WDT:							printf("WatchdogTimer"); break;
		default:
		printf("ERR: not specified (why?)");
	}
	printf("\r\n");
	printf("Backup Exit Cause: ");
	switch(system_get_backup_exit_source()) {
		case SYSTEM_RESET_BACKKUP_EXIT_BBPS:					printf("BBPS"); break;
		case SYSTEM_RESET_BACKKUP_EXIT_EXTWAKE:					printf("EXTWAKE"); break;
		case SYSTEM_RESET_BACKKUP_EXIT_RTC:						printf("RTC"); break;
		default:
		printf("ERR: not specified (why?)");
	}
	printf("\r\n");
	
	printf("Is battery backup SUPC->APWSRDY?: %lu\r\n",SUPC->STATUS.bit.APWSRDY);
	printf("Is battery backup SUPC->BBPS?: %lu\r\n",SUPC->STATUS.bit.BBPS);
}

void config_supply_manager(){
	struct bod33_config config;
	bod33_get_config_defaults(&config);
	config.action = BOD33_ACTION_NONE;
	
	config.level = 0x31; // ~3.11V which allows the battery to be ~3.2V
	
	bod33_set_config(&config);
	bod33_enable();
}

#ifdef PEDOX_V1_SETUP
void rtc_alarm_callback()
{
	port_pin_toggle_output_level(EXT2_IOXPLAINED_LED);
	
	struct rtc_calendar_time time;
	struct rtc_calendar_alarm_time alarm;
	
	rtc.getTime(&time);

	// increment ALARM
	alarm.time.second = alarm.time.second + 5;
	alarm.time.second = alarm.time.second % 60;
	rtc.setAlarm(&alarm,RTC_CALENDAR_ALARM_MASK_SEC);
	
	printf("\n%d/%d/%u %d:%d:%d\r\n",time.month,time.day,time.year,time.hour,time.minute,time.second);
	printf("%d/%d/%u %d:%d:%d\r\n",alarm.time.month,alarm.time.day,alarm.time.year,alarm.time.hour,alarm.time.minute,alarm.time.second);
}
#endif

#ifdef PEDOX_V1_SETUP
void test_rtc_callback()
{
	struct rtc_calendar_time time;
	struct rtc_calendar_alarm_time alarm;
	
	rtc.init();

	// Software reset is only achieved when DEBUGGING
	// general reprogramming pulls RESET line, so reset is EXTERNAL RESET
	if (SYSTEM_RESET_CAUSE_SOFTWARE == system_get_reset_cause())
	// set RTC to compile time of THIS FILE
		rtc.setTime(__DATE__,__TIME__);
	
	rtc.getTime(&time);
	alarm.time = time;
	alarm.time.second = alarm.time.second + 10;
	alarm.time.second = alarm.time.second % 60;
	printf("%d/%d/%u %d:%d:%d",time.month,time.day,time.year,time.hour,time.minute,time.second);
	
	rtc.attachInterrupt(rtc_alarm_callback);
	rtc.setAlarm(&alarm,RTC_CALENDAR_ALARM_MASK_SEC);
	
	
	while(1){}
	
}
#endif


void touchScreenHandler(uint8_t tag)
/*
 * callback for display touchscreen
 * currently not used
 */
{
	static uint32_t i = 0;
	switch (tag)
	{
		case TAG_MAIN_FULL_TO_SETTINGS:
			port_pin_toggle_output_level(FT_VM800_LED_PIN);
			display_home_full();
			break;
	}
}



void usart_asyc_read(EXT_COMM *usart){

	usart->asyc_read(comm_rx_buffer,1);
}



void usart_read_callback(struct usart_module *const usart_module)
/*
 * Asynchronous read callback, issued when USART->ASYC_READ(BUFFER_SIZE) is filled
*/
{
	
	//dataReady = true;
	//uint8_t response = comm_handler(comm_rx_buffer);
	//usart_write_buffer_job(usart_module,
	//(uint8_t *)comm_rx_buffer, MAX_RX_BUFFER_LENGTH);
	
	//particle.asyc_read(comm_rx_buffer,1);
		
	rxBuff.push_back(comm_rx_buffer[0]);
	
	if (rxBuff.back() == 10 & rxBuff.size() > 1) {
		//uint8_t dd = rxBuff.back();
		
		uint8_t *t = reinterpret_cast<uint8_t*> (&rxBuff[0]);
		//comm_handler(t);
		
		comm_handler(rxBuff);
		
		// UNABLE TO ISSUE WRITE AND READ within THIS CALLBACK
		//usart_write_buffer_job(&cdc_uart.usart_instance, \
		//	t,rxBuff.size());
			
		
		rxBuff.clear();
		
		//usart_write_buffer_job(&cdc_uart.usart_instance, \
		//tx,MAX_RX_BUFFER_LENGTH);
	}
	
	usart_asyc_read(&particle);
	//usart_write_buffer_job(&cdc_uart.usart_instance, \
	//	(uint8_t *)comm_rx_buffer,MAX_RX_BUFFER_LENGTH);
	
	
	//uint8_t *char_rx = comm_rx_buffer;
	
	//hdlc.charReceiver(*comm_rx_buffer);
	//hdlc.charReceiver((uint8_t)atoi(char_rx));
	
	
	//usart_write_buffer_job(usart_module,
	//(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
	
	//usart_write_buffer_job(&usart_instance,
	//(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
}

void usart_write_callback(struct usart_module *const usart_module)
{
	//port_pin_toggle_output_level(LED_0_PIN);
}

void send_character(uint8_t data){
}

uint8_t comm_handler(std::vector<uint8_t> rxBuff) {
		uint8_t response_code;
		// OPCODE-DATA
		char *pch, *opcodeptr, *dataptr;
		
		
		// create vector copy
		std::vector<uint8_t> buffHolder(rxBuff);
	
		uint8_t *buffer = reinterpret_cast<uint8_t*> (&rxBuff[0]);
		uint8_t *b = reinterpret_cast<uint8_t*> (&buffHolder[0]);		
		dataptr = strtok((char*)b,"\n");
		if (dataptr != NULL) {
			strcat(dataptr,"\n");
			//std::string s;
			//s.assign(dataptr);
			//s.append("\n");
		
			uint8_t framebuffer[16] = {0};
			char holder[16][25] = {0};
			uint8_t i = 0;
			// strtok affects "buffer", 
			pch = strtok((char*)buffer,",");
			strcpy(holder[i],pch);
			framebuffer[i++] =  (uint32_t) atoi(pch);
			opcodeptr = pch;
			while (pch != NULL) {
				pch = strtok(NULL, ",");
				//dataptr = pch;
				strcpy(holder[i],pch);
				framebuffer[i++] = (uint32_t)atoi(pch);
			
			}
			uint8_t * ptr = framebuffer;
			ptr += 1;
		
		
		enum serial_commands command = static_cast<serial_commands>(framebuffer[0]);
		
		switch (command){
			case COMMAND_ERROR:break;
			case COMMAND_TIMESYNC:
				response_code = command_timesync(holder[1],holder[2],i-2); break; // subtract loop +1 and OPCODE +1
				break;
			case COMMAND_RESET:
				response_code = command_reset();
				break;
			case COMMAND_SET_LOC_REC:
				response_code = command_set_local_recording(framebuffer[1]);
				break;
			case COMMAND_RELAY:			
				particle.write(dataptr);
				response_code = (uint8_t)COMMAND_RELAY;
				break;
			case COMMAND_WIRELESS_AWAKE:
				cellular.awake = true;//(bool)framebuffer[1];
				response_code = 1;
				break;
			default:
				printf("unrecognized operation code\r\n%s\r\n",b);
				response_code = 0;
		}
		
		
		return response_code;
			}
			printf("NULL STRTOK!\r\n");
			return 0;
}

uint8_t comm_handler(volatile uint8_t *buffer)
/*
*/
{
	uint8_t response_code;
	// OPCODE-DATA
	char *pch, *opcodeptr, *dataptr;
	//uint8_t * origBuffer = (uint8_t*)buffer;
	char * origBuffer = strtok((char*)buffer,"\n");
	
	uint8_t framebuffer[16] = {0};
	char holder[16][25] = {0};
	uint8_t i = 0;
	pch = strtok((char*)buffer,",");
	strcpy(holder[i],pch);
	framebuffer[i++] =  (uint32_t) atoi(pch);
	opcodeptr = pch;
	while (pch != NULL) {
		pch = strtok(NULL, ",");
		dataptr = pch;
		strcpy(holder[i],pch);
		framebuffer[i++] = (uint32_t)atoi(pch);
		
	}
	uint8_t * ptr = framebuffer;
	ptr += 1;
	
	
	enum serial_commands command = static_cast<serial_commands>(framebuffer[0]);
	switch (command){
		case COMMAND_ERROR:break;
		case COMMAND_TIMESYNC:	
			//char * d = holder[1];
			//char * t = holder[2];		
			response_code = command_timesync(holder[1],holder[2],i-2); break; // subtract loop +1 and OPCODE +1
			break;
		case COMMAND_RESET:
			response_code = command_reset();
			break;
		case COMMAND_RELAY:
			//response_code = command_relay((uint8_t*)origBuffer, i*2);
			break;
		default:	
			response_code = 0;					
	}
	
	return response_code;
}

void hdlc_command_router(const uint8_t *framebuffer, uint16_t framelength) {
	enum serial_commands command = static_cast<serial_commands>(framebuffer[0]);
	switch(command)
	{
		case COMMAND_ERROR: command_error(); break;
		case COMMAND_TIMESYNC:				
			break;
		//	command_timesync(framebuffer, framelength); break;
		default:
			break;
	}
}

uint8_t command_timesync(const char *d,const char *t,uint16_t framelength) {
	printf("timesync command received...\r\n");
	dsRTC.setTime(d,t);
	
	// Time can be offset enough that RTC interrupt will not trigger, update 
	set_alarm();
	return 33;
}

uint8_t command_set_local_recording(uint8_t status) {
	printf("LOCAL RECORDING SETTING: %d\r\n",status);
	
	data.local_recording_status = status;
	if (status) {
		dsRTC.clearAlarm(ALARM_2);
	} else {
		tmElements_t t;
		
		// clear alarm, release INT line
		dsRTC.clearAlarm(ALARM_2);
		
		// increment ALARM, re grab current TIME, note we are not including time to get data from sensors
		// this would be CONSTANT SPACING, not CONSTANT INTERVAL ()
		dsRTC.getTime(t);
		printf("current time: %d,%d,%d\r\n",t.Hour,t.Minute,t.Second);
		t.Minute = (t.Minute + API_LOCAL_REC_TIMEOUT) % 60;
		dsRTC.setAlarm(ALM2_MATCH_MINUTES, 0,t.Minute,0,0);
		printf("sd logging set for: %d,%d,%d\r\n",t.Hour,t.Minute,t.Second);
	}
	/*
	char s[17];
	sprintf(s,"setLocalRecording/lpr,%d,%d\n",status,static_cast<int>(COMMAND_GENERIC_EVENT));
	particle.write(s);
	printf("writing to particle :: %s\r\n",s);
	*/
	return 0;
}

uint8_t command_reset(void) 
/* system resets, so doesn't return a value */
{
	printf("SYSTEM RESETTING....\r\n");
	system_reset();
}


uint8_t command_error(void) {
	
}

float conv_adc_to_p(float adc_val, float conv_factor) {
	
	float res = (adc_val - P_LOW_CUTOFF)/conv_factor;
	if (res < 0) {
		res = 0;
	}
	return res;
}

float conv_adc_to_o2(float adc_val,float conv_factor) {
	float baseValue = (adc_val * conv_factor) + O2_OFFSET;
	float pChange = (-0.0017*(baseValue) + 0.1696);
	return baseValue - (baseValue * pChange);
	
	//return (adc_val * conv_factor) + O2_OFFSET;
}

float conv_adc_to_batt(float adc_val, float conv_factor) {
	return (adc_val / conv_factor);
}

float conv_adc_to_amps(float adc_val, float conv_factor) {
	// F01P15 has linear characteristic curve, compensate for slope 
	// offset is for single-ended reading with bidirectional current
	return (((adc_val / conv_factor) - 2.5) / 0.1416);
}

// keep track of LM_SIZE previous readings to create a WINDOW average
// helper function
float running_average(float M)
{
	//#define LM_SIZE 10				// Buffer Size
	const uint8_t LM_SIZE = 10;
	static float LM[LM_SIZE];			// LastMeasurements
	
	static BYTE index = 0;
	static float sum = 0;
	static BYTE count = 0;
	
	// keep sum updated to improve speed.
	sum -= LM[index];
	LM[index] = M;
	sum += LM[index];
	index++;
	index = index % LM_SIZE;
	if (count < LM_SIZE) count++;

	return sum / count;
}

void irms_running_average(float M, AC_LOAD *ac_rms) 
{
	
	// keep sum updated to improve speed.
	ac_rms->sum -= ac_rms->LM[ac_rms->index];
	ac_rms->LM[ac_rms->index] = M;
	ac_rms->sum += ac_rms->LM[ac_rms->index];
	ac_rms->index++;
	ac_rms->index = ac_rms->index % ac_rms->LM_SIZE;
	if (ac_rms->count < ac_rms->LM_SIZE) ac_rms->count++;

	ac_rms->irms = ac_rms->sum / ac_rms->count;
}

unsigned long int timeDifference(tmElements_t startTime, tmElements_t EndTime) {
	
}

bool fill_rate_calc(float M, bool refresh, time_t tElement) {
	static bool timeoutActive = false;
	static float threshold = 0.75;
	static float LM[2];
	static bool firstInsert = true;
	static time_t timeoutStart = tElement;
	
	if (refresh) {
		firstInsert = true;
		//timeoutActive = false;
		return 1;
	}
	if (firstInsert) {
		firstInsert = false;
		LM[0] = M;
		timeoutStart = tElement;
		
		// flip status for TIMER
		//timeoutActive = !timeoutActive;
	}
	unsigned long int elapsedSeconds = tElement - (timeoutStart);
	
	if (!timeoutActive) {
		float pChange = M - LM[0];	
		float instaSlope = (pChange) / (elapsedSeconds);
		printf("instaSlope: %.5f\r\n",instaSlope);
		printf("Pressure Start: %.2f :: Pressure Now: %.2f :: pChange: %.3f\r\n", LM[0],M,pChange);
		printf("Fill Segment Remaining: %d sec.\r\n",API_COMP_OPTIMIZE_TIMEOUT - elapsedSeconds);
		
		if (elapsedSeconds >= API_COMP_OPTIMIZE_TIMEOUT) {
			firstInsert = true;
			timeoutStart = tElement;
			if (pChange < threshold) {
				printf("pRise: %.5f\r\n",pChange);
				timeoutActive = true;
				// BYPASS
				return 0;
			}
		}
		// FILL
		return 1;
	}else {
		printf("Timeout remaining: %d sec.\r\n",API_COMP_OPTIMIZE_TIMEOUT - elapsedSeconds);
		if (elapsedSeconds >= API_COMP_OPTIMIZE_TIMEOUT) {
			timeoutActive = false;
			firstInsert = true;
			// FILL
			return 1;
	}
	// BYPASS
	return 0;
		
	}
	
}

bool fill_rate_calc(float M, bool refresh){
	#define SAMPLE_PERIOD 60
	static bool timeoutActive = false;
	static float threshold = 0.75;
	static tmElements_t startTime;
	static tmElements_t nextCheckin;
	static uint8_t checkinMinutes = 4;
	static uint8_t checkinSeconds = 240;
	static float LM[2];
	static BYTE count = 0;
	
	if (refresh) {
		count = 0;
		//timeoutActive = false;
		// 
		return 1;
	}

	if (!timeoutActive) {
		if (!count){
			LM[count] = M;
		}
		count++;
		float instaSlope = (M - LM[0]) / (count * API_ALARM_INTERVAL);
		printf("instaSlope: %.5f\r\n",instaSlope);
		printf("pRise: %.5f\r\n",M - LM[0]);
		if (count > SAMPLE_PERIOD) {
			count = 0;
			if (M-LM[0] < threshold) {
				printf("pRise: %.5f\r\n",M - LM[0]);
				// set current time
				//dsRTC.getTime(startTime);
				timeoutActive = true;
				// BYPASS
				return 0;
			}
		}
		// FILL
		return 1;
	} else {
		// use SAMPLE_PERIOD as our timeout period
		printf("timeoutCounter: %d\r\n",count);
		if (count++ >= SAMPLE_PERIOD) {
			timeoutActive = false;
			count = 0;
			// FILL
			return 1;
		}
		// BYPASS
		return 0;
	}
}

float fill_slope_calc(float M,uint8_t cmd) 
/*
	Needs to be reconfigured for CHECKIN tmElements_t
	this would allow exact time elapsed calculation. Right now,
	"count" is based on having a perfect interval of 4 seconds which does
	not happen.
	- approximate 4 minute COMPRESSORE SHUTOFF time, which is not based on 
	any data. Ideally, this TIMEOUT is based on optimum compressor cycling
	for longevity  
	- PSIG/time change needs to incorporate different RESERVOIR volumes.
	0.75/200s is based on 30G tank
*/
{
	#define LM_SIZE 50
	static float LM[LM_SIZE];
	static BYTE index = 0;
	static float logic = 0;
	static BYTE count = 0;
	static float instaSlope;
	static float threshold = 0.75;	// 2lpm = 0.0033 PSIG/s * 240s = 0.79
	static tmElements_t checkin;
	static uint8_t checkinMinutes = 4;
	
	logic = 0;
	switch (cmd){
	case (0):
		if (count == 0) {
			LM[0] = M;
			index++;
			index = index % LM_SIZE;
		}
		instaSlope = (M - LM[index-1]) / (count * API_ALARM_INTERVAL);
		printf("instaSlope: %.5f\r\n",instaSlope);
		count++;
		if (count > LM_SIZE) {
			instaSlope = (M - LM[0]) / (count * API_ALARM_INTERVAL);
			printf("instaSlope: %.5f\r\n",instaSlope);
			count = 0;
			index = 0;
			if (M - LM[0] < threshold) {
				logic = 1;
				//dsRTC.getTime(t);
				//elapsedSecsToday(t);
				
			}
		}
		break;
	case 1:
		// reset
		count = 0;
		index = 0;
		instaSlope = 0;
		break;
	}
	
	return logic;
}

