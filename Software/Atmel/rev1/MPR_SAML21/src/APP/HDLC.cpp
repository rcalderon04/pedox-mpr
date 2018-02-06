/* 
* HDLC.cpp
*
* Created: 9/8/2016 2:11:27 PM
* Author: rcalderon
*/


#include "HDLC.h"

/* HDLC Asynchronous framing */
/* The frame boundary octet is 01111110, (7E in hexadecimal notation) */
#define FRAME_BOUNDARY_OCTET 0x7E

/* A "control escape octet", has the bit sequence '01111101', (7D hexadecimal) */
#define CONTROL_ESCAPE_OCTET 0x7D

/* If either of these two octets appears in the transmitted data, an escape octet is sent, */
/* followed by the original data octet with bit 5 inverted */
#define INVERT_OCTET 0x20

/* The frame check sequence (FCS) is a 16-bit CRC-CCITT */
/* AVR Libc CRC function is _crc_ccitt_update() */
/* Corresponding CRC function in Qt (www.qt.io) is qChecksum() */
#define CRC16_CCITT_INIT_VAL 0xFFFF
#define CRC32_CCITT_INIT_VAL 0xFFFFFFFF


#define CRC_LSB_IDX			4

/* 16bit low and high bytes copier */
#define low(x)    ((x) & 0xFF)
#define high(x)   (((x)>>8) & 0xFF)

#define low32(x)	((x) & 0xFFFF)
#define high32(x)	(((x)>>16) & 0xFFFF)

HDLC::HDLC (sendchar_type put_char, frame_handler_type hdlc_command_router, uint16_t max_frame_length) : sendchar_function(put_char), frame_handler(hdlc_command_router)
{
	this->frame_position = 0;
	this->max_frame_length = max_frame_length;
	this->receive_frame_buffer = (uint8_t *)malloc(max_frame_length+1); // char *ab = (char*)malloc(12);
	//this->frame_checksum = CRC16_CCITT_INIT_VAL;
	this->frame_checksum32 = CRC32_CCITT_INIT_VAL;
	this->escape_character = false;
}

/* Function to send a byte throug USART, I2C, SPI etc.*/
void HDLC::sendchar(uint8_t data)
{
	(*this->sendchar_function)(data);
}

/* Function to find valid HDLC frame from incoming data */
void HDLC::charReceiver(uint8_t data)
{
	/* FRAME FLAG */
	if(data == FRAME_BOUNDARY_OCTET)
	{
		if(this->escape_character == true)
		{
			this->escape_character = false;
		}
		/* If a valid frame is detected */
		//else if( (this->frame_position >= 2) &&
		//( this->frame_checksum32 == ((this->receive_frame_buffer[this->frame_position-1] << 8 ) | (this->receive_frame_buffer[this->frame_position-2] & 0xff)) ) )  // (msb << 8 ) | (lsb & 0xff)
		else if((this->frame_position >= CRC_LSB_IDX) &&
		( this->frame_checksum32 == ((this->receive_frame_buffer[this->frame_position-1] << 24 ) |  \
									(this->receive_frame_buffer[this->frame_position-2] << 16 ) | \ 
									 (this->receive_frame_buffer[this->frame_position-3] << 8) | \ 
									 (this->receive_frame_buffer[this->frame_position-4] & 0xFFFF) )) )
		{
			/* Call the user defined function and pass frame to it */
			//(*frame_handler)(receive_frame_buffer,(uint8_t)(this->frame_position-2));
			(*frame_handler)(receive_frame_buffer,(uint8_t)(this->frame_position-CRC_LSB_IDX));
		}
		this->frame_position = 0;
		//this->frame_checksum = CRC16_CCITT_INIT_VAL;
		this->frame_checksum32 = CRC32_CCITT_INIT_VAL;
		crc = CRC32_CCITT_INIT_VAL;
		return;
	}

	if(this->escape_character)
	{
		this->escape_character = false;
		data ^= INVERT_OCTET;
	}
	else if(data == CONTROL_ESCAPE_OCTET)
	{
		this->escape_character = true;
		return;
	}

	receive_frame_buffer[this->frame_position] = data;

	//if(this->frame_position-2 >= 0) {
	if(this->frame_position-CRC_LSB_IDX >= 0) {
		//uint8_t *ptr = receive_frame_buffer;//receive_frame_buffer[this->frame_position-2];
		uint8_t *ptr = &receive_frame_buffer[this->frame_position-CRC_LSB_IDX];
		//ptr += this->frame_position-2;
		//this->frame_checksum = _crc_ccitt_update(this->frame_checksum, receive_frame_buffer[this->frame_position-2]);
		crc32_recalculate(&receive_frame_buffer[this->frame_position-CRC_LSB_IDX], sizeof(receive_frame_buffer[this->frame_position-CRC_LSB_IDX]),&this->crc);
		this->frame_checksum32 = crc;
	}

	this->frame_position++;

	if(this->frame_position == this->max_frame_length)
	{
		this->frame_position = 0;
		//this->frame_checksum = CRC16_CCITT_INIT_VAL;
		this->frame_checksum32 = CRC32_CCITT_INIT_VAL;
	}
}

/* Wrap given data in HDLC frame and send it out byte at a time*/
void HDLC::frameDecode(const char *framebuffer, uint8_t frame_length)
{
	uint8_t data;
	//uint16_t fcs = CRC16_CCITT_INIT_VAL;
	uint32_t fcs32 = CRC32_CCITT_INIT_VAL;
	
	this->sendchar((uint8_t)FRAME_BOUNDARY_OCTET);

	while(frame_length)
	{
		crc32_calculate(framebuffer,sizeof(data),&this->crc);
		fcs32 = crc;
		data = *framebuffer++;
		//fcs = _crc_ccitt_update(fcs, data);

		
		if((data == CONTROL_ESCAPE_OCTET) || (data == FRAME_BOUNDARY_OCTET))
		{
			this->sendchar((uint8_t)CONTROL_ESCAPE_OCTET);
			data ^= INVERT_OCTET;
		}
		this->sendchar((uint8_t)data);
		frame_length--;
	}
	//data = low(fcs);
	data = low32(fcs32);
	if((data == CONTROL_ESCAPE_OCTET) || (data == FRAME_BOUNDARY_OCTET))
	{
		this->sendchar((uint8_t)CONTROL_ESCAPE_OCTET);
		data ^= (uint8_t)INVERT_OCTET;
	}
	this->sendchar((uint8_t)data);
	//data = high(fcs);
	data = high32(fcs32);
	if((data == CONTROL_ESCAPE_OCTET) || (data == FRAME_BOUNDARY_OCTET))
	{
		this->sendchar(CONTROL_ESCAPE_OCTET);
		data ^= INVERT_OCTET;
	}
	this->sendchar(data);
	this->sendchar(FRAME_BOUNDARY_OCTET);
}