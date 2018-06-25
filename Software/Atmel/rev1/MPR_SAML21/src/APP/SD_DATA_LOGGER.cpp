

#include "SD_DATA_LOGGER.h"


// default Constructor

SD_DATA_LOGGER::SD_DATA_LOGGER()
{

}

SD_DATA_LOGGER::SD_DATA_LOGGER(int chipSelectPin)
{
	this->initialized = false;
	
	int initSuccess = this->init();
	if (initSuccess)
	{
		this->initialized = true;
	}
}

// default destructor
SD_DATA_LOGGER::~SD_DATA_LOGGER()
{
} //~SDCardDataLogger

bool SD_DATA_LOGGER::SD_isConnected()
//#define SD_MMC_OK               0    //! No error
//#define SD_MMC_INIT_ONGOING     1    //! Card not initialized
//#define SD_MMC_ERR_NO_CARD      2    //! No SD/MMC card inserted
//#define SD_MMC_ERR_UNUSABLE     3    //! Unusable card
//#define SD_MMC_ERR_SLOT         4    //! Slot unknow
//#define SD_MMC_ERR_COMM         5    //! General communication error
//#define SD_MMC_ERR_PARAM        6    //! Illeage input parameter
//#define SD_MMC_ERR_WP           7    //! Card write protected
{
	switch (sd_mmc_check(this->slotNumber))
	{
		case SD_MMC_OK:
			this->isConnected = true;
			break;
		case SD_MMC_INIT_ONGOING:
			if (!this->checkCardState())
				if (!this->mount())
					this->isConnected = true;
			break;
		case SD_MMC_ERR_UNUSABLE:
			// attempt to MOUNT
			//this->mount();
			//this->isConnected = true;
			this->isConnected = false;
			break;
		case SD_MMC_ERR_NO_CARD:
			// device removed, unmount
			if (this->isConnected)
				this->unmount();
			this->isConnected = false;	
			break;
		case SD_MMC_ERR_COMM:
		
			break;
		default:
			this->isConnected = false;
	}

	return this->isConnected;
}

int SD_DATA_LOGGER::checkCardState()
{
	uint8_t timeout = 5;
	
	if (this->SD_isConnected())
	{
		/* Wait card present and ready */
		do {
			status = sd_mmc_test_unit_ready(0);
			if (CTRL_FAIL == status) {
				printf("Card install FAIL\n\r");
				printf("Please unplug and re-plug the card.\n\r");
				while (CTRL_NO_PRESENT != sd_mmc_check(0)) {
				}
			}
		} while (CTRL_GOOD != status && timeout--);

		if (CTRL_GOOD != status) {
			//// Card install failed
			isConnected = false;
			return 1;
		}
		isConnected = true;
		return 0;
	}
	isConnected = false;
	return 1;
	
}


bool SD_DATA_LOGGER::begin()
/*
 *	Interface function to start SD/MMC communication
 
*/
{
	this->initialized = false;
	
	int res = this->init();
	if (!res)
	{
		this->initialized = true;
	}
}




int SD_DATA_LOGGER::write(char *filePath, char *line)
/*
* filePath(IN)	- full file path and file name
* line(IN)		- characters printable to file
*/
{
	//if (this->initialized)
	if (!this->checkCardState())
	{

		// open file for appending
		res = open_append(&this->file_object,filePath);
		
		if (res) {
			f_close(&this->file_object);
			return (int)res;
		}
		// wrapper for f_write
		int val = f_printf(&this->file_object,line);
		
		// close file
		res = f_close(&this->file_object);
		
		// 0, FR_OK
		return res;
	}
	return 1;
}


