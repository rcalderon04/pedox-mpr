/* 
* L21_ADC.cpp
*
* Created: 6/2/2016 5:15:29 PM
* Author: rcalderon
*/


#include "L21_ADC.h"
#include <math.h>

volatile bool L21_ADC::adc_read_done = false;
//void L21_ADC::callback(struct adc_module *const module);

const L21_ADC::adc_t L21_ADC::Adcs[NUM_ADC] = {
	{ADC_POSITIVE_INPUT_PIN0},
	{ADC_POSITIVE_INPUT_PIN1},
	{ADC_POSITIVE_INPUT_PIN2},
	{ADC_POSITIVE_INPUT_PIN3},
	{ADC_POSITIVE_INPUT_PIN4},
	{ADC_POSITIVE_INPUT_PIN5},
	{ADC_POSITIVE_INPUT_PIN6},
	{ADC_POSITIVE_INPUT_PIN7},
	{ADC_POSITIVE_INPUT_PIN8},
	{ADC_POSITIVE_INPUT_PIN9},
	{ADC_POSITIVE_INPUT_PIN10},
	{ADC_POSITIVE_INPUT_PIN11},
	{ADC_POSITIVE_INPUT_PIN12},
	{ADC_POSITIVE_INPUT_PIN13},		
	{ADC_POSITIVE_INPUT_PIN14},	
	{ADC_POSITIVE_INPUT_PIN15},	
	{ADC_POSITIVE_INPUT_PIN16},	
	{ADC_POSITIVE_INPUT_PIN17},	
	{ADC_POSITIVE_INPUT_PIN18},	
	{ADC_POSITIVE_INPUT_PIN19},	
	{ADC_POSITIVE_INPUT_BANDGAP},	
};

void (*L21_ADC::callbacks[NUM_ADC])() = {};


L21_ADC::L21_ADC(unsigned short _adc) : adc(_adc){
	/*
		The constructor of the class 
	*/
	// prefil configuration defaults
	adc_get_config_defaults(&config_adc);
	config_adc.positive_input = Adcs[adc].positive_input;
}

int L21_ADC::init(int r) {
	//status_code res = adc_init(&adc_instance, ADC, &config_adc);
	//adc_enable(&adc_instance);
}

int L21_ADC::init() {
	ADC_INSTANCE* adcMaster;
	adcMaster = ADC_INSTANCE::getInstance();
	adc_instance = adcMaster->adc_instance;
	status_code res = adc_init(&adc_instance,ADC,&config_adc);
	if (res == STATUS_ERR_DENIED) {
		adc_disable(&adc_instance);
		status_code res = adc_init(&adc_instance,ADC,&config_adc);
	}
	adc_enable(&adc_instance);
	
	// do more configuration if necessary
	return res;
}

// reconfiguration, requires DISABLING previous ADC configuration
int L21_ADC::configure_adc() {
	adc_disable(&this->adc_instance);
	return init();
}

void L21_ADC::set_positive_pin(uint8_t ch) 
/*
	ch: index of ADC enumeration, above
*/
{
	adc_set_positive_input(&this->adc_instance,Adcs[ch].positive_input);
}

void L21_ADC::set_positive_pin(adc_positive_input positiveInput) 
/*
	positiveInput: adc_feature - adc_positive_input enumeration from ASF
*/
{
	adc_set_positive_input(&this->adc_instance,positiveInput);
	
	//Adc *const adc_module = this->adc_instance.hw;
	//adc_module-->SAMPCTRL.reg = 0x13;
}

void L21_ADC::adc_complete_callback(struct adc_module *const module)
{
	adc_read_done = true;
	
}

void L21_ADC::callback(struct adc_module *const module) {
	L21_ADC::adc_read_done = true;
	//L21_ADC * self = static_cast<L21_ADC*>(this_pointer);
}

void L21_ADC::configure_adc_callbacks(void)
{
	//! [setup_register_callback]
	adc_register_callback(&this->adc_instance,
		&L21_ADC::callback, ADC_CALLBACK_READ_BUFFER);
	//! [setup_register_callback]
	//! [setup_enable_callback]
	adc_enable_callback(&this->adc_instance, ADC_CALLBACK_READ_BUFFER);
	//! [setup_enable_callback]
}

void L21_ADC::configure_adc_callbacks(adc_callback_t callback)
{
	//! [setup_register_callback]
	adc_register_callback(&this->adc_instance,
		callback, ADC_CALLBACK_READ_BUFFER);
	//! [setup_register_callback]
	//! [setup_enable_callback]
	adc_enable_callback(&this->adc_instance, ADC_CALLBACK_READ_BUFFER);
	//! [setup_enable_callback]
}

