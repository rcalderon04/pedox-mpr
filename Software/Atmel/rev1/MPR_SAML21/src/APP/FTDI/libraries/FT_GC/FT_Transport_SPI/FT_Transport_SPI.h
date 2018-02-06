/*****************************************************************************
* Copyright (c) Future Technology Devices International 2014
* propriety of Future Technology devices International.
*
* Software License Agreement
*
* This code is provided as an example only and is not guaranteed by FTDI. 
* FTDI accept no responsibility for any issues resulting from its use. 
* The developer of the final application incorporating any parts of this 
* sample project is responsible for ensuring its safe and correct operation 
* and for any consequences resulting from its use.
*****************************************************************************/
/**
* @file                           FT_Transport_SPI.h
* @brief                          Contains FT transport layer specific to SPI for arduino platform.
								  Tested platform version: Arduino 1.0.4 and later
								  Dependencies: arduino standard SPI library
* @version                        1.1.0
* @date                           2014/02/05
*
*/

#ifndef _FT_TRANSPORT_SPI_H_
#define _FT_TRANSPORT_SPI_H_

//#include "SPI.h"
#include <asf.h>
#include "conf_ft800.h"

#define digitalWrite(pin,pinstate) port_pin_set_output_level(pin,pinstate!=0)

class FT_Transport_SPI
{
	public:
		uint8_t CSPin;//chip select pin of spi driver
		
	private:
		struct spi_slave_inst ft_spi_slave_instance;
		struct spi_module ft_spi_master;
		
		
	public:
	/* Constructor and destructor methods */
	//initialize spi library
	FT_Transport_SPI()
	{
		//CSPin = cspin; //new library interface
	}
	
	//api to set the cs pin number 
	void SetCSpin(uint8_t cspin)
	{
		//CSPin = cspin;
	}
	
	~FT_Transport_SPI(void){}//exit spi library
	void Init()
	{
		/* Initialize SPI library */
		//pinMode(CSPin, OUTPUT);
		//digitalWrite(CSPin, HIGH);    

		/* SPI library specific */
		//SPI.begin();
		
		///* handle due, yue, galileo and other hardware */
		//#if defined(__SAM3X8E__)
				//SPI.setClockDivider(4);//hardcoding for due board
		//#else	
				///* Other Arduino boards */
				//SPI.setClockDivider(SPI_CLOCK_DIV2);//for galileo this value should be fine
		//#endif	

		//SPI.setBitOrder(MSBFIRST);
		//SPI.setDataMode(SPI_MODE0);
		
		struct spi_config config;
		struct spi_slave_inst_config slave_config;

		

		spi_get_config_defaults(&config);
		config.mode = SPI_MODE_MASTER;
		config.mux_setting = FT_SPI_PINMUX_SETTING;
		config.pinmux_pad0 = FT_SPI_PINMUX_PAD0;
		config.pinmux_pad1 = FT_SPI_PINMUX_PAD1;
		config.pinmux_pad2 = FT_SPI_PINMUX_PAD2;
		config.pinmux_pad3 = FT_SPI_PINMUX_PAD3;
		config.mode_specific.master.baudrate = FT_SPI_CLOCKSPEED;
		config.transfer_mode = SPI_TRANSFER_MODE_0;
		status_code status = spi_init(&ft_spi_master, FT_SPI, &config);
		// check if module is already enabled
		if (status != STATUS_ERR_DENIED)	
		{
			spi_enable(&ft_spi_master);
		}else{
			ft_spi_master.mode = config.mode;
			ft_spi_master.hw = FT_SPI;
			ft_spi_master.receiver_enabled = true;
			
		}
		
		spi_slave_inst_get_config_defaults(&slave_config);
		slave_config.ss_pin = FT_SPI_SS_PIN;
		spi_attach_slave(&ft_spi_slave_instance, &slave_config);
		
		struct port_config pin;
		port_get_config_defaults(&pin);
		pin.direction = PORT_PIN_DIR_OUTPUT;

		//port_pin_set_config(FT_SPI_SS_PIN, &pin);
		port_pin_set_config(FT_PD_N_PIN, &pin);
		port_pin_set_output_level(FT_PD_N_PIN, true);
	}
	void Exit()
	{
		/* close the spi channel */
		//SPI.end();
		spi_disable(&ft_spi_master);
	}
	
