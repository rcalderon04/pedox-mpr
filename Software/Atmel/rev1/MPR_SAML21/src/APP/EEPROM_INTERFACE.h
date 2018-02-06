/* 
* EEPROM_INTERFACE.h
*
* Created: 6/22/2016 10:18:31 AM
* Author: rcalderon
*/


#ifndef __EEPROM_INTERFACE_H__
#define __EEPROM_INTERFACE_H__

#include "eeprom.h"
#include "nvm.h"

//// From module: EEPROM Emulator Service
//#include "eeprom.h"
//
//// From module: NVM - Non-Volatile Memory
//#include "nvm.h"

#define LPR_RES_SIZE_PGE	0
#define LPR_RES_SIZE_POS	0
#define LPR_RES_SIZE_SIZE	6
#define LPR_RES_SIZE_MSK	(0x3Ful << LPR_RES_SIZE_POS)

/*
Need to make MPR location different from LPR????
we don't need to use both at once, so maybe not
*/
#define MPR_RES_SIZE_PGE	0
#define MPR_RES_SIZE_POS	0
#define MPR_RES_SIZE_SIZE	6
#define MPR_RES_SIZE_MSK	(0x3Ful << LPR_RES_SIZE_POS)



#ifdef __cplusplus
extern "C" {
#endif
struct eeprom_map_t 
{
	uint8_t eeprom_page;
	uint8_t eeprom_position;
	uint8_t data_size;
	float default_value;
};
#ifdef __cplusplus
}
#endif

class EEPROM_INTERFACE
{

public:
	EEPROM_INTERFACE();
	uint8_t init();
	// API portion
	// These functions could be pushed to child object so EEPROM_INTERFACE does not contain application specific functions
	uint8_t write_eeprom(eeprom_map_t memory_map, float value);
	uint8_t read_eeprom(eeprom_map_t memory_map, float &value);
	
	uint8_t read_lpr_res_size(float &liters);
	uint8_t write_lpr_res_size(float liters);
	
	uint8_t read_mpr_res_size(float &liters);
	uint8_t write_mpr_res_size(float liters);
	
	// LPR reservoir MEMORY MAP structure
	struct eeprom_map_t lpr_res = {
		.eeprom_page = LPR_RES_SIZE_PGE,
		.eeprom_position = LPR_RES_SIZE_POS,
		.data_size = LPR_RES_SIZE_SIZE,
		.default_value = 302.833,
	};
	
	struct eeprom_map_t mpr_res = {
		.eeprom_page = MPR_RES_SIZE_PGE,
		.eeprom_position = MPR_RES_SIZE_POS,
		.data_size = MPR_RES_SIZE_SIZE,
		.default_value = 113.562,	
	};
	
private:
	uint8_t page_data[EEPROM_PAGE_SIZE];
		
	
	uint8_t writePage(uint8_t page, uint8_t page_data[]);
	uint8_t readPage(uint8_t page, uint8_t page_data[]);
	
	enum status_code system_status;
	
	// EEPROM status
	enum status_code error_code;
	
}; //EEPROM_INTERFACE

#endif //__EEPROM_INTERFACE_H__
