/*
*
* Created: 2/25/2016 4:29:08 PM
* Author : rcalderon
*/


//#include "sam.h"
#include <asf.h>

#include "conf_example.h"
#include "API.h"
#include "SD_DATA_LOGGER.h"
#include "conf_hw_pressure.h"
#include "HW_ZEPHYR.h"
#include "DS323RTC.h"
#include "display.h"

//#include "COMM.h"

#include <string.h>

#define STRING_HEADER "*******\r\n\r\n MAIN.cpp compile time: "__DATE__"___"__TIME__"\r\n"


//SD_DATA_LOGGER logger = SD_DATA_LOGGER();
extern SD_DATA_LOGGER logger;
extern DS3232RTC dsRTC;
extern SHT31 sht;
extern EXT_COMM particle;


EEPROM_INTERFACE config_eeprom = EEPROM_INTERFACE();

//! Structure for UART module connected to EDBG (used for unit test output)
struct usart_module cdc_uart_module;
/**
* \brief Initialize the USART for output
*
* Initializes the SERCOM USART used for sending the output to the
* computer via the EDBG CDC gateway.
*/

static void cdc_uart_init(void)
{
struct usart_config usart_conf;

	/* Configure USART for unit test output */
	usart_get_config_defaults(&usart_conf);
	usart_conf.mux_setting = CONF_STDIO_MUX_SETTING;
	usart_conf.pinmux_pad0 = CONF_STDIO_PINMUX_PAD0;
	usart_conf.pinmux_pad1 = CONF_STDIO_PINMUX_PAD1;
	usart_conf.pinmux_pad2 = CONF_STDIO_PINMUX_PAD2;
	usart_conf.pinmux_pad3 = CONF_STDIO_PINMUX_PAD3;
	usart_conf.baudrate    = CONF_STDIO_BAUDRATE;

	stdio_serial_init(&cdc_uart_module, CONF_STDIO_USART, &usart_conf);
	usart_enable(&cdc_uart_module);
}

volatile bool adc_read_done = false;


void adc_ext_cb(struct adc_module *const module){
	adc_read_done = true;
}

void ds_ext_callback()
{
	tmElements_t t;
	dsRTC.getTime(t);
	printf("\n%d/%d/%u %d:%d:%d\r\n",t.Month,t.Day,tmYearToCalendar(t.Year),t.Hour,t.Minute,t.Second);
	dsRTC.clearAlarm(ALARM_1);
	BYTE s = (t.Second + 5) % 60;
	dsRTC.setAlarm(ALM1_MATCH_SECONDS,s,0,0,0);
}

struct tcc_module tcc_inst;
#define CONF_PWM_MODULE					TCC0
#define CONF_PWM_CHANNEL				0
#define CONF_PWM_OUTPUT					0
#define CONF_PWM_OUT_PIN				PIN_PB10F_TCC0_WO4
#define CONF_PWM_OUT_MUX				MUX_PB10F_TCC0_WO4

