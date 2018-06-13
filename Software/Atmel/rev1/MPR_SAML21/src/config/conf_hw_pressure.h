/*
 * conf_hw_pressure.h
 *
 * Created: 3/10/2016 12:26:20 PM
 *  Author: rcalderon
 */ 


#ifndef CONF_HW_PRESSURE_H_
#define CONF_HW_PRESSURE_H_
#include "conf_pinout.h"

/*
#ifdef XPLAINED_SETUP
#define EXT1_HW_SPI_MODULE

#ifdef EXT3_HW_SPI_MODULE

#  define HW_SPI                 EXT3_SPI_MODULE
#  define HW_SPI_PINMUX_SETTING  EXT3_SPI_SERCOM_MUX_SETTING
#  define HW_SPI_PINMUX_PAD0     EXT3_SPI_SERCOM_PINMUX_PAD0
#  define HW_SPI_PINMUX_PAD1     EXT3_SPI_SERCOM_PINMUX_PAD1
#  define HW_SPI_PINMUX_PAD2     EXT3_SPI_SERCOM_PINMUX_PAD2
#  define HW_SPI_PINMUX_PAD3     EXT3_SPI_SERCOM_PINMUX_PAD3

#  define HW_SPI_CS                  EXT3_PIN_15
#endif	// EXT3

#ifdef EXT2_HW_SPI_MODULE
#  define HW_SPI                 EXT2_SPI_MODULE
#  define HW_SPI_PINMUX_SETTING  EXT2_SPI_SERCOM_MUX_SETTING
#  define HW_SPI_PINMUX_PAD0     EXT2_SPI_SERCOM_PINMUX_PAD0
#  define HW_SPI_PINMUX_PAD1     EXT2_SPI_SERCOM_PINMUX_PAD1
#  define HW_SPI_PINMUX_PAD2     EXT2_SPI_SERCOM_PINMUX_PAD2
#  define HW_SPI_PINMUX_PAD3     EXT2_SPI_SERCOM_PINMUX_PAD3

#  define HW_SPI_CS                  EXT2_PIN_15
#endif	// EXT2

#ifdef EXT1_HW_SPI_MODULE // Default configuration for Xplained Pro kit 
#  define HW_SPI                 EXT1_SPI_MODULE
#  define HW_SPI_PINMUX_SETTING  EXT1_SPI_SERCOM_MUX_SETTING
#  define HW_SPI_PINMUX_PAD0     EXT1_SPI_SERCOM_PINMUX_PAD0
#  define HW_SPI_PINMUX_PAD1     EXT1_SPI_SERCOM_PINMUX_PAD1
#  define HW_SPI_PINMUX_PAD2     EXT1_SPI_SERCOM_PINMUX_PAD2
#  define HW_SPI_PINMUX_PAD3     EXT1_SPI_SERCOM_PINMUX_PAD3

#  define HW_SPI_CS              EXT1_PIN_15

#else // Dummy configuration 
	
#endif	// EXT1
#endif	// XPLAINED_SETUP

#ifdef PEDOX_V1_SETUP

#  define HW_SPI                 EXT2_SPI_MODULE
#  define HW_SPI_PINMUX_SETTING  EXT2_SPI_SERCOM_MUX_SETTING
#  define HW_SPI_PINMUX_PAD0     EXT2_SPI_SERCOM_PINMUX_PAD0
#  define HW_SPI_PINMUX_PAD1     EXT2_SPI_SERCOM_PINMUX_PAD1
#  define HW_SPI_PINMUX_PAD2     EXT2_SPI_SERCOM_PINMUX_PAD2
#  define HW_SPI_PINMUX_PAD3     EXT2_SPI_SERCOM_PINMUX_PAD3

#  define HW_SPI_CS_0           EXT2_PIN_15	//PA17
#  define HW_SPI_CS_1			PIN_PA21

#  define HW_SPI_CS				HW_SPI_CS_1
#endif

*/

/* Define the SPI clock source */
#define HW_SPI_SOURCE_CLOCK    GCLK_GENERATOR_0

/* Define the SPI max clock */
#define HW_SPI_MAX_CLOCK       4000000

#endif /* CONFIG_HW_PRESSURE_H_ */