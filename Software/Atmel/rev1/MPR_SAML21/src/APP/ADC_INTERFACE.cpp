/*
* ADC_INTERFACE.cpp
*
* Created: 3/9/2016 10:37:04 AM
* Author: rcalderon
*/


#include "ADC_INTERFACE.h"

// default constructor
ADC_INTERFACE::ADC_INTERFACE()
{
	//! [setup_config]
	//! [setup_config_defaults]
	adc_get_config_defaults(&config_adc);
	
	#if (SAMC21)
	config_adc.positive_input  = ADC_POSITIVE_INPUT_PIN5;
	#else
	config_adc.positive_input  = ADC_POSITIVE_INPUT_PIN6;
	#endif
} //ADC_INTERFACE

// default constructor
ADC_INTERFACE::ADC_INTERFACE(adc_positive_input pos_pin, adc_negative_input neg_pin)
{
	//! [setup_config]
	//! [setup_config_defaults]
	adc_get_config_defaults(&config_adc);
	
	config_adc.positive_input  = pos_pin;
	config_adc.negative_input  = neg_pin;
	
} //ADC_INTERFACE

// default destructor
ADC_INTERFACE::~ADC_INTERFACE()
{
} //~ADC_INTERFACE



void ADC_INTERFACE::init_enable()
/*
 * Configure first, then call init_enable()
 */
{
	//! [setup_set_config]
	#if (SAMC21)
	adc_init(&adc_instance, ADC1, &config_adc);
	#else
	adc_init(&adc_instance, ADC, &config_adc);
	#endif
	//! [setup_set_config]

	//! [setup_enable]
	adc_enable(&adc_instance);
	//! [setup_enable]
}

//! [setup]
void ADC_INTERFACE::configure_adc(void)
/*
 * initialize default configuration values
 */
{
	//! [setup_config_defaults]

	//! [setup_modify_conf]
	#if (!SAML21) && (!SAML22) && (!SAMC21)
	config_adc.gain_factor     = ADC_GAIN_FACTOR_DIV2;
	#endif
	config_adc.clock_prescaler = ADC_CLOCK_PRESCALER_DIV8;
	config_adc.reference       = ADC_REFERENCE_INTVCC1;

	config_adc.resolution      = ADC_RESOLUTION_12BIT;
	//! [setup_modify_conf]
}

void ADC_INTERFACE::configure_adc_callbacks(adc_callback_t callback)
{
	//! [setup_register_callback]
	adc_register_callback(&adc_instance,
						callback, ADC_CALLBACK_READ_BUFFER);
	
	//! [setup_register_callback]
	//! [setup_enable_callback]
	adc_enable_callback(&adc_instance, ADC_CALLBACK_READ_BUFFER);
	//! [setup_enable_callback]
}

void ADC_INTERFACE::read_asyc(void)
{
	adc_read_buffer_job(&adc_instance, adc_result_buffer, ADC_SAMPLES);
}

void ADC_INTERFACE::setNumberSamples(uint16_t numSamples)
{
	
}

void ADC_INTERFACE::setResolution(adc_resolution adc_res)
{
	config_adc.resolution      = ADC_RESOLUTION_12BIT;
}