	void ChangeClock(uint32_t ClockValue)
	{
		//
		///* For due it is straight forward, for others only a switch */
//#if defined(__SAM3X8E__)
		//SPI.setClockDivider((uint32_t)(84*1000000/ClockValue));//hardcoding for due board
//#else	
		///* Other Arduino boards */
		//if(ClockValue < 1000000)
			//SPI.setClockDivider(SPI_CLOCK_DIV32);//for galileo this value should be fine
		//else
			//SPI.setClockDivider(SPI_CLOCK_DIV2);//for galileo this value should be fine
//#endif			
	}

	/* APIs related to memory read & write/transport */
	void StartRead(uint32_t Addr)
	{
		//make sure the union array indexes are modified for big endian usecase
		union
		{
			uint32_t UUint32;
			uint8_t  A[4];
		};
		UUint32 = Addr;
		//digitalWrite(CSPin, LOW);
		//SPI.transfer(A[2]);
		//SPI.transfer(A[1]);
		//SPI.transfer(A[0]);
		//SPI.transfer(0x00);//dummy byte for read
		//UUint32 = UUint32 << 8;
		//spi_write_buffer_wait(&ft_spi_master, A, 4);
		
		//spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, true);
		//spi_write(&ft_spi_master,A[2]);
		//spi_write(&ft_spi_master,A[1]);
		//spi_write(&ft_spi_master,A[0]);
		//spi_write(&ft_spi_master,0x00);
		
		uint8_t hcmd[4];
		hcmd[0] = (Addr >> 16);
		hcmd[1] = (Addr >> 8);
		hcmd[2] = Addr & 0xff;
		hcmd[3] = 0x00;				//<-- dummy
		
		spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, true);
		spi_write_buffer_wait(&ft_spi_master, hcmd, 4);
	}
	void StartWrite(uint32_t Addr)
	{
		union
		{
			uint32_t UUint32;
			uint8_t  A[4];
		};
		UUint32 = Addr;
		//digitalWrite(CSPin, LOW);
		//SPI.transfer(A[2] | 0x80);
		//SPI.transfer(A[1]);
		//SPI.transfer(A[0]);
		//A[2] = A[2] | 0x80;		// this means a write operation for FT800 chip
		//UUint32 = UUint32 << 8;
		//spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, true);
		////spi_write_buffer_wait(&ft_spi_master, A, 4);
		//spi_write(&ft_spi_master,A[2]);
		//spi_write(&ft_spi_master,A[1]);
		//spi_write(&ft_spi_master,A[0]);
		//uint8_t hcmd[3];
		//hcmd[0] = (0x80|Addr >> 16);
		//hcmd[1] = (Addr >> 8);
		//hcmd[2] = Addr & 0xff;
		
		//uint16_t ReadByte;
		//uint16_t WriteByte;
		//
		//spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, true);
		//WriteByte = (uint16_t) (A[2] | 0x80);
		//spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		//WriteByte = (uint16_t) (A[1]);
		//spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		//WriteByte = (uint16_t) (A[0]);
		//spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);		
		////spi_write_buffer_wait(&ft_spi_master, hcmd, 3);
		uint8_t hcmd[3] = {0};
		hcmd[0] = (0x80|Addr >> 16);
		hcmd[1] = (Addr >> 8);
		hcmd[2] = Addr & 0xff;
		//hcmd[3] = 0;			// <-- dummy (not needed)
		spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, true);
		spi_write_buffer_wait(&ft_spi_master, hcmd, 3);
	}
	
	//Read a byte from Addr location
	uint8_t Read(uint32_t Addr)
	{
		//uint8_t ReadByte;
		StartRead(Addr);

		uint16_t ReadByte = 0xFF;
		uint16_t WriteByte = (uint16_t) 0x00;		// value
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		//A[0] = (uint8_t) ReadByte;

		EndTransfer();
		return ((uint8_t) ReadByte);
	}
	
	//read a short from Addr location
	uint16_t Read16(uint32_t Addr)
	{
		union
		{
			uint16_t UUint16;
			uint8_t  A[2];
		};
		///little endian read
		StartRead(Addr);

		uint16_t ReadByte = 0xFF;
		uint16_t WriteByte = (uint16_t) 0x00;		// value
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[0] = (uint8_t) ReadByte;
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[1] = (uint8_t) ReadByte;

		EndTransfer();
		return (UUint16);
	}
	//read a word from Addr location
	uint32_t Read32(uint32_t Addr)
	{
		union
		{
			uint32_t UUint32;
			uint8_t  A[4];
		};
		//little endian read
		StartRead(Addr);		
		//A[0] = SPI.transfer(0x00);
		//A[1] = SPI.transfer(0x00);		
		//A[2] = SPI.transfer(0x00);
		//A[3] = SPI.transfer(0x00);
		//uint16_t rx;
		//spi_read(&ft_spi_master,&rx); A[0] = rx;
		//spi_read(&ft_spi_master,&rx); A[1] = rx;
		//spi_read(&ft_spi_master,&rx); A[2] = rx;
		//spi_read(&ft_spi_master,&rx); A[3] = rx;
		//spi_read_buffer_wait(&ft_spi_master,A,4,0xFF);
		
		uint16_t ReadByte = 0xFF;
		uint16_t WriteByte = (uint16_t) 0x00;		// value
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[0] = (uint8_t) ReadByte;
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[1] = (uint8_t) ReadByte;
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[2] = (uint8_t) ReadByte;
		spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		A[3] = (uint8_t) ReadByte;
				
		EndTransfer();
		return (UUint32);
	}
	//read N bytes from Addr location
	void Read(uint32_t Addr, uint8_t *Src, uint32_t NBytes)
	{
		//uint32_t i;
		StartRead(Addr);
		//for(i=0;i<NBytes;i++)
			//*Src++ = SPI.transfer(0x00);
		//uint8_t txbuffer[2];
		//spi_transceive_buffer_wait(&ft_spi_master,txbuffer,&UUint16)
		spi_read_buffer_wait(&ft_spi_master,Src,NBytes,0x00);
		EndTransfer();
	}
	
	//write a byte to Addr location
	void Write(uint32_t Addr, uint8_t Value8)
	{	
		StartWrite(Addr);
		//SPI.transfer(Value8);
		uint16_t rxbyte;
		uint16_t txbyte = (uint16_t) Value8;
		//spi_write(&ft_spi_master,Value8);
		spi_transceive_wait(&ft_spi_master,txbyte,&rxbyte);
		EndTransfer();
	}
	//write a short to Addr location
	void Write16(uint32_t Addr, uint16_t Value16)
	{
		union
		{
			uint16_t UUint16;
			uint8_t  A[2];
		};
		UUint16 = Value16;
		///little endian read
		StartWrite(Addr);
		//SPI.transfer(A[0]);
		//SPI.transfer(A[1]);
		//spi_write_buffer_wait(&ft_spi_master,A,2);
		uint16_t WriteByte;
		uint16_t ReadByte;
		WriteByte = (uint16_t) A[0]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[1]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		EndTransfer();
	}	
	//write a word to Addr location
	void Write32(uint32_t Addr, uint32_t Value32)
	{
		union
		{
			uint32_t UUint32;
			uint8_t  A[4];
		};
		UUint32 = Value32;
		///little endian read
		StartWrite(Addr);
		//SPI.transfer(A[0]);
		//SPI.transfer(A[1]);		
		//SPI.transfer(A[2]);
		//SPI.transfer(A[3]);		
		//spi_write_buffer_wait(&ft_spi_master,A,4);
		uint16_t WriteByte;
		uint16_t ReadByte;
		WriteByte = (uint16_t) A[0]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[1]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[2]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[3]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		EndTransfer();
	}	
	
	void Write(uint32_t Addr, uint8_t *Src, uint32_t NBytes)
	{
		//uint32_t i;
		StartWrite(Addr);
		//for(i=0;i<NBytes;i++)
			//SPI.transfer(*Src++);
		spi_write_buffer_wait(&ft_spi_master,Src,NBytes);
		EndTransfer();
	}
	
	void Writefromflash(uint32_t Addr, const uint8_t *Src, uint32_t NBytes)
	{
		//uint32_t i;
		StartWrite(Addr);
		//for(i=0;i<NBytes;i++)
		//SPI.transfer(*Src++);
		spi_write_buffer_wait(&ft_spi_master,Src,NBytes);
		EndTransfer();
	}
	
	//void Writefromflash(uint32_t Addr, prog_uchar *Src, uint32_t NBytes)
	//{
		//uint32_t i;
		//StartWrite(Addr);
		////for(i=0;i<NBytes;i++)
		////{
			////SPI.transfer(pgm_read_byte_near(Src));
			////Src++;
		////}		
		//EndTransfer();
	//}
	
	//apis useful for performance via spi - write only functionality

	//assert CSpin and send write command
	//void StartTransfer(uint32_t Addr)
	//{
		//union
		//{
			//uint32_t UUint32;
			//uint8_t  A[4];
		//};
		//UUint32 = Addr;
		//digitalWrite(CSPin, LOW);
		//SPI.transfer(A[2] | 0x80);
		//SPI.transfer(A[1]);
		//SPI.transfer(A[0]);
	//}

	//de assert CSpin
	void EndTransfer(void)
	{
		spi_select_slave(&ft_spi_master, &ft_spi_slave_instance, false);
	}
	//transfer a single byte
	void Transfer(uint8_t Value8)
	{
		//SPI.transfer(Value8);
		//spi_write(&ft_spi_master,Value8);
		uint16_t WriteByte;
		uint16_t ReadByte;
		WriteByte = (uint16_t) Value8; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
	}
	//transfer 2 bytes
	void Transfer16(uint16_t Value16)
	{
		union
		{
			uint16_t UUint16;
			uint8_t  A[2];
		};
		UUint16 = Value16;
		//A[0] = SPI.transfer(A[0]);
		//A[1] = SPI.transfer(A[1]);
		//spi_write_buffer_wait(&ft_spi_master,A,2);
		uint16_t WriteByte;
		uint16_t ReadByte;
		WriteByte = (uint16_t) A[0]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[1]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		
	}
	//transfer 4 bytes
	void Transfer32(uint32_t Value32)
	{
		union
		{
			uint32_t UUint32;
			uint8_t  A[4];
		};
		UUint32 = Value32;		
		//SPI.transfer(A[0]);
		//SPI.transfer(A[1]);
		//SPI.transfer(A[2]);
		//SPI.transfer(A[3]);	
		//spi_write_buffer_wait(&ft_spi_master,A,4);
		uint16_t WriteByte;
		uint16_t ReadByte;
		WriteByte = (uint16_t) A[0]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[1]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[2]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
		WriteByte = (uint16_t) A[3]; spi_transceive_wait(&ft_spi_master,WriteByte,&ReadByte);
	}
	//transfer N bytes
	void Transfer(uint8_t *Buff,uint32_t NBytes)
	{
		//uint32_t i;
		//for(i=0;i<NBytes;i++)
		//{
			//SPI.transfer(*Buff++);
		//}
		spi_write_buffer_wait(&ft_spi_master,Buff,NBytes);
	}
};


#endif /* _FT_TRANSPORT_SPI_H_ */

