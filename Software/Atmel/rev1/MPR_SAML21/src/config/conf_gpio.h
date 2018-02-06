/*
 * conf_gpio.h
 *
 * Created: 10/11/2016 3:50:33 PM
 *  Author: rcalderon
 */ 


#ifndef CONF_GPIO_H_
#define CONF_GPIO_H_

#ifdef PEDOX_1A_PINOUT
#define CONF_PWM_MODULE_1				TCC1
#define CONF_PWM_CHANNEL_0				0
#define CONF_PWM_OUTPUT					0

#define CONF_PWM_MODULE_2				TCC2
#define CONF_PWM_MODULE_0				TCC0

#define CONF_PWM_OUT_MUX				MUX_PB10F_TCC0_WO4

#define CONF_BUZZ_OUT_MUX				MUX_PA12E_TCC2_WO0
#define BUZZER_CTRL_PIN					PIN_PA12
#define BUZZER_CTRL_DIR					PORT_PIN_DIR_OUTPUT


#define SOL0							PIN_PA27
#define SOL1							PIN_PB30
#define SOL2							PIN_PB31
#define SOL3							PIN_PA03
#define SOL4							PIN_PB04
#define SOL5							PIN_PB05

#define SSR0							PIN_PA24
#define SSR1							PIN_PA25
#define SSR2							PIN_PB22
#define SSR3							PIN_PB23

#define EXT2_IOXPLAINED_LED				PIN_PB12
#define LED3							PIN_PB12
#define LED2							PIN_PB11
#define LED1							PIN_PB10

#define O2_ADC_CH						15
#define P0_ADC_CH						18
#define P1_ADC_CH						19
#define L0_ADC_CH						8
#define L1_ADC_CH						9
#define L2_ADC_CH						10
#define L3_ADC_CH						11

//#define AIRSEP_ALARM_CTRL_PIN			PIN_PA10E_TCC1_WO0
//#define CONF_PWM_OUT_MUX				MUX_PA10E_TCC1_WO0

//#define AIRSEP_O2_ALARM_SENSE_PIN		PIN_PA11
//#define AIRSEP_O2_ALARM_SENSE_DIR		PORT_PIN_DIR_INPUT

#endif

#ifdef PEDOX_V2_SETUP
#define CONF_PWM_MODULE_1				TCC1
#define CONF_PWM_CHANNEL_0				0
#define CONF_PWM_OUTPUT					0

#define CONF_PWM_MODULE_2				TCC2
#define CONF_PWM_MODULE_0				TCC0

#define CONF_PWM_OUT_MUX				MUX_PB10F_TCC0_WO4

#define CONF_BUZZ_OUT_MUX				MUX_PA12E_TCC2_WO0
#define BUZZER_CTRL_PIN					PIN_PA12
#define BUZZER_CTRL_DIR					PORT_PIN_DIR_OUTPUT


#define SOL0							PIN_PB15
//#define SOL1
#define SOL2							PIN_PB31
#define SOL3							PIN_PA03
#define SOL4							PIN_PB04
#define SOL5							PIN_PB05

#define SSR0							PIN_PA24
#define SSR1							PIN_PA25
#define SSR2							PIN_PB22
#define SSR3							PIN_PB23

#define EXT2_IOXPLAINED_LED				PIN_PB12
#define LED3							PIN_PB13
#define LED2							PIN_PB10
#define LED1							PIN_PB12

#define O2_ADC_CH						15
#define P0_ADC_CH						8
#define P1_ADC_CH						9
#define L0_ADC_CH						18
#define L1_ADC_CH						19
#define L2_I_ADC_CH						10
#define L3_I_ADC_CH						11

//#define AIRSEP_ALARM_CTRL_PIN			PIN_PA10E_TCC1_WO0
//#define CONF_PWM_OUT_MUX				MUX_PA10E_TCC1_WO0

//#define AIRSEP_O2_ALARM_SENSE_PIN		PIN_PA11
//#define AIRSEP_O2_ALARM_SENSE_DIR		PORT_PIN_DIR_INPUT

#endif

#ifdef PEDOX_V1_SETUP

//#define AIRSEP_ALARM_CTRL_PIN		PIN_PB05
//#define AIRSEP_ALARM_CTRL_DIR		PORT_PIN_DIR_OUTPUT

#define CONF_PWM_MODULE_1				TCC1
#define CONF_PWM_CHANNEL_0				0
#define CONF_PWM_OUTPUT					0
#define AIRSEP_ALARM_CTRL_PIN			PIN_PA10E_TCC1_WO0
#define CONF_PWM_OUT_MUX				MUX_PA10E_TCC1_WO0

#define AIRSEP_O2_ALARM_SENSE_PIN		PIN_PA11
#define AIRSEP_O2_ALARM_SENSE_DIR		PORT_PIN_DIR_INPUT

#define EXT2_IOXPLAINED_LED				PIN_PB12
#define LED3							PIN_PB13
#define LED2							PIN_PB10
#define LED1							PIN_PB12

#endif // PEDOX_V1_SETUP



#endif /* CONF_GPIO_H_ */