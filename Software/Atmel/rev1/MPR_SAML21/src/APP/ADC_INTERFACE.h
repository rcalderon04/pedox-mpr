/* 
* ADC_INTERFACE.h
*
* Created: 3/9/2016 10:37:04 AM
* Author: rcalderon
*/


#ifndef __ADC_INTERFACE_H__
#define __ADC_INTERFACE_H__

// From module: ADC - Analog-to-Digital Converter (Callback APIs)
#include <adc.h>
#include <adc_callback.h>

#define ADC_SAMPLES 128

class ADC_INTERFACE
{
//variables
public:
protected:
private:

//functions
public:
	ADC_INTERFACE();
	~ADC_INTERFACE();
	ADC_INTERFACE(adc_positive_input pos_pin, adc_negative_input neg_pin);
	
	uint16_t adc_result_buffer[ADC_SAMPLES];
	void init_enable(void);
	void configure_adc(void);
	void configure_adc_callbacks(adc_callback_t callback);
	void read_asyc(void);
	void setNumberSamples(uint16_t numSamples);
	void setResolution(adc_resolution adc_res);
	
protected:
private:
	ADC_INTERFACE( const ADC_INTERFACE &c );
	ADC_INTERFACE& operator=( const ADC_INTERFACE &c );
	
	//! [module_inst]
	struct adc_module adc_instance;
	
	//! [setup_config]
	struct adc_config config_adc;

}; //ADC_INTERFACE

#endif //__ADC_INTERFACE_H__
