/* 
* ADC_INSTANCE.h
*
* Created: 6/3/2016 9:36:41 AM
* Author: rcalderon
*/


#ifndef __ADC_INSTANCE_H__
#define __ADC_INSTANCE_H__


#include <board.h>
#include <compiler.h>
// From module: ADC - Analog-to-Digital Converter (Callback APIs)
#include <adc.h>
#include <adc_callback.h>

class ADC_INSTANCE
{

//functions
public:
	static ADC_INSTANCE* getInstance()
	{
		static ADC_INSTANCE    instance; // Guaranteed to be destroyed.
		// Instantiated on first use.
		return &instance;
	}
	
	struct adc_module adc_instance;	// ADC system instance
	
protected:
private:
	ADC_INSTANCE() {};
	ADC_INSTANCE(ADC_INSTANCE const&);				// Don't Implement
	void operator=(ADC_INSTANCE const&);			// Don't implement

}; //ADC_INSTANCE

#endif //__ADC_INSTANCE_H__
