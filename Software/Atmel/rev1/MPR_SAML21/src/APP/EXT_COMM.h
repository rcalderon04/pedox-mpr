/* 
* EXT_COMM.h
*
* Created: 6/1/2016 6:25:15 PM
* Author: rcalderon
*/


#ifndef __EXT_COMM_H__
#define __EXT_COMM_H__

// From module: SERCOM Callback API
#include <sercom.h>
#include <sercom_interrupt.h>

// From module: SERCOM USART - Serial Communications (Callback APIs)
#include <usart.h>
#include <usart_interrupt.h>

#include "stdio_serial.h"
#include <string>
//#include "COMM.h"

//! [rx_buffer_var]
#define MAX_RX_BUFFER_LENGTH   100


//void usart_read_callback(struct usart_module *const usart_module);
//void usart_write_callback(struct usart_module *const usart_module);

class EXT_COMM
{
//variables
public:
	bool dataReady = false;
protected:
private:

//functions
public:
	EXT_COMM();
	~EXT_COMM();
	void begin(Sercom* sercom, usart_signal_mux_settings mux_setting, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint32_t baudrate,bool isSTDIO = false);
	
	//void write(std::string str);
	void write(const char *string);
	void write(char *string);
	void write(uint8_t *string);
	void configure_usart(Sercom* sercom, usart_signal_mux_settings mux_setting, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint32_t baudrate,bool isSTDIO);
	void configure_usart_callbacks(void);
	void configure_usart_callbacks(usart_callback_t (write_callback), usart_callback_t (read_callback));
	void asyc_read(void); 
	void asyc_read(void (*f));
	void asyc_read(uint16_t buffer_length);
	void asyc_read(volatile uint8_t *rxBuffer, uint16_t buffer_length = MAX_RX_BUFFER_LENGTH);
	
	static void usart_read_callback(struct usart_module *const usart_module);
	static void usart_write_callback(struct usart_module *const usart_module);
	
	//! [module_inst]
	struct usart_module usart_instance;
	
protected:
private:
	//EXT_COMM( const EXT_COMM &c );
	//EXT_COMM& operator=( const EXT_COMM &c );

}; //EXT_COMM

#endif //__EXT_COMM_H__