static void configure_tcc(void)
{
	struct tcc_config config_tcc;
	#ifdef PEDOX_V1_SETUP
	tcc_get_config_defaults(&config_tcc, CONF_PWM_MODULE);
	config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
	config_tcc.counter.period = 0xFFFF;
	config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
	config_tcc.compare.match[CONF_PWM_CHANNEL] = (0xFFFF/2);
	config_tcc.counter.oneshot = false;
	config_tcc.compare.wave_polarity[CONF_PWM_CHANNEL] = TCC_WAVE_POLARITY_1;
	config_tcc.pins.enable_wave_out_pin[CONF_PWM_OUTPUT] = true;
	config_tcc.pins.wave_out_pin[CONF_PWM_OUTPUT]        = CONF_PWM_OUT_PIN;
	config_tcc.pins.wave_out_pin_mux[CONF_PWM_OUTPUT]    = CONF_PWM_OUT_MUX;
	tcc_init(&tcc_inst, CONF_PWM_MODULE, &config_tcc);
	tcc_enable(&tcc_inst);
	#endif
	
	#ifdef PEDOX_1A_PINOUT
	// CONFIG BUZZER control
	tcc_get_config_defaults(&config_tcc, TCC2);
	config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
	config_tcc.counter.period = 0xFFFF;
	config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
	
	config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 2);	// ALWAYS HIGH (0x0000)
	config_tcc.counter.oneshot = false;
	config_tcc.compare.wave_polarity[CONF_PWM_CHANNEL_0] = TCC_WAVE_POLARITY_0; // invert waveform, active HIGH TCC_WAVE_POLARITY_1
	config_tcc.pins.enable_wave_out_pin[CONF_PWM_OUTPUT] = true;
	config_tcc.pins.wave_out_pin[CONF_PWM_OUTPUT]        = BUZZER_CTRL_PIN;//CONF_PWM_OUT_PIN;//PIN_PA12F_TCC0_WO6;//BUZZER_CTRL_PIN;
	config_tcc.pins.wave_out_pin_mux[CONF_PWM_OUTPUT]    = CONF_BUZZ_OUT_MUX;//CONF_PWM_OUT_MUX;//MUX_PA12F_TCC0_WO6;//CONF_BUZZ_OUT_MUX;
	status_code res = tcc_init(&tcc_inst, TCC2, &config_tcc);
	tcc_enable(&tcc_inst);
	#endif
	
	#ifdef PEDOX_V2_SETUP
	// CONFIG BUZZER control
	tcc_get_config_defaults(&config_tcc, TCC2);
	config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
	config_tcc.counter.period = 0xFFFF;
	config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
	
	config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 2);	// ALWAYS HIGH (0x0000)
	config_tcc.counter.oneshot = false;
	config_tcc.compare.wave_polarity[CONF_PWM_CHANNEL_0] = TCC_WAVE_POLARITY_0; // invert waveform, active HIGH TCC_WAVE_POLARITY_1
	config_tcc.pins.enable_wave_out_pin[CONF_PWM_OUTPUT] = true;
	config_tcc.pins.wave_out_pin[CONF_PWM_OUTPUT]        = BUZZER_CTRL_PIN;//CONF_PWM_OUT_PIN;//PIN_PA12F_TCC0_WO6;//BUZZER_CTRL_PIN;
	config_tcc.pins.wave_out_pin_mux[CONF_PWM_OUTPUT]    = CONF_BUZZ_OUT_MUX;//CONF_PWM_OUT_MUX;//MUX_PA12F_TCC0_WO6;//CONF_BUZZ_OUT_MUX;
	status_code res = tcc_init(&tcc_inst, TCC2, &config_tcc);
	tcc_enable(&tcc_inst);
	#endif
	
	#ifdef PEDOX_V4_SETUP
	// CONFIG BUZZER control
	tcc_get_config_defaults(&config_tcc, TCC2);
	config_tcc.counter.clock_prescaler = TCC_CLOCK_PRESCALER_DIV256;
	config_tcc.counter.period = 0xFFFF;
	config_tcc.compare.wave_generation = TCC_WAVE_GENERATION_SINGLE_SLOPE_PWM;
	
	config_tcc.compare.match[CONF_PWM_CHANNEL_0] = (0xFFFF / 2);	// ALWAYS HIGH (0x0000)
	config_tcc.counter.oneshot = false;
	config_tcc.compare.wave_polarity[CONF_PWM_CHANNEL_0] = TCC_WAVE_POLARITY_0; // invert waveform, active HIGH TCC_WAVE_POLARITY_1
	config_tcc.pins.enable_wave_out_pin[CONF_PWM_OUTPUT] = true;
	config_tcc.pins.wave_out_pin[CONF_PWM_OUTPUT]        = BUZZER_CTRL_PIN;//CONF_PWM_OUT_PIN;//PIN_PA12F_TCC0_WO6;//BUZZER_CTRL_PIN;
	config_tcc.pins.wave_out_pin_mux[CONF_PWM_OUTPUT]    = CONF_BUZZ_OUT_MUX;//CONF_PWM_OUT_MUX;//MUX_PA12F_TCC0_WO6;//CONF_BUZZ_OUT_MUX;
	status_code res = tcc_init(&tcc_inst, TCC2, &config_tcc);
	tcc_enable(&tcc_inst);
	#endif
}

