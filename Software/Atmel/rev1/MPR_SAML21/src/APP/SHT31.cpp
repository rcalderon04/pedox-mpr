

#include "SHT31.h"
#include <math.h>


SHT31::SHT31() {
}

int SHT31::begin(){
	return this->begin(SHT31_DEFAULT_ADDR);
}

int SHT31::begin(uint8_t i2addr) {
	
	return begin(SHT_I2C_SERCOM,SHT_I2C_SERCOM_PINMUX_PAD0,SHT_I2C_SERCOM_PINMUX_PAD1,i2addr);
	
}

int SHT31::begin(Sercom* sercom, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint8_t i2caddr){
	//int res = L21_I2C::init(sercom,pinmux_pad0,pinmux_pad1);
	//sht_inst = L21_I2C::i2c_master_inst;
	L21_I2C *i2cMaster;
	i2cMaster = L21_I2C::getInstance();
	int res = i2cMaster->init(sercom,pinmux_pad0,pinmux_pad1);
	sht_inst = i2cMaster->i2c_master_inst;
	
	_i2caddr = i2caddr;
	reset();
	return res;
}


uint16_t SHT31::readStatus(void) {
  //writeCommand(SHT31_READSTATUS);
  //uint16_t stat = read(2);
  
  BYTE nBytes = 2;
  uint8_t readbuffer[nBytes];
  uint8_t rxBuffer[nBytes];
  uint8_t txBuffer[2];
  
  txBuffer[0] = SHT31_READSTATUS >> 8;
  txBuffer[1] = SHT31_READSTATUS & 0x00FF;
  uint8_t *txptr = txBuffer;

  
  
  struct i2c_master_packet write_transfer = {
	  .address				= _i2caddr,
	  .data_length			= 2,
	  .data					= txptr,
	  .ten_bit_address		= false,
	  .high_speed			= false,
	  .hs_master_code		= 0x0,
  };
  
  struct i2c_master_packet read_transfer = {
	  .address				= _i2caddr,
	  .data_length			= nBytes,
	  .data					= rxBuffer,
	  .ten_bit_address		= false,
	  .high_speed			= false,
	  .hs_master_code		= 0x0,
  };
  
  // Write
  status = i2c_master_write_packet_wait_no_stop(&sht_inst,&write_transfer);
  status = i2c_master_read_packet_wait(&sht_inst,&read_transfer);
  //stat = rxBuffer[0];
  //stat |= rxBuffer[1] << 8;

	return (rxBuffer[0] | rxBuffer[1] << 8);
  //Wire.requestFrom(_i2caddr, (uint8_t)3);
  //uint16_t stat = Wire.read();
  //stat <<= 8;
  //stat |= Wire.read();
  //Serial.println(stat, HEX);
  //return stat;
}

void SHT31::reset(void) {
  writeCommand(SHT31_SOFTRESET);
  //delay(10);
}

void SHT31::heater(bool h) {
  if (h)
    writeCommand(SHT31_HEATEREN);
  else
    writeCommand(SHT31_HEATERDIS);
}


float SHT31::readTemperature(void) {
  if (! readTempHum()) return NAN;

  return temp;
}
  

float SHT31::readHumidity(void) {
  if (! readTempHum()) return NAN;

  return humidity;
}


bool SHT31::readTempHum(void) {
	BYTE nBytes = 6;
  uint8_t readbuffer[nBytes];
  uint8_t rxBuffer[nBytes];
  uint8_t txBuffer[2];
  
  txBuffer[0] = SHT31_MEAS_HIGHREP >> 8;
  txBuffer[1] = SHT31_MEAS_HIGHREP & 0x00FF;
  uint8_t *txptr = txBuffer;

  
  
  struct i2c_master_packet write_transfer = {
	  .address		= _i2caddr,
	  .data_length	= 2,
	  .data			= txptr,
	  .ten_bit_address = false,
	  .high_speed		= false,
	  .hs_master_code	= 0x0,
  };
  
  struct i2c_master_packet read_transfer = {
	  .address		= _i2caddr,
	  .data_length	= nBytes,
	  .data			= rxBuffer,
	  .ten_bit_address = false,
	  .high_speed		= false,
	  .hs_master_code = 0x0,
  };
  
  // Write
  status = i2c_master_write_packet_wait_no_stop(&sht_inst,&write_transfer);
  status = i2c_master_read_packet_wait(&sht_inst,&read_transfer);
  
  //(*values) = (*rxBuffer);
  
  for (uint8_t i=0; i<nBytes; i++) {
	readbuffer[i] = rxBuffer[i];

  }

  uint16_t ST, SRH;
  ST = readbuffer[0];
  ST <<= 8;
  ST |= readbuffer[1];

  if (readbuffer[2] != crc8(readbuffer, 2)) return false;

  SRH = readbuffer[3];
  SRH <<= 8;
  SRH |= readbuffer[4];

  if (readbuffer[5] != crc8(readbuffer+3, 2)) return false;

 // Serial.print("ST = "); Serial.println(ST);
  double stemp = ST;
  stemp *= 175;
  stemp /= 0xffff;
  stemp = -45 + stemp;
  temp = stemp;
  
//  Serial.print("SRH = "); Serial.println(SRH);
  double shum = SRH;
  shum *= 100;
  shum /= 0xFFFF;
  
  humidity = shum;
  
  return true;
}