void L21_ADC::setResolution(uint8_t res) {
	switch (res) {
		case (8):
			this->setResolution(ADC_RESOLUTION_8BIT);
			this->adc_conv.resolution = 8;
		break;
		case (10):
			this->setResolution(ADC_RESOLUTION_10BIT);
			this->adc_conv.resolution = 10;
		break;
		case (12):
			this->setResolution(ADC_RESOLUTION_12BIT);
			this->adc_conv.resolution = 12;
		break;
	}
}

void L21_ADC::setResolution(adc_resolution adc_res){
	config_adc.resolution      = adc_res;
}

// Set negative input pin, 
// the default is INTERNAL GND
void L21_ADC::setNegInput(adc_negative_input adc_neg_input) {
	config_adc.negative_input = adc_neg_input;
}



void L21_ADC::setAdcRef(adc_reference ref) {
	config_adc.reference = ref;
}

void L21_ADC::setOffsetCorrection(int16_t offset){
	config_adc.correction.correction_enable = true;
	config_adc.correction.offset_correction = offset;
	config_adc.correction.gain_correction = 0b100000000000;
}

void L21_ADC::setAverging(uint8_t accum) {
	// Accumulation is only used in CUSTOM resolution setting
	this->setResolution(ADC_RESOLUTION_CUSTOM);
	
	switch (accum) {
		case (1):
		config_adc.accumulate_samples = ADC_ACCUMULATE_DISABLE;
		config_adc.divide_result = ADC_DIVIDE_RESULT_DISABLE;
		break;
		case (2):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_2;
		config_adc.divide_result = ADC_DIVIDE_RESULT_2;
		break;
		case (4):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_4;
		config_adc.divide_result = ADC_DIVIDE_RESULT_4;
		break;
		case (8):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_8;
		config_adc.divide_result = ADC_DIVIDE_RESULT_8;
		break;
		case (16):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_16;
		config_adc.divide_result = ADC_DIVIDE_RESULT_16;
		break;
		case (32):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_32;
		config_adc.divide_result = ADC_DIVIDE_RESULT_32;
		break;
		case (64):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_64;
		config_adc.divide_result = ADC_DIVIDE_RESULT_64;
		break;
		case (128):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_128;
		config_adc.divide_result = ADC_DIVIDE_RESULT_128;
		break;
		case (256):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_256;
		config_adc.divide_result = ADC_DIVIDE_RESULT_16;
		break;
		case (512):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_512;
		config_adc.divide_result = ADC_DIVIDE_RESULT_16;
		break;
		case (1024):
		config_adc.accumulate_samples = ADC_ACCUMULATE_SAMPLES_1024;
		config_adc.divide_result = ADC_DIVIDE_RESULT_16;
		break;
	}
}

float L21_ADC::getAdcBitValue() 
/*
	returns FLOAT due to averaging over adcNumSamples
*/
{
	float sum = 0;
	float res = 0;
	for (int i = 0; i < adcNumSamples; i++) {
		sum += adc_result_buffer[i];
	}
	res = sum / (float)adcNumSamples;
	
	return res;
}

float L21_ADC::getValue() 
/*
	RETURN: (float) - average value of result buffer
*/
{
	float res = getAdcBitValue();
	
	// convert to voltage
	// bit reading / total bits * reference
	return (res / pow(2,adc_conv.resolution)) * adc_conv.reference;
}

void L21_ADC::getValueArray(float * valueHolder) {
	for (int i = 0; i < adcNumSamples; i++) {
		valueHolder[i] = ((float)adc_result_buffer[i] / pow(2,adc_conv.resolution)) * adc_conv.reference;
	}
}


void L21_ADC::setAsDifferential(adc_negative_input neg_pin) {
	config_adc.differential_mode = true;
	config_adc.negative_input = neg_pin;
}

void L21_ADC::read_asyc(void)
{
	L21_ADC::adc_read_done = false;
	if (this->adcNumSamples > ADC_SAMPLES_MAX) {
		this->adcNumSamples = ADC_SAMPLES_MAX;
	}
	adc_read_buffer_job(&this->adc_instance, adc_result_buffer, adcNumSamples);
}

void L21_ADC::read_asyc(uint16_t adcSamples)
{
	L21_ADC::adc_read_done = false;
	memset(adc_result_buffer,0, sizeof(adc_result_buffer));
	
	if (adcSamples > ADC_SAMPLES_MAX) {
		this->adcNumSamples = ADC_SAMPLES_MAX;
	} else {
		this->adcNumSamples = adcSamples;
	}
	
	adc_read_buffer_job(&this->adc_instance, adc_result_buffer, adcNumSamples);
}