void configure_tc() {
	struct tc_config config_tc;
	struct tc_module tc_instance;
	tc_get_config_defaults(&config_tc);
	config_tc.counter_size    = TC_COUNTER_SIZE_16BIT;
	config_tc.clock_prescaler = TC_CLOCK_PRESCALER_DIV256;
	config_tc.wave_generation = TC_WAVE_GENERATION_NORMAL_PWM;
	config_tc.pwm_channel[0].pin_out = PIN_PB12E_TC0_WO0 ;
	config_tc.pwm_channel[0].pin_mux = MUX_PB12E_TC0_WO0;
	config_tc.counter_16_bit.compare_capture_channel[0] = 0xFFFF /2;

	config_tc.pwm_channel[0].enabled = true;
	tc_init(&tc_instance,TC0,&config_tc);
	tc_enable(&tc_instance);
}

void test_units() {
	
	L21_ADC adc = L21_ADC(15);
	char test_file_name[] = "0:sd_mmc_test.txt";
	Ctrl_status status;
	FRESULT res;
	FRESULT fr;
	int result;
	FATFS fs;
	FIL file_object;
	FIL fil;
	char line[82];
	uint32_t sn;
	float pressure;
	float temperature;
	float humidity;
	float config_data;
	uint8_t page_data[EEPROM_PAGE_SIZE];
	enum status_code error_code;
	int temp;
	tmElements_t t;
	
	goto main_test_tcc;
	
main_cdc_test:

	particle.begin(PARTICLE_USART,PARTICLE_MUX_SETTING,\
		PARTICLE_PINMUX_PAD0,PARTICLE_PINMUX_PAD1,PARTICLE_BAUDRATE); 
	
	particle.configure_usart_callbacks(usart_write_callback,usart_read_callback);
	usart_asyc_read(&particle);
	
	cdc_uart.begin(CONF_STDIO_USART, CONF_STDIO_MUX_SETTING,CONF_STDIO_PINMUX_PAD0,CONF_STDIO_PINMUX_PAD1,CONF_STDIO_BAUDRATE, true);
	
	cdc_uart.configure_usart_callbacks(usart_write_callback, usart_read_callback);
	//cdc_uart.configure_usart_callbacks(usart_write_callback, usart_read_callback);
	//usart_asyc_read(&cdc_uart);
	
	printf("%s %s\r\n",__DATE__,__TIME__);
	
	while (1) {
		//usart_asyc_read(&cdc_uart);
		usart_asyc_read(&particle);
	}
	
	goto main_end_of_test;

main_tc_test:
	configure_tc;
	
	goto main_end_of_test;
main_eeprom_test:

		config_eeprom.init();
		
		config_eeprom.write_lpr_res_size(43.2);

		config_eeprom.read_lpr_res_size(config_data);
		
		printf("\r\n%.2f\r\n",config_data);
		
		
	goto main_end_of_test;

main_test_tcc:

	configure_tcc();
	
	goto main_end_of_test;
main_test_config_read:
	logger.begin();
	logger.displayCardInfo();
	char buf[50];
	parseConfigFile("CONFIG.txt","lpr_res_size_l",buf);
	puts("lpr_res_size_l returns: ");
	puts(buf);
	goto main_end_of_test;
main_test_adc:
	
	adc.setAdcRef(ADC_REFERENCE_INTVCC2);
	adc.adc_conv.reference = 3.3;
	adc.setResolution(12);
	adc.setOffsetCorrection(0x8FF);
	
	//adc15.setOffsetCorrection(0b1111);
	adc.adcNumSamples = 500;
	//adc13.setAsDifferential(ADC_NEGATIVE_INPUT_PIN1);
	//adc1.setAverging(16);
	adc.init();
	//adc1.configure_adc_callbacks(adc_ext_cb);
	adc.configure_adc_callbacks();
	/*
	adc8.setAdcRef(ADC_REFERENCE_INTVCC2);
	adc8.setResolution(12);
	//adc15.setOffsetCorrection(0b1111);
	adc8.adcNumSamples = 500;
	//adc13.setAsDifferential(ADC_NEGATIVE_INPUT_PIN1);
	//adc1.setAverging(16);
	adc8.init();
	adc8.configure_adc_callbacks(adc_ext_cb);
	*/
	//adc1.configure_adc_callbacks(adc_ext_cb);
	//adc8.configure_adc_callbacks();
	while(1) {
		
		
		adc.read_asyc();
		
		//adc_read_buffer_job(&adc_instance, adc_result_buffer, ADC_SAMPLES);
		while (L21_ADC::adc_read_done == false) {
			// Wait for asynchronous ADC read to complete
			//puts("waiting\r\n");
		}
		printf("15: %.5f\t\t",adc.getValue());
		adc_read_done = false;
		adc.set_positive_pin(P0_ADC_CH);
		
		
		adc.read_asyc();
	
		while (L21_ADC::adc_read_done == false) {
			// Wait for asynchronous ADC read to complete
			//puts("waiting\r\n");
		}
		
//		adc_read_done = false;
		//printf("%d\r\n",adc_result_buffer[0]);
		//printf("%d\r\n",adc19.adc_result_buffer[0]);
		
		printf("9: %.5f\r\n",adc.getValue());
		adc.set_positive_pin(O2_ADC_CH);
		delay_ms(100);
	}
	
	
	goto main_end_of_test;
main_test_serial_particle:

	particle.begin(PARTICLE_USART,PARTICLE_MUX_SETTING,\
		PARTICLE_PINMUX_PAD0,PARTICLE_PINMUX_PAD1,PARTICLE_BAUDRATE);
	
	strcpy(line,"HELLO WORLD!\r\n");
	while(1) {
		particle.write(line);
		delay_ms(500);
	}
	goto main_end_of_test;
	
main_test_ds232rtc:
	
	dsRTC.init();
	temp = dsRTC.temperature();
	dsRTC.squareWave(SQWAVE_NONE);
	//dsRTC.setTime(__DATE__,__TIME__);
	
	dsRTC.setInterruptPin(DS3232_INTERRUPT_PIN,DS3232_PINMUX,DS3232_INTERRUPT);
	dsRTC.alarmInterrupt(ALARM_1,true);
	dsRTC.attachInterruptCallback(ds_ext_callback);
	dsRTC.clearAlarm(ALARM_1);
	dsRTC.getTime(t);
	
	//printf("%s,%s,%s\r\n",t.Hour,t.Minute,t.Second);
	t.Second = (t.Second + 5) %60;
	dsRTC.setAlarm(ALM1_MATCH_SECONDS,t);
	//dsRTC.setAlarm(ALM1_MATCH_SECONDS,(t.Second + 5) %60,0,0,0);
	
	while (1){
		//bool alarmed = dsRTC.alarm(ALARM_1);
		//dsRTC.getTime(t);
		//printf("\n%d/%d/%u %d:%d:%d\r\n",t.Month,t.Day,tmYearToCalendar(t.Year),t.Hour,t.Minute,t.Second);
	}
main_test_gpio:

/* Get default config for pin */
	struct port_config pin_conf;
	port_get_config_defaults(&pin_conf);

	/* Edit config to set the pin as output */
	pin_conf.direction = PORT_PIN_DIR_OUTPUT;

	/* Set config on Slave Select pin */
	port_pin_set_config(PIN_PB12,&pin_conf);
	port_pin_set_output_level(PIN_PB12, false);
	//port_pin_set_config(HW_SPI_CS, &pin_conf);
	//port_pin_set_output_level(HW_SPI_CS, true);
	
	while(1){
		port_pin_toggle_output_level(PIN_PB12);
		delay_ms(400);
		//port_pin_set_output_level(HW_SPI_CS, true);
	}
main_test_display:

// start DISPLAY
display_init();

goto main_end_of_test;
	
main_test_zephyr:
	flowMeter.init();
	// delay after POR
	delay_ms(500);
	// junk reads
	flowMeter.readFlow();
	flowMeter.readFlow();
	flowMeter.POR();
	delay_ms(30);
	flowMeter.readFlow();
	flowMeter.readFlow();
	delay_ms(30);
	//sn = flowMeter.getSerialNumber();
	while (1){
		uint16_t massFlow = flowMeter.readFlow();
		printf("%f\r\n",massFlow);
		delay_ms(500);
	}
	
/*
main_test_i2c:
	delay_init();
	at30tse_init();
	double tempReading;
	while (1){
		tempReading = at30tse_read_temperature();
		printf("%f\n",tempReading);
		delay_ms(500);
	}
*/
main_app_test:
	//logger.begin();
	init_app();	
	goto main_end_of_test;
main_sht31_test:
	sht.begin(0x44);
	
	while (1){
		temperature = sht.readTemperature();
		humidity = sht.readHumidity();
		printf("Temp: %.2f\r\nHumidity: %.2f\r\n\n",temperature,humidity);
		delay_ms(500);
	}
	goto main_end_of_test;
main_sd_test:
	logger.begin();
	logger.displayCardInfo();
	logger.exists("sd_mmc_test.txt");
	
	while (1)
	{
		logger.write("test.txt","test");
		delay_ms(5);
	}
	logger.unmount();
	//logger.copy("sd_mmc_test.txt","cpy_sd.txt");
	//logger.read("cpy_sd.txt");
	
	//logger.mkdir("dir1/subdir");
	//logger.exists("dir1/subdir");
	goto main_end_of_test;
	
main_example:
	/* Initialize SD MMC stack */
	sd_mmc_init();

	printf("\x0C\n\r-- SD/MMC Card Example on FatFs --\n\r");
	printf("-- Compiled: %s %s --\n\r", __DATE__, __TIME__);
		printf("Please plug an SD/MMC card in slot.\n\r");

		/* Wait card present and ready */
		do {
			status = sd_mmc_test_unit_ready(0);
			if (CTRL_FAIL == status) {
				printf("Card install FAIL\n\r");
				printf("Please unplug and re-plug the card.\n\r");
				while (CTRL_NO_PRESENT != sd_mmc_check(0)) {
				}
			}
		} while (CTRL_GOOD != status);

		printf("Mount disk (f_mount)...\r\n");
		memset(&fs, 0, sizeof(FATFS));
		res = f_mount(LUN_ID_SD_MMC_0_MEM, &fs);
		if (FR_INVALID_DRIVE == res) {
			printf("[FAIL] res %d\r\n", res);
			goto main_end_of_test;
		}
		printf("[OK]\r\n");

		printf("Create a file (f_open)...\r\n");
		test_file_name[0] = LUN_ID_SD_MMC_0_MEM + '0';
		res = f_open(&file_object,
		(char const *)test_file_name,
		FA_CREATE_ALWAYS | FA_WRITE);
		if (res != FR_OK) {
			printf("[FAIL] res %d\r\n", res);
			goto main_end_of_test;
		}
		printf("[OK]\r\n");

		printf("Write to test file (f_puts)...\r\n");
		if (0 == f_puts("Test SD/MMC stack\n", &file_object)) {
			f_close(&file_object);
			printf("[FAIL]\r\n");
			goto main_end_of_test;
		}
		printf("[OK]\r\n");
		f_close(&file_object);
		printf("Test is successful.\n\r");
		
main_end_of_test:
	printf("END OF TEST\r\n");
	/* Replace with your application code */
	while (1)
	{
	}
}


int main(void)
{
	/* Initialize the SAM system */
	//SystemInit();
	
	system_init();
	delay_init();
	//cdc_uart_init();
	
	
	irq_initialize_vectors();
	
	system_interrupt_enable_global();

	cdc_uart.begin(CONF_STDIO_USART, CONF_STDIO_MUX_SETTING,CONF_STDIO_PINMUX_PAD0,CONF_STDIO_PINMUX_PAD1,CONF_STDIO_BAUDRATE, true);

	cdc_uart.configure_usart_callbacks(usart_write_callback, usart_read_callback);
	
	puts(STRING_HEADER);
	
	init_app();	
	
	//test_units();
	

}
