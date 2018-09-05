/* 
* HW_ZEPHYR.cpp
*
* Created: 3/9/2016 12:35:59 PM
* Author: rcalderon
*/


#include "HW_ZEPHYR.h"
//struct i2c_master_module dev_inst_hw_zephyr;

// default constructor
HW_ZEPHYR::HW_ZEPHYR()
{
	//HW_ZEPHYR(HW_ZEPHYR_SERCOM, HW_ZEPHYR_PINMUX_PAD0, HW_ZEPHYR_PINMUX_PAD1);
	
} //HW_ZEPHYR


int HW_ZEPHYR::init()
{
	/*
	// Set default FS flow
	this->fs_flow = (float)HW_ZEPHYR_FS_10_SLPM;
	
	// set default gas type
	setGasType(AIR);
	
	// Initialize and enable device with config. 
	struct i2c_master_config config;
	
	// Initialize config structure and device instance. 
	i2c_master_get_config_defaults(&config);
	
	// Change buffer timeout to something longer. 
	config.buffer_timeout = 10000;
	
	config.pinmux_pad0 = HW_ZEPHYR_PINMUX_PAD0;
	config.pinmux_pad1 = HW_ZEPHYR_PINMUX_PAD1;
	
	//i2c_master_init(&dev_inst_hw_zephyr, HW_ZEPHYR_SERCOM, &config);
	status_code res = i2c_master_init(&dev_inst_hw_zephyr, HW_ZEPHYR_SERCOM, &config);
	i2c_master_enable(&dev_inst_hw_zephyr);
	*/
	return init(HW_ZEPHYR_SERCOM,HW_ZEPHYR_PINMUX_PAD0,HW_ZEPHYR_PINMUX_PAD1);
	
}

int HW_ZEPHYR::init(Sercom *sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1) {
	// Set default FS flow
	this->fs_flow = (float)HW_ZEPHYR_FS_10_SLPM;
	
	// set default gas type
	setGasType(AIR);
	
	L21_I2C *i2cMaster;
	i2cMaster = L21_I2C::getInstance();
	int res = i2cMaster->init(sercom,pinmux_pad0,pinmux_pad1);
	dev_inst_hw_zephyr = i2cMaster->i2c_master_inst;
	
	return res;
	
}

void HW_ZEPHYR::setFullScaleFlow(float FS) {
	this->fs_flow = FS;
}

void HW_ZEPHYR::setGasType(GAS_TYPES_t gasType)
{
	switch (gasType) {
		case AIR:
			gasConversion = gas_conversion_factor.AIR;
			useLinearFit = false;
			break;
		case OXYGEN:
			gasConversion = gas_conversion_factor.OXYGEN;
			useLinearFit = false;
			break;
		case CONCENTRATOR_90_O2:
			gasConversion = gas_conversion_factor.N_10_90_O2;
			useLinearFit = true;
			break;
		case CONCENTRATOR_92_O2_CAL:
			gasConversion = gas_conversion_factor.AIR;
			useLinearFit = true;
			break;
	}
}

/**
 * \brief Reads the value from the register reg.
 *
 * \param[in] reg_size Register size.
 * \param[out] buffer data buffer
 *
 * \return status code.
 */
uint16_t HW_ZEPHYR::hw_zephyr_read(uint8_t reg_size)
{
	uint8_t buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;

	/* Read data */
    struct i2c_master_packet read_transfer = {
		.address     = HW_ZEPHYR_DEV_ADDR,
		.data_length = reg_size,
		.data        = buffer,
		.ten_bit_address = false,
		.high_speed      = false,
		.hs_master_code  = 0x0,
	};
	
	/* Do the transfer */
	status = i2c_master_read_packet_wait(&dev_inst_hw_zephyr, &read_transfer);

	return (buffer[0] << 8) | buffer[1];
}


float HW_ZEPHYR::readFlow()
{
	float flowApplied;
	static float digitalScale	= 16384.0;
	static float offset			= 0.1;
	static float factor			= 0.8;	
	// get reading
	uint16_t digitalOutputCode = hw_zephyr_read(HW_ZEPHYR_FLOW_REG_SIZE);
	//uint16_t isStatus = digitalOutputCode & 0xC0;
	
	if (isStatus(digitalOutputCode))
	{
		// Don't know what to do yet
		//printf("YAY!");
	}
	
	// 1638 is ZERO, anything lower causes odd negative behavior
	if (digitalOutputCode > 1638)
	{
		flowApplied = this->fs_flow * (((float)(digitalOutputCode) / digitalScale) - offset) / factor;
		
		if (useLinearFit) {
			// linear fit specific to 93% oxygen
			//flowApplied = 1.1377 * flowApplied + 0.129;
			//flowApplied = 1.1485 * flowApplied;
			
			flowApplied = 1.123 * flowApplied - 0.0917;
		}else{
			flowApplied = flowApplied * gasConversion;
		}
	} else {
		flowApplied = 0;
	}
	return flowApplied;
}

void HW_ZEPHYR::POR()
/*
 * Force Power-on Reset
 * allow 20ms restart time
 *
 * after Power on Reset, data is status codes only, flush the codes
 */
{
	uint8_t buffer;
	buffer = HW_ZEPHYR_CMD_POWER_RESET;//reg | reg_type;
	
	/* Internal register pointer in AT30TSE */
    struct i2c_master_packet write_transfer = {
		.address     = HW_ZEPHYR_DEV_ADDR,
		.data_length = 1,
		.data        = &buffer,
		.ten_bit_address = false,
		.high_speed      = false,
		.hs_master_code  = 0x0,
	};
	
	status = i2c_master_write_packet_wait(&dev_inst_hw_zephyr,&write_transfer);
}

uint32_t HW_ZEPHYR::getSerialNumber()
/*
 * return unit serial number
 * Honeywell Zephyr serial number is listed in HEX
 */
{
	uint8_t buffer;
	buffer = HW_ZEPHYR_CMD_SERIAL_NUMBER;
	
	/* Internal register pointer in AT30TSE */
    struct i2c_master_packet write_transfer = {
		.address			= HW_ZEPHYR_DEV_ADDR,
		.data_length		= 1,
		.data				= &buffer,
		.ten_bit_address	= false,
		.high_speed			= false,
		.hs_master_code		= 0x0,
	};
	
	status = i2c_master_write_packet_wait(&dev_inst_hw_zephyr,&write_transfer);
	uint16_t sn[2];
	sn[0] = hw_zephyr_read(2);
	sn[1] = hw_zephyr_read(2);
	this->serialNumber = (sn[0] << 16) | sn[1];
	return this->serialNumber;
}