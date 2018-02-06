/* 
* EEPROM_INTERFACE.cpp
*
* Created: 6/22/2016 10:18:30 AM
* Author: rcalderon
*/


#include "EEPROM_INTERFACE.h"
#include "string.h"
// default constructor
EEPROM_INTERFACE::EEPROM_INTERFACE()
{
} //EEPROM_INTERFACE

uint8_t EEPROM_INTERFACE::init() 
/*
 * Initialize EEPROM emulator
 * return status
 *	0 - EEPROM emulated
 *	1 - NO EEPROM allocated (set NVMCTRL_FUSES_EEPROM_SIZE fuses to less than 0x5)
 *	2 - EEPROM erased and emulated
*/
{
	error_code = eeprom_emulator_init();
	//! [init_eeprom_service]	
	
	system_status = error_code;
	//! [check_init_ok]
	if (error_code == STATUS_ERR_NO_MEMORY) {
		return 1;
	}
	//! [check_init_ok]
	//! [check_re-init]
	else if (error_code != STATUS_OK) {
		
		/* Erase the emulated EEPROM memory (assume it is unformatted or
		* irrecoverably corrupt) */
		eeprom_emulator_erase_memory();
		error_code = eeprom_emulator_init();
		system_status = error_code;
		return 2;
	}
	
	return 0;
}

uint8_t EEPROM_INTERFACE::write_mpr_res_size(float liters) {
union{
	
	float flt32;
	uint32_t var32;
	uint8_t var8[4];
};

	flt32 = liters;

	uint8_t s = readPage(MPR_RES_SIZE_PGE,this->page_data);
	if (s) return s;

	uint8_t *ptr = this->page_data;
	ptr += MPR_RES_SIZE_POS;

	memcpy(ptr,&var8,MPR_RES_SIZE_SIZE);

	s = writePage(MPR_RES_SIZE_PGE,this->page_data);
	return s;	
}


uint8_t EEPROM_INTERFACE::read_mpr_res_size(float &liters){
	
	union{
		
		float flt32;
		uint32_t var32;
		uint8_t var8[4];
	};
	
	// read full page
	uint8_t s = readPage(MPR_RES_SIZE_PGE,this->page_data);
	if (s) return s;
	
	uint8_t *ptr = this->page_data;
	ptr += MPR_RES_SIZE_POS;
	
	memcpy(&var8,ptr,MPR_RES_SIZE_SIZE);
	
	liters = flt32;
	
	return s;
}

uint8_t EEPROM_INTERFACE::write_lpr_res_size(float liters) {
union{
	
	float flt32;
	uint32_t var32;
	uint8_t var8[4];
};
	
	flt32 = liters;
	
	uint8_t s = readPage(LPR_RES_SIZE_PGE,this->page_data);
	if (s) return s;
	
	uint8_t *ptr = this->page_data;
	ptr += LPR_RES_SIZE_POS;
	
	memcpy(ptr,&var8,LPR_RES_SIZE_SIZE);	
	
	s = writePage(LPR_RES_SIZE_PGE,this->page_data);
	return s;
}

uint8_t EEPROM_INTERFACE::read_lpr_res_size(float &liters){
	
	union{
		
		float flt32;
		uint32_t var32;
		uint8_t var8[4];
	};
	
	// read full page
	uint8_t s = readPage(LPR_RES_SIZE_PGE,this->page_data);
	if (s) return s;
	
	uint8_t *ptr = this->page_data;
	ptr += LPR_RES_SIZE_POS;
	
	memcpy(&var8,ptr,LPR_RES_SIZE_SIZE);
	
	liters = flt32;
	
	return s;
}

uint8_t EEPROM_INTERFACE::read_eeprom(eeprom_map_t memory_map, float &value){
	union{
		
		float flt32;
		uint32_t var32;
		uint8_t var8[4];
	};
	
	// read full page
	uint8_t s = readPage(memory_map.eeprom_page,this->page_data);
	if (s) return s;
	
	uint8_t *ptr = this->page_data;
	ptr += memory_map.eeprom_position;
	
	memcpy(&var8,ptr,memory_map.data_size);
	
	value = flt32;
	
	return s;
}

uint8_t EEPROM_INTERFACE::write_eeprom(eeprom_map_t memory_map, float value){
	union{
		
		float flt32;
		uint32_t var32;
		uint8_t var8[4];
	};

	flt32 = value;

	uint8_t s = readPage(memory_map.eeprom_page,this->page_data);
	if (s) return s;

	uint8_t *ptr = this->page_data;
	ptr += memory_map.eeprom_position;

	memcpy(ptr,&var8,memory_map.data_size);

	s = writePage(memory_map.eeprom_page,this->page_data);
	return s;
}


/*

uint8_t EEPROM_INTERFACE::read_lpr_res_size(float &liters){
	char holder[7];
	char *r = holder;
	
	uint8_t s = readPage(LPR_RES_SIZE_PGE,this->page_data);
	
	uint8_t *ptr = this->page_data;
	ptr += LPR_RES_SIZE_POS;
	
	sprintf(r,"%s",ptr);

	liters = atof(r);

	return s;
}

uint8_t EEPROM_INTERFACE::write_lpr_res_size(float liters){
	char holder[7];
	char *r = holder;
	
	// convert to string
	sprintf(r,"%.2f",liters);
	
	// read full page
	uint8_t s = readPage(LPR_RES_SIZE_PGE,this->page_data);
	if (s) return s;
	
	// point to config location
	uint8_t *ptr = this->page_data;
	ptr += LPR_RES_SIZE_POS;
	
	memcpy(ptr,r,LPR_RES_SIZE_SIZE);
	
	// write page to EEPROM
	s = writePage(LPR_RES_SIZE_PGE,this->page_data);
	
	return s;
}

*/

uint8_t EEPROM_INTERFACE::readPage(uint8_t page, uint8_t page_data[]) {
	if (system_status == STATUS_OK) {
		error_code = eeprom_emulator_read_page(page, page_data);
		return (uint8_t)error_code;
	}
	return (uint8_t)system_status;
}

uint8_t EEPROM_INTERFACE::writePage(uint8_t page, uint8_t page_data[]) {
	if (system_status == STATUS_OK) {
		error_code = eeprom_emulator_write_page(page, page_data);
		error_code = eeprom_emulator_commit_page_buffer();
		return (uint8_t)error_code;
	}
	return (uint8_t)system_status;
}


