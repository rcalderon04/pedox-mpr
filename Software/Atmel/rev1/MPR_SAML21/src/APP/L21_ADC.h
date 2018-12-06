/* 
* L21_ADC.h
*
* Created: 6/2/2016 5:15:30 PM
* Author: rcalderon
*/


#ifndef __L21_ADC_H__
#define __L21_ADC_H__

#include "ADC_INSTANCE.h"
#include "string.h"

// From module: ADC - Analog-to-Digital Converter (Callback APIs)
#include <adc.h>
#include <adc_callback.h>

#define NUM_ADC  21
#define ADC_SAMPLES_MAX 500


class L21_ADC
{
	protected:
	
	// Represents the adc id (index for the array of Adc structs)
	const unsigned short adc;
	
	static void (*callbacks[NUM_ADC])();
	
	struct adc_t
	{
		adc_positive_input positive_input;
		//adc_resolution resolution;
		//adc_reference reference;
	};
	
	// Store timer configuration (static, as it's fixed for every object)
	static const adc_t Adcs[NUM_ADC];
	

	//functions
	public:
	/*
	static L21_ADC* getInstance()
	{
	static L21_ADC    instance; // Guaranteed to be destroyed.
	// Instantiated on first use.
	return &instance;
	}
	*/
		
	L21_ADC(unsigned short _adc);
	
	int init();
	int init(int r);
	int configure_adc();
	void set_positive_pin(uint8_t ch);
	void set_positive_pin(adc_positive_input positiveInput);
	void setAsDifferential(adc_negative_input neg_pin);
	void setResolution(uint8_t res);
	void setResolution(adc_resolution adc_res);
	void setNegInput(adc_negative_input adc_neg_input);
	void setAdcRef(adc_reference ref);
	void setAverging(uint8_t accum);
	void setOffsetCorrection(int16_t offset);
	void read_asyc(void);
	void read_asyc(uint16_t adcSamples);
	void getValueArray(float * valueHolder);
	
	float getAdcBitValue();
	float getValue();
	
	void configure_adc_callbacks(void);
	void configure_adc_callbacks(adc_callback_t callback);
	void adc_complete_callback(struct adc_module *const module);
	
	
	uint16_t adcNumSamples = ADC_SAMPLES_MAX;
	
	//! [module_inst]
	struct adc_module adc_instance;	// ADC system instance
	struct adc_config config_adc;	// IO configuration
	
	uint16_t adc_result_buffer[ADC_SAMPLES_MAX];
	
	static volatile bool adc_read_done;
	static void callback(struct adc_module *const module);
	
	struct adc_conv_t {
		float resolution	= 12;
		float reference		= 1;
	}adc_conv;
	
	private:
	//L21_ADC() {};
	//int configure_adc(void);
	//L21_ADC( const L21_ADC &c );
	//L21_ADC& operator=( const L21_ADC &c );

}; //L21_ADC

#endif //__L21_ADC_H__
