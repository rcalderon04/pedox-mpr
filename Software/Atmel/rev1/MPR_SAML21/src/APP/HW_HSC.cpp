/* 
* HW_HSC.cpp
*
* Created: 3/10/2016 12:51:52 PM
* Author: rcalderon
*/


#include "HW_HSC.h"

// default constructor
HW_HSC::HW_HSC()
{
} //HW_HSC

// default destructor
HW_HSC::~HW_HSC()
{
} //~HW_HSC

void HW_HSC::init()
{
	
	// SPI master instance
	//struct spi_module dev_inst_hw_hsc;
	
	// SPI slave instance
	//struct spi_slave_inst dev_slave_inst_hw_hsc;
	
	//  Create configuration struct.
	struct spi_config conf;
	
	// Get master configuration default
	spi_get_config_defaults(&conf);
	
	// initialize configuration to BOARD SETUP
	conf.transfer_mode		= SPI_TRANSFER_MODE_3;
	conf.mux_setting		= HW_SPI_PINMUX_SETTING;
	conf.pinmux_pad0		= HW_SPI_PINMUX_PAD0;
	conf.pinmux_pad1		= HW_SPI_PINMUX_PAD1;
	conf.pinmux_pad2		= HW_SPI_PINMUX_PAD2;
	conf.pinmux_pad3		= HW_SPI_PINMUX_PAD3;
	conf.generator_source	= HW_SPI_SOURCE_CLOCK;
		
	// store configuration in device instance
	status_code status = spi_init(&this->dev_inst_hw_hsc,HW_SPI,&conf);
	
	// System errors when SPI bus is already enabled
	if (status != STATUS_ERR_DENIED) {
		// Enable
		spi_enable(&this->dev_inst_hw_hsc);
	}else {
		this->dev_inst_hw_hsc.mode = conf.mode;
		this->dev_inst_hw_hsc.hw = HW_SPI;
		this->dev_inst_hw_hsc.receiver_enabled = true;
	}
	
	//Create peripheral slave configuration struct.
	struct spi_slave_inst_config sConf;
	
	// get default slave configuration
	spi_slave_inst_get_config_defaults(&sConf);
	
	// set Slave CS
	sConf.ss_pin			= HW_SPI_CS;
	
	// Set slave configuration
	spi_attach_slave(&this->dev_slave_inst_hw_hsc,&sConf);
}

void HW_HSC::init(uint8_t cs_pin) {
	// SPI master instance
	//struct spi_module dev_inst_hw_hsc;
	
	// SPI slave instance
	//struct spi_slave_inst dev_slave_inst_hw_hsc;
	
	//  Create configuration struct.
	struct spi_config conf;
	
	// Get master configuration default
	spi_get_config_defaults(&conf);
	
	// initialize configuration to BOARD SETUP
	conf.transfer_mode		= SPI_TRANSFER_MODE_3;
	conf.mux_setting		= HW_SPI_PINMUX_SETTING;
	conf.pinmux_pad0		= HW_SPI_PINMUX_PAD0;
	conf.pinmux_pad1		= HW_SPI_PINMUX_PAD1;
	conf.pinmux_pad2		= HW_SPI_PINMUX_PAD2;
	conf.pinmux_pad3		= HW_SPI_PINMUX_PAD3;
	conf.generator_source	= HW_SPI_SOURCE_CLOCK;
	
	// store configuration in device instance
	status_code status = spi_init(&this->dev_inst_hw_hsc,HW_SPI,&conf);
	
	// System errors when SPI bus is already enabled
	if (status != STATUS_ERR_DENIED) {
		// Enable
		spi_enable(&this->dev_inst_hw_hsc);
		}else {
		this->dev_inst_hw_hsc.mode = conf.mode;
		this->dev_inst_hw_hsc.hw = HW_SPI;
		this->dev_inst_hw_hsc.receiver_enabled = true;
	}
	
	//Create peripheral slave configuration struct.
	struct spi_slave_inst_config sConf;
	
	// get default slave configuration
	spi_slave_inst_get_config_defaults(&sConf);
	
	// set Slave CS
	sConf.ss_pin			= cs_pin;
	
	// Set slave configuration
	spi_attach_slave(&this->dev_slave_inst_hw_hsc,&sConf);
}

float HW_HSC::readPressure()
{		
	// Select Slave device
	uint16_t v = spi_read_word();
	
	//float va = float(*value);
	if (HW_HSC_DIFFERENTIAL)
	{
		//uint16_t v = (rxBuf[0] << 8) | rxBuf[1];
		
		float results = (((v - HW_HSC_OUTPUT_MIN_10) * (float)(HW_HSC_PRESSURE_MAX + HW_HSC_PRESSURE_MIN)) / (float)(HW_HSC_OUTPUT_MAX_90 - HW_HSC_OUTPUT_MIN_10)) - HW_HSC_PRESSURE_MIN;
		return results;
		//float RES = (((value - HW_HSC_OUTPUT_MIN_10) * (HW_HSC_PRESSURE_MAX + HW_HSC_PRESSURE_MIN)) / (HW_HSC_OUTPUT_MAX_90 - HW_HSC_OUTPUT_MIN_10)) + HW_HSC_PRESSURE_MIN;
	}
	
	return 0;
	//return rxBuf;
}

uint16_t HW_HSC::spi_read_word()
{

	uint8_t rxBuf[2];
	uint16_t dummy = 0xFF;
			
	// Make sure CS is HIGH
	//port_pin_set_output_level(HW_SPI_CS, true);
	spi_select_slave(&this->dev_inst_hw_hsc,&this->dev_slave_inst_hw_hsc,false);
	
	// Select Slave device
	spi_select_slave(&this->dev_inst_hw_hsc,&this->dev_slave_inst_hw_hsc,true);
	
	// transfer
	spi_read_buffer_wait(&this->dev_inst_hw_hsc, &rxBuf[0], 1,dummy);
	spi_read_buffer_wait(&this->dev_inst_hw_hsc, &rxBuf[1], 1,dummy);
	
	// un-select slave
	spi_select_slave(&this->dev_inst_hw_hsc,&this->dev_slave_inst_hw_hsc,false);
	
	return (rxBuf[0] << 8) | rxBuf[1];
	

	//spi_select_slave(&this->dev_inst_hw_hsc,&this->dev_slave_inst_hw_hsc,true);
	//
	//spi_read_buffer_wait(&this->dev_inst_hw_hsc, (uint8_t *)&value, 2,dummy);
	////d = le16_to_cpu(*value);
	//value = le32_to_cpu(value);
	//
	//spi_select_slave(&this->dev_inst_hw_hsc,&this->dev_slave_inst_hw_hsc,false);
	
	return true;
}