/* 
* HW_ZEPHYR.h
*
* Created: 3/9/2016 12:35:59 PM
* Author: rcalderon
*/


#ifndef __HW_ZEPHYR_H__
#define __HW_ZEPHYR_H__

#include "L21_I2C.h"
#include <board.h>
#include <compiler.h>
#include <i2c_common.h>
#include <i2c_master.h>

#ifdef EXT1_I2C_MODULE
/* Default Interface configuration for Xplained Pro kit */
#  define HW_ZEPHYR_SERCOM      EXT3_I2C_MODULE
#  define HW_ZEPHYR_PINMUX_PAD0 EXT3_I2C_SERCOM_PINMUX_PAD0
#  define HW_ZEPHYR_PINMUX_PAD1 EXT3_I2C_SERCOM_PINMUX_PAD1
#else
/* Dummy configuration */
#  define HW_ZEPHYR_SERCOM      0
#  define HW_ZEPHYR_PINMUX_PAD0 0
#  define HW_ZEPHYR_PINMUX_PAD1 0
#endif

#define HW_ZEPHYR_DEV_ADDR				0x49

// User Command 
#define HW_ZEPHYR_CMD_SERIAL_NUMBER		0x01
#define HW_ZEPHYR_CMD_POWER_RESET		0x02
#define HW_ZEPHYR_CMD_CHECKSUM			0x03

// Sensor Response
#define HW_ZEPHYR_RSP_POSACK			0xCCA5
#define HW_ZEPHYR_RSP_BADCOMMAND		0xCC99
#define HW_ZEPHYR_RSP_BADPARM			0xCC9A
#define HW_ZEPHYR_RSP_FAILURE			0xCC9B
#define HW_ZEPHYR_RSP_BADCHECKSUM		0xCC90
#define HW_ZEPHYR_RSP_BUSY				0xCCBB

#define HW_ZEPHYR_FLOW_REG_SIZE			2
	
#define HW_ZEPHYR_FS_10_SLPM			10
#define HW_ZEPHYR_FS_15_SLPM			15
#define HW_ZEPHYR_FS_20_SLPM			20
#define HW_ZEPHYR_FS_50_SLPM			50
#define HW_ZEPHYR_FS_100_SLPM			100
#define HW_ZEPHYR_FS_200_SLPM			200
#define HW_ZEPHYR_FS_300_SLPM			300

#define isStatus(x) ((x >> 14) & 0x03)


//
enum GAS_TYPES_t {
	AIR,
	OXYGEN,
	CONCENTRATOR_90_O2,
	CONCENTRATOR_92_O2_CAL
};

class HW_ZEPHYR
{

//functions
public:
	HW_ZEPHYR();
	//~HW_ZEPHYR();
	
	int init(void);
	int init(Sercom *sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1);
	void setGasType(GAS_TYPES_t gasType);
	void setFullScaleFlow(float FS);
	float readFlow(void);
	void POR(void);
	uint32_t getSerialNumber();

	struct i2c_master_config conf;
	struct i2c_master_module dev_inst_hw_zephyr;

//variables
	// full scale flow rate
	float fs_flow;
		
	// I2C serial com
	Sercom sercom;
	
	status_code status;
	
protected:
private:
	
	uint16_t hw_zephyr_read(uint8_t reg_size);
	uint32_t serialNumber;
	float gasConversion;
	bool useLinearFit = true;
	
	struct GAS_CONVERSION {
		float AIR			= 1;	// default calibration gas
		float OXYGEN		= 0.91;	// 9% difference
		float N_10_90_O2	= 1.15518;//1.0589;//1.07;//0.93;	
	}gas_conversion_factor;
	
}; //HW_ZEPHYR

#endif //__HW_ZEPHYR_H__