int SD_DATA_LOGGER::read(char *filePath,char *buff)
/*
* FILEPATH(IN)		- path including file name
* BUFF(OUT)		- buffer to store
*/
{
	//if (this->initialized)
	if (!this->checkCardState())
	{
		FIL fp;

		res = f_open(&fp,
		filePath,
		FA_OPEN_EXISTING | FA_READ);
		if (res) return (int)res;
		
		// allocate temporary buffer to size of file
		char sbuff[fp.fsize];
		
		// Read until end of file
		while (!f_eof(&fp))
		{
			// line read
			f_gets(sbuff,fp.fsize,&fp);
			
			// copy line to buffer
			strcat(buff,sbuff);
			
		}

		//printf("%s",sbuff);
		res = f_close(&fp);

		return res;
	}
	return -1;
}

int SD_DATA_LOGGER::mount()
{
	this->initialized = false;
	
	memset(&this->fs, 0, sizeof(FATFS));
	
	// REMOVABLE MEDIA only supports a single drive number, so we'll use 0
	// http://elm-chan.org/fsw/ff/en/filename.html
	FRESULT res = f_mount(LUN_ID_SD_MMC_0_MEM,&this->fs);
	if (FR_INVALID_DRIVE == res) {
		//printf("[FAIL] res %d\r\n", res);
		return 1;
	}
	this->initialized = true;
	return 0;
}

int SD_DATA_LOGGER::unmount()
{
	res = f_mount(0,NULL);
	if (res) return (int)res;
	
	this->initialized = false;
	return 0;
}

uint16_t SD_DATA_LOGGER::getCapacity()
/*
*	Returns total capacity of SD/MMC
*  PARAM(OUT) - Remaining capacity of connected SD card (MB)
*/
{
	// convert KiB to MB, return
	return (uint16_t)(sd_mmc_get_capacity(this->slotNumber)/1024);
}


uint16_t SD_DATA_LOGGER::getRemainingCapacity()
/*
* Return remaining capacity of SD/MMC, note this can be quite slow
* PARAM(OUT)	uint16_t, remaining capacity [MB]
*/
{
	FATFS *fileSystem;
	DWORD fre_clust, fre_sect, tot_sect;
	
	res = f_getfree("0:",&fre_clust,&fileSystem);
	//res = f_getfree("0:",&fre_clust,&this->fs);
	if (res) return (int)res;
	
	tot_sect = (fileSystem->n_fatent - 2) * fileSystem->csize;
	fre_sect = fre_clust * fileSystem->csize;
	
	// assume 512 bytes/sector
	return (fre_sect / 2)/1024;
}


bool SD_DATA_LOGGER::displayCardInfo()
/*
* PARAM(OUT)	 0, success
*				 1, SD card uninitialized
*/
{
	//if (this->initialized)
	if (!this->checkCardState())
	{
		switch (sd_mmc_get_type(this->slotNumber))
		{
			case CARD_TYPE_SD | CARD_TYPE_HC:
			printf("SDHC");
			break;
			case CARD_TYPE_SD:
			printf("SD");
			break;
			case CARD_TYPE_MMC | CARD_TYPE_HC:
			printf("MMC High Density");
			break;
			case CARD_TYPE_MMC:
			printf("MMC");
			break;
			case CARD_TYPE_SD_COMBO:
			printf("SD COMBO");
			break;
			case CARD_TYPE_UNKNOWN:
			
			default:
			printf("Unknown\n\r");
			return 0;
		}
		printf("\n\r    %d MB\n\r", (uint16_t)(sd_mmc_get_capacity(this->slotNumber)/1024));
		return 0;
	}
	return 1;
}

