/* 
* L21_I2C.cpp
*
* Created: 5/31/2016 6:49:24 PM
* Author: rcalderon
*/


#include "L21_I2C.h"

/*
// default constructor
L21_I2C::L21_I2C()
{
} //L21_I2C
*/
int L21_I2C::init(){
	return init(L21_I2C_SERCOM,L21_I2C_SERCOM_PINMUX_PAD0,L21_I2C_SERCOM_PINMUX_PAD1);
}

int L21_I2C::init(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1){
	/* Initialize and enable device with config. */
	struct i2c_master_config config;
	
	/* Initialize config structure and device instance. */
	i2c_master_get_config_defaults(&config);
	
	/* Change buffer timeout to something longer. */
	config.buffer_timeout = 10000;
	
	config.pinmux_pad0 = pinmux_pad0;
	config.pinmux_pad1 = pinmux_pad1;
	
	// TODO: check RES is OK when multiple devices are connected to same I2C bus
	// I've had problems with ASF not initializing SPI bus with multiple slaves
	
	status_code res = i2c_master_init(&i2c_master_inst, sercom, &config);
	if (res != STATUS_ERR_DENIED) {
		i2c_master_enable(&i2c_master_inst);
	}else {
		// nothing to do
	}
	return (int)res;
}