void SHT31::writeCommand(uint16_t cmd) {
	
	//write((BYTE)&cmd,2);
	BYTE s = cmd & 0x00FF;
	BYTE h = cmd >> 8;
	write(h,&s,1);
	
}

BYTE SHT31::write(BYTE *values, BYTE nBytes)
/*
*	Write multiple bytes
*	(IN)	*values - values to be writting
*	(IN)	nBytes	- number to bytes of *values
*	Returns the I2C status (zero if successful).
*/
{
	uint8_t txBuffer[nBytes];
	uint8_t *txptr = txBuffer;

	for (BYTE i=0; i<nBytes; i++) {
		txBuffer[i] = (*values);
		values = values + 1;
	}
	
	struct i2c_master_packet write_transfer = {
		.address			= _i2caddr,
		.data_length		= nBytes,
		.data				= txptr,
		.ten_bit_address	= false,
		.high_speed			= false,
		.hs_master_code		= 0x0,
	};
	
	// write
	status = i2c_master_write_packet_wait(&sht_inst,&write_transfer);

	return (BYTE)status;
}

BYTE SHT31::write(BYTE addr, BYTE *values, BYTE nBytes)

/*
*	Write multiple bytes
*	Valid address range is 0x00 - 0xFF, no checking.
*	(IN)	addr	- DS3232 register address (point to where to write)
*	(IN)	*values - values to be writting
*	(IN)	nBytes	- number to bytes of *values
*	Returns the I2C status (zero if successful).
*/ 
{
	uint8_t txBuffer[nBytes+1];
	uint8_t *txptr = txBuffer;

	// prefix data with REG ADDR
	txBuffer[0] = addr;
	for (BYTE i=1; i<nBytes + 1; i++) {
		txBuffer[i] = (*values);
		values = values + 1;
	}
	
	struct i2c_master_packet write_transfer = {
		.address			= _i2caddr,
		.data_length		= nBytes+1,
		.data				= txptr,
		.ten_bit_address	= false,
		.high_speed			= false,
		.hs_master_code		= 0x0,
	};
	
	// write
	status = i2c_master_write_packet_wait(&sht_inst,&write_transfer);

	return (BYTE)status;
}

uint16_t SHT31::read(uint8_t reg_size)
/**
 * \brief Reads the value from the register reg.
 *
 * \param[in] reg_size Register size.
 *
 * \return uint16_t data from register.
 */
{
	uint8_t buffer[2];
	buffer[0] = 0;
	buffer[1] = 0;

	/* Read data */
    struct i2c_master_packet read_transfer = {
		.address			= _i2caddr,
		.data_length		= reg_size,
		.data				= buffer,
		.ten_bit_address	= false,
		.high_speed			= false,
		.hs_master_code		= 0x0,
	};
	
	/* Do the transfer */
	status = i2c_master_read_packet_wait(&sht_inst, &read_transfer);

	return (buffer[0] << 8) | buffer[1];
}


uint8_t SHT31::crc8(const uint8_t *data, int len)
{
/*
*
 * CRC-8 formula from page 14 of SHT spec pdf
 *
 * Test data 0xBE, 0xEF should yield 0x92
 *
 * Initialization data 0xFF
 * Polynomial 0x31 (x8 + x5 +x4 +1)
 * Final XOR 0x00
 */

  const uint8_t POLYNOMIAL(0x31);
  uint8_t crc(0xFF);
  
  for ( int j = len; j; --j ) {
      crc ^= *data++;

      for ( int i = 8; i; --i ) {
	crc = ( crc & 0x80 )
	  ? (crc << 1) ^ POLYNOMIAL
	  : (crc << 1);
      }
  }
  return crc;
}

/*********************************************************************/
