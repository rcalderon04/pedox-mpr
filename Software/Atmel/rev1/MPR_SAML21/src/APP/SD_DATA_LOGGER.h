

#ifndef __SDCARDDATALOGGER_H__
#define __SDCARDDATALOGGER_H__

// from Module: FatFS file system : ASF
#include <diskio.h>
#include <ff.h>
#include <ffconf.h>
#include <integer.h>

// From module: Memory Control Access Interface
#include <ctrl_access.h>

// From module: SD/MMC Memory Control Access - Enable
#include <sd_mmc_mem.h>

// From module: SD/MMC stack on SPI interface
#include <sd_mmc.h>

#include <sd_mmc_spi.h>

// From module: Supported ports of FatFS
#include <diskio.h>

#include <string.h>

#include "delay.h"

#define DEBUG_PRINT			false

#ifdef __cplusplus
class SD_DATA_LOGGER
{

public:

	/* VARIABLES */
	bool initialized;
	
	/* FUNCTIONS */
	SD_DATA_LOGGER(void);
	SD_DATA_LOGGER(int chipSelect);
	~SD_DATA_LOGGER();
	bool begin(void);
	bool SD_isConnected(void);
	bool displayCardInfo(void);	
	uint16_t getCapacity(void);
	uint16_t getRemainingCapacity();
	bool exists(char *file_dir);
	bool mkdir(char *path);
	int checkCardState();
	
	FRESULT open_append(char*);
	FRESULT open_append(FIL*,char*);
	FRESULT close();
	int write(char *filePath, char *line);
	int read(char *filePath,char *buff);
	
	int mount(void);
	int unmount(void);
	
	//extern "C" SD_DATA_LOGGER_i(void);
	//extern "C" bool SD_isConnected_i(void);
	//extern "C" bool displayCardInfo_i(void);
protected:
private:

	/* FUNCTIONS */
	int init();
	
	/* VARIABLES */
	FIL file_object;
	FATFS fs;
	Ctrl_status status;
	FRESULT res;
	
	int isConnected;
	uint8_t slotNumber;
	

};

#else
	typedef 
	struct SD_DATA_LOGGER
		SD_DATA_LOGGER;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__STDC__) || defined (__cplusplus)
	extern void c_function(SD_DATA_LOGGER*);
	extern SD_DATA_LOGGER* cplusplus_callback_function(SD_DATA_LOGGER*);
#else
	extern void c_function();
	extern SD_DATA_LOGGER* cplusplus_callback_function();
#endif

#ifdef __cplusplus
}
#endif

#endif //SD_DATA_LOGGER.h