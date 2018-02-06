/* 
* HW_HSC.h
*
* Created: 3/10/2016 12:51:52 PM
* Author: rcalderon
*/


#ifndef __HW_HSC_H__
#define __HW_HSC_H__

#include <compiler.h>
#include <board.h>
#include "spi.h"
#include "conf_hw_pressure.h"
//#ifndef HW_SPI
//#  define HW_SPI						EXT3_SPI_MODULE
//#  define HW_SPI_PINMUX_SETTING			EXT3_SPI_SERCOM_MUX_SETTING
//#  define HW_SPI_PINMUX_PAD0			EXT3_SPI_SERCOM_PINMUX_PAD0
//#  define HW_SPI_PINMUX_PAD1			EXT3_SPI_SERCOM_PINMUX_PAD1
//#  define HW_SPI_PINMUX_PAD2			EXT3_SPI_SERCOM_PINMUX_PAD2
//#  define HW_SPI_PINMUX_PAD3			EXT3_SPI_SERCOM_PINMUX_PAD3
//
//#  define HW_SPI_CS						EXT3_PIN_15
//#endif

#ifndef HW_SPI_SOURCE_CLOCK
	#define HW_SPI_SOURCE_CLOCK			GCLK_GENERATOR_0
#endif

#ifndef HW_HSC_HARDWARE_CONFIG
#define HW_HSC_OUTPUT_MAX_90			14745	//0x3999
#define HW_HSC_OUTPUT_MIN_10			1638	//0x0666
#define HW_HSC_PRESSURE_MAX				60
#define HW_HSC_PRESSURE_MIN				60

#define HW_HSC_DIFFERENTIAL				true
#endif

class HW_HSC
{
//variables
public:
protected:
private:

//functions
public:
	HW_HSC();
	~HW_HSC();
	void init();
	void init(uint8_t cs_pin);
	float readPressure();
	
protected:
private:

	uint16_t spi_read_word(void);
	
	//HW_HSC( const HW_HSC &c );
	//HW_HSC& operator=( const HW_HSC &c );

	// SPI master instance
	struct spi_module dev_inst_hw_hsc;
	
	// SPI slave instance
	struct spi_slave_inst dev_slave_inst_hw_hsc;
	
}; //HW_HSC

#endif //__HW_HSC_H__
