/* 
* L21_I2C.h
*
* Created: 5/31/2016 6:49:24 PM
* Author: rcalderon
*/


#ifndef __L21_I2C_H__
#define __L21_I2C_H__

#include <board.h>
#include <compiler.h>
#include <i2c_common.h>
#include <i2c_master.h>


#define L21_I2C_SERCOM					SERCOM2
#define	L21_I2C_SERCOM_PINMUX_PAD0		PINMUX_PA08D_SERCOM2_PAD0
#define L21_I2C_SERCOM_PINMUX_PAD1		PINMUX_PA09D_SERCOM2_PAD1

/*
	SINGLETON INSTANCE
	use:
	L21_I2C *i2cMaster;
	i2cMaster = L21_I2C::getInstance();
	int res = i2cMaster->init();
	
	// copy i2c_master_inst into external SERCOM structure for use 
*/

class L21_I2C
{

public:
	static L21_I2C* getInstance()
	{
		static L21_I2C    instance; // Guaranteed to be destroyed.
		// Instantiated on first use.
		return &instance;
	}
	
	//L21_I2C(L21_I2C const&)					= delete;
	//void operator=(L21_I2C const&)			= delete;
	struct i2c_master_config i2c_conf;
	struct i2c_master_module i2c_master_inst;
	int init();
	int init(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1);

private:
	L21_I2C() {};
	L21_I2C(L21_I2C const&);				// Don't Implement
	void operator=(L21_I2C const&);			// Don't implement

}; //L21_I2C

#endif //__L21_I2C_H__