bool SD_DATA_LOGGER::exists(char *file_dir)
/*
*	Checks for existence of FILE or SUB-DIRECTORY
*	PARAM(IN)		char *file_dir
*							file or directory name (including extension)
*	PARAM(OUT)		0 - non-existent
*					1 - existent
*/
{
	//if (this->initialized)
	if (!this->checkCardState())
	{
		FRESULT fr;
		FILINFO fno;
		
		

		#if _USE_LFN
		fno.lfname = 0;
		#endif
		fr = f_stat(file_dir, &fno);
		switch (fr) {

			case FR_OK:
			if (DEBUG_PRINT)
			{
				printf("Test for %s..\n",file_dir);
				printf("Size: %u\n", fno.fsize);
				printf("Timestamp: %u/%02u/%02u, %02u:%02u\n",
				(fno.fdate >> 9) + 1980, fno.fdate >> 5 & 15, fno.fdate & 31,
				fno.ftime >> 11, fno.ftime >> 5 & 63);
				printf("Attributes: %c%c%c%c%c\n",
				(fno.fattrib & AM_DIR) ? 'D' : '-',
				(fno.fattrib & AM_RDO) ? 'R' : '-',
				(fno.fattrib & AM_HID) ? 'H' : '-',
				(fno.fattrib & AM_SYS) ? 'S' : '-',
				(fno.fattrib & AM_ARC) ? 'A' : '-');
			}
			return 1;
			break;

			case FR_NO_FILE:
			if (DEBUG_PRINT)
				printf("It is not exist.\n");
			return 0;
			break;

			default:
			if (DEBUG_PRINT)
				printf("An error occured. (%d)\n", fr);
			return 0;
		}
	}
	return 0;
}

bool SD_DATA_LOGGER::mkdir(char *path)
{
	if (!this->exists(path))
	{
		FRESULT res = f_mkdir(path);
		if (res)
		{
			return 0;
		}
	}
	return 1;
}

/***************************
PRIVATE FUNCTIONS
****************************/

int SD_DATA_LOGGER::init()
/*
*  Initialize SD MMC, mainly for starting SPI bus and GPIO pins
*	return
*		1:	card install failed
*		0:  card install success
*/
{
	sd_mmc_init();	
	sd_mmc_spi_init();
	
	this->slotNumber = 0;
	
	delay_ms(30);
	//uint16_t timeout = 3;
	
	//if (!this->checkCardState())
	//	return 0;
		//return this->mount();
	
	//return 1;
	
	///* Wait card present and ready */
	//do {
		//status = sd_mmc_test_unit_ready(0);
		//if (CTRL_FAIL == status) {
			//printf("Card install FAIL\n\r");
			//printf("Please unplug and re-plug the card.\n\r");
			////sd_mmc_err_t s  = sd_mmc_check(0);
			//
			////while (CTRL_NO_PRESENT != sd_mmc_check(0)) {
			////}
		//}
	//} while (timeout-- && CTRL_GOOD != status);
	//
	////status = sd_mmc_test_unit_ready(this->slotNumber);
	//if (CTRL_GOOD != status) {
		////// Card install failed
		//isConnected = false;
		//return 1;
	//}
	uint8_t result = this->checkCardState();
	if (!result)
		result = this->mount();
	return result;
	//if (!this->checkCardState())
	//	return this->mount();
	
	//// check presence of CARD
	//if (sd_mmc_check(this->slotNumber))
	//{
	//isConnected = false;
	//} else {
	//isConnected = true;
	//
	//memset(&this->fs, 0, sizeof(FATFS));
	//
	//// REMOVABLE MEDIA only supports a single drive number, so we'll use 0
	//// http://elm-chan.org/fsw/ff/en/filename.html
	//FRESULT res = f_mount(0,&this->fs);
	//if (FR_INVALID_DRIVE == res) {
	////printf("[FAIL] res %d\r\n", res);
	//return 1;
	//}
	//}
	
	//return 0;
}

FRESULT SD_DATA_LOGGER::open_append (
FIL* fp,            /* [OUT] File object to create */
char* path			/* [IN]  File name to be opened */
)
{
	FRESULT fr;

	/* Opens an existing file. If not exist, creates a new file. */
	fr = f_open(fp, path, FA_WRITE | FA_READ | FA_OPEN_ALWAYS);
	if (fr == FR_OK) {
		/* Seek to end of the file to append data */
		fr = f_lseek(fp, f_size(fp));
		if (fr != FR_OK)
		f_close(fp);
	}
	return fr;
}

FRESULT SD_DATA_LOGGER::open_append (
char* path			/* [IN]  File name to be opened */
)
{
	return this->open_append(&this->file_object,path);
}
