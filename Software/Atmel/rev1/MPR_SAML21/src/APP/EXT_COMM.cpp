/* 
* EXT_COMM.cpp
*
* Created: 6/1/2016 6:25:15 PM
* Author: rcalderon
*/


#include "EXT_COMM.h"
#include "string.h"

volatile uint8_t rx_buffer[MAX_RX_BUFFER_LENGTH];

// default constructor
EXT_COMM::EXT_COMM()
{
} //EXT_COMM

// default destructor
EXT_COMM::~EXT_COMM()
{
} //~EXT_COMM

void EXT_COMM::begin(Sercom* sercom, usart_signal_mux_settings mux_setting, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint32_t baudrate, bool isSTDIO){
	configure_usart(sercom,mux_setting,pinmux_pad0,pinmux_pad1,baudrate, isSTDIO);
	//configure_usart_callbacks();
}

//! [setup]
void EXT_COMM::configure_usart(Sercom* sercom, usart_signal_mux_settings mux_setting, uint32_t pinmux_pad0, uint32_t pinmux_pad1,uint32_t baudrate,bool isSTDIO)
{
	//! [setup_config]
	struct usart_config config_usart;
	//! [setup_config]
	//! [setup_config_defaults]
	usart_get_config_defaults(&config_usart);
	//! [setup_config_defaults]

	//! [setup_change_config]
	config_usart.baudrate    = baudrate;
	config_usart.mux_setting = mux_setting;
	config_usart.pinmux_pad0 = pinmux_pad0;
	config_usart.pinmux_pad1 = pinmux_pad1;
	config_usart.pinmux_pad2 = PINMUX_UNUSED;
	config_usart.pinmux_pad3 = PINMUX_UNUSED;
	//! [setup_change_config]

	//! [setup_set_config]
	while (usart_init(&usart_instance,
		sercom, &config_usart) != STATUS_OK) {
	}
	//! [setup_set_config]

	if (isSTDIO) {
		stdio_serial_init(&usart_instance, sercom, &config_usart);
	}
	//! [setup_enable]
	usart_enable(&usart_instance);
	//! [setup_enable]
}

void EXT_COMM::configure_usart_callbacks(void)
{
	//! [setup_register_callbacks]
	usart_register_callback(&usart_instance,
		usart_write_callback, USART_CALLBACK_BUFFER_TRANSMITTED);
	usart_register_callback(&usart_instance,
		usart_read_callback, USART_CALLBACK_BUFFER_RECEIVED);
	//! [setup_register_callbacks]

	//! [setup_enable_callbacks]
	usart_enable_callback(&usart_instance, USART_CALLBACK_BUFFER_TRANSMITTED);
	usart_enable_callback(&usart_instance, USART_CALLBACK_BUFFER_RECEIVED);
	//! [setup_enable_callbacks]
}

void EXT_COMM::configure_usart_callbacks(usart_callback_t (write_callback), usart_callback_t (read_callback))
{
	//! [setup_register_callbacks]
	usart_register_callback(&usart_instance,
	write_callback, USART_CALLBACK_BUFFER_TRANSMITTED);
	usart_register_callback(&usart_instance,
	read_callback, USART_CALLBACK_BUFFER_RECEIVED);
	//! [setup_register_callbacks]

	//! [setup_enable_callbacks]
	usart_enable_callback(&usart_instance, USART_CALLBACK_BUFFER_TRANSMITTED);
	usart_enable_callback(&usart_instance, USART_CALLBACK_BUFFER_RECEIVED);
	//! [setup_enable_callbacks]
}
/*
void EXT_COMM::write(std::string str) {
	//uint8_t string[] = "Hello World!\r\n";
	// figure out SIZEOF for proper amount to send
	this->write(str.c_str());
	//const uint8_t * cbuff = static_cast<const uint8_t *>(str.c_str());
	//usart_write_buffer_wait(&usart_instance, cbuff, sizeof(cbuff));
}*/

void EXT_COMM::write(const char *string) { 
	// figure out SIZEOF for proper amount to send
	usart_write_buffer_wait(&usart_instance, (const uint8_t*)string, strlen(string));
}

void EXT_COMM::write(char *string) {
	//uint8_t string[] = "Hello World!\r\n";
	// figure out SIZEOF for proper amount to send
	usart_write_buffer_wait(&usart_instance, (uint8_t*)string, strlen(string));
}

void EXT_COMM::write(uint8_t *string) {
	usart_write_buffer_wait(&usart_instance, string, sizeof(string));
}

void EXT_COMM::asyc_read() 
/*
 * Asyc read, read callback issued once BUFFER is filled
*/
{
	usart_read_buffer_job(&usart_instance,
		(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
}

void EXT_COMM::asyc_read(void (*f)) 
/*
 * Asyc read, read callback issued once BUFFER is filled
*/
{
	//f(usart_instance);
	//usart_read_buffer_job(&usart_instance,
	//	(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
}

void EXT_COMM::asyc_read(uint16_t buffer_length = MAX_RX_BUFFER_LENGTH) 
/*
 * Asyc read, read callback issued once BUFFER is filled
*/
{
	usart_read_buffer_job(&usart_instance,
		(uint8_t *)rx_buffer, buffer_length);
}

void EXT_COMM::asyc_read(volatile uint8_t *rxBuffer, uint16_t buffer_length) 
/*
 * Asyc read, read callback issued once BUFFER is filled
*/
{
	usart_read_buffer_job(&usart_instance,
		(uint8_t *)rxBuffer, buffer_length);
}

void EXT_COMM::usart_read_callback(struct usart_module *const usart_module)
{
	
	//dataReady = true;
	
	usart_write_buffer_job(usart_module,
	(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
	
	//usart_write_buffer_job(&usart_instance,
	//(uint8_t *)rx_buffer, MAX_RX_BUFFER_LENGTH);
}

void EXT_COMM::usart_write_callback(struct usart_module *const usart_module)
{
	//port_pin_toggle_output_level(LED_0_PIN);
}