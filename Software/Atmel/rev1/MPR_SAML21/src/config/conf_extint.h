/**
 * \file
 *
 * \brief SAM External Interrupt Driver Configuration Header
 *
 * Copyright (C) 2013-2015 Atmel Corporation. All rights reserved.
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
#ifndef CONF_EXTINT_H_INCLUDED
#define CONF_EXTINT_H_INCLUDED

/*
#include "conf_pinout.h"
#include "conf_ft800.h"


#ifdef XPLAINED_SETUP

#define FT_VM800_INTERRUPT_PIN		FT_INT_PIN

#define FT_VM800_PINMUX				FT_INT_PINMUX 
#define FT_VM800_INTERRUPT			FT_INTERRUPT	
#define FT_VM800_LED_PIN			PIN_PB12

#define DS3232_INTERRUPT_PIN		PIN_PB07
#define DS3232_PINMUX				PINMUX_PB07A_EIC_EXTINT7
#define DS3232_INTERRUPT			7

#endif

#ifdef PEDOX_1A_PINOUT
// DISPLAY TOUCH INTERRUPT
#define FT_VM800_INTERRUPT_PIN		FT_INT_PIN

#define FT_VM800_PINMUX				FT_INT_PINMUX
#define FT_VM800_INTERRUPT			FT_INTERRUPT
#define FT_VM800_LED_PIN			PIN_PB12		// LED3

#define FT_VM800_PWRDWN_PIN			FT_PD_N_PIN

// RTC TRIGGER INTERRUPT
#define DS3232_INTERRUPT_PIN		PIN_PB06
#define DS3232_PINMUX				PINMUX_PB06A_EIC_EXTINT6
#define DS3232_INTERRUPT			6

// MID400 pins
#define VAC_PRE_INTERRUPT_PIN		PIN_PB14					// conflicts with VM800 interrupt, do not configure as interrupt
#define VAC_PRE_PINMUX				PINMUX_PB14A_EIC_EXTINT14
#define VAC_PRE_INTERRUPT			14


#define VAC_POST_INTERRUPT_PIN		PIN_PB15
#define VAC_POST_PINMUX				PINMUX_PB15A_EIC_EXTINT15
#define VAC_POST_INTERRUPT			15

#endif


#ifdef PEDOX_V2_SETUP
// DISPLAY TOUCH INTERRUPT
#define FT_VM800_INTERRUPT_PIN		FT_INT_PIN

#define FT_VM800_PINMUX				FT_INT_PINMUX
#define FT_VM800_INTERRUPT			FT_INTERRUPT
#define FT_VM800_LED_PIN			PIN_PB12		// LED3

#define FT_VM800_PWRDWN_PIN			FT_PD_N_PIN

// RTC TRIGGER INTERRUPT
#define DS3232_INTERRUPT_PIN		PIN_PB06
#define DS3232_PINMUX				PINMUX_PB06A_EIC_EXTINT6
#define DS3232_INTERRUPT			6

// MID400 pins
#define VAC_PRE_INTERRUPT_PIN		PIN_PA16
#define VAC_PRE_PINMUX				PINMUX_PA16A_EIC_EXTINT0
#define VAC_PRE_INTERRUPT			0


#define VAC_POST_INTERRUPT_PIN		PIN_PA27
#define VAC_POST_PINMUX				PINMUX_PA27A_EIC_EXTINT15
#define VAC_POST_INTERRUPT			15

#endif

#ifdef PEDOX_V1_SETUP

// DISPLAY TOUCH INTERRUPT
#define FT_VM800_INTERRUPT_PIN		FT_INT_PIN

#define FT_VM800_PINMUX				FT_INT_PINMUX
#define FT_VM800_INTERRUPT			FT_INTERRUPT
#define FT_VM800_LED_PIN			PIN_PB12

#define FT_VM800_PWRDWN_PIN			PIN_PA27

// RTC TRIGGER INTERRUPT
#define DS3232_INTERRUPT_PIN		PIN_PB06
#define DS3232_PINMUX				PINMUX_PB06A_EIC_EXTINT6
#define DS3232_INTERRUPT			6

// MID400 pins
#define VAC_PRE_INTERRUPT_PIN		PIN_PB14
#define VAC_PRE_PINMUX				PINMUX_PB14A_EIC_EXTINT14
#define VAC_PRE_INTERRUPT			14

#define VAC_POST_INTERRUPT_PIN		PIN_PB15
#define VAC_POST_PINMUX				PINMUX_PB15A_EIC_EXTINT15
#define VAC_POST_INTERRUPT			15


#endif
*/


/** 
 * Define which clock type is used to clock EIC peripheral:
 *     - EXTINT_CLK_GCLK
 *     - EXTINT_CLK_ULP32K
 *
 * EXTINT_CLK_ULP32K is available for SAM L21/C21.
 */
#define EXTINT_CLOCK_SELECTION   EXTINT_CLK_GCLK
 
/**
 * Define which GCLK source is used when selecting EXTINT_CLK_GCLK type.
 */
#if (EXTINT_CLOCK_SELECTION == EXTINT_CLK_GCLK)
#  define EXTINT_CLOCK_SOURCE      GCLK_GENERATOR_0
#endif

#endif
