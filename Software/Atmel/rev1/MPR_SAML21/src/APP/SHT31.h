

#ifndef _SHT31_H
#define _SHT31_H

#include "L21_I2C.h"
#include <board.h>
#include <compiler.h>
#include <i2c_common.h>
#include <i2c_master.h>
#include <integer.h>

#define SHT31_DEFAULT_ADDR			0x44
#define SHT31_ADDR_01				0x45

#define SHT31_MEAS_HIGHREP_STRETCH 0x2C06
#define SHT31_MEAS_MEDREP_STRETCH  0x2C0D
#define SHT31_MEAS_LOWREP_STRETCH  0x2C10
#define SHT31_MEAS_HIGHREP         0x2400
#define SHT31_MEAS_MEDREP          0x240B
#define SHT31_MEAS_LOWREP          0x2416
#define SHT31_READSTATUS           0xF32D
#define SHT31_CLEARSTATUS          0x3041
#define SHT31_SOFTRESET            0x30A2
#define SHT31_HEATEREN             0x306D
#define SHT31_HEATERDIS            0x3066

#ifndef SHT_I2C_MODULE
	#define SHT_I2C_SERCOM					SERCOM2
	#define	SHT_I2C_SERCOM_PINMUX_PAD0		PINMUX_PA08D_SERCOM2_PAD0
	#define SHT_I2C_SERCOM_PINMUX_PAD1		PINMUX_PA09D_SERCOM2_PAD1
#endif

class SHT31{// : private L21_I2C {
 public:
  SHT31();
  int begin(void);
  int begin(uint8_t i2caddr = SHT31_DEFAULT_ADDR);
  int begin(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint8_t i2caddr);
  float readTemperature(void);
  float readHumidity(void);
  uint16_t readStatus(void);
  void reset(void);
  void heater(bool);
  uint8_t crc8(const uint8_t *data, int len);

	struct i2c_master_config conf;
	struct i2c_master_module sht_inst;
	status_code status;	
 private:
  bool readTempHum(void);
  void writeCommand(uint16_t cmd);
  BYTE write(BYTE *values, BYTE nBytes);
  BYTE write(BYTE addr, BYTE *values, BYTE nBytes);
	uint16_t read(uint8_t reg_size);
  uint8_t _i2caddr;
  //bool readData(void);
  float humidity, temp;
};

#endif