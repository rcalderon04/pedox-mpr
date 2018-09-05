/**
 * \file
 *
 * \brief SAM L21 Xplained Pro board configuration.
 *
 * Copyright (c) 2014-2015 Atmel Corporation. All rights reserved.
 *
 * \asf_license_start
 *
 * \page License
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * 3. The name of Atmel may not be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * 4. This software may only be redistributed and used in connection with an
 *    Atmel microcontroller product.
 *
 * THIS SOFTWARE IS PROVIDED BY ATMEL "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
 * EXPRESSLY AND SPECIFICALLY DISCLAIMED. IN NO EVENT SHALL ATMEL BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 * \asf_license_stop
 *
 */
/*
 * Support and FAQ: visit <a href="http://www.atmel.com/design-support/">Atmel Support</a>
 */

#ifndef CONF_BOARD_H_INCLUDED
#define CONF_BOARD_H_INCLUDED

// SELECT ARCHITECTURE
#define		MPR_SYSTEM_ARCHITECTURE
//#define		LPR_SYSTEM_ARCHITECUTRE

// SELECT VERSION CONFIG
//#define MPR_VERSION_CONFIG				100
//#define MPR_VERSION_CONFIG				110
#define MPR_VERSION_CONFIG				111

/*****************************/
// MAKE SURE TO CONFIGURE PINOUT conf_pinout.h
/*****************************/

#if (MPR_VERSION_CONFIG == 100)
/* Deployed
	* oxygen sensor disabled
	* lower pressure settings
	* max pressure: 100psig
	* hysteresis: 90psig
*/

#define		MPR_VERSION					"1.0.0"
#define		SYSTEM_CONFIG				"IVL"
#define		OXGYEN_SENSOR_CONFIG		false
//#define		MPR_VERSION_CONFIG			100
#define		COMPRESSOR_OP_TEST			true		// true - disable minimum tank fill rate

#elif (MPR_VERSION_CONFIG == 110)
	/*
	* Philips build
	*/
#define		MPR_VERSION					"1.1.0"
#define		SYSTEM_CONFIG				"PHILIPS"
#define		OXGYEN_SENSOR_CONFIG		true
//#define		MPR_VERSION_CONFIG			110

#elif (MPR_VERSION_CONFIG == 111)

#define		MPR_VERSION					"1.1.1"
#define		SYSTEM_CONFIG				"PHILIPS"
#define		OXGYEN_SENSOR_CONFIG		true
//#define		MPR_VERSION_CONFIG			111
//#define		COMPRESSOR_OP_TEST			false		// true - disable minimum tank fill rate

#else

#endif





#endif /* CONF_BOARD_H_INCLUDED */
