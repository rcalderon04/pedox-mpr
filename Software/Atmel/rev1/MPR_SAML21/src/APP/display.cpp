/*
 * display.cpp
 *
 * Created: 2/9/2016 2:22:52 PM
 *  Author: rcalderon
 */ 


#include "display.h"
#include "extint.h"
#include "extint_callback.h"
#include "conf_extint.h"
//#include "FT_VM800P43_50.h"
#include "FT_VM800B35.h"

//#include "AppData.h"

#define delay(millis) delay_ms(millis)

// Display Class instances
// Low level driver
FT800IMPL_SPI FTImpl(FT_CS_PIN,FT_PD_N_PIN,FT_INT_PIN);
// Screen application classes
// HOME SCREEN
SCREEN_HOME_FULL LPR_HOME_SCREEN = SCREEN_HOME_FULL();
SCREEN_HOME_SIMPLE LPR_SIMPLE_HOME_SCREEN = SCREEN_HOME_SIMPLE();
SCREEN_SETTINGS LPR_SETTINGS_SCREEN = SCREEN_SETTINGS();
SCREEN_CLOCKSET LPR_CLOCKSET_SCREEN = SCREEN_CLOCKSET();
SCREEN_LOWPOWER LPR_LOWPOWER_SCREEN = SCREEN_LOWPOWER();
SCREEN_KEYPAD_SET LPR_SETRES_SCREEN = SCREEN_KEYPAD_SET();


// Active Screen
DISP_SCREEN *ACTIVE_SCREEN; //= &LPR_HOME_SCREEN;
DISP_SCREEN *ACTIVE_HOME_SCREEN;// = &LPR_HOME_SCREEN;

// Macros
#define SET_COLOR_BRIGHT_GREEN					FTImpl.ColorRGB(0,255,0);
#define SET_COLOR_RED							FTImpl.ColorRGB(255,15,7);

#define LED_MAX									128
#define LED_MIN									0
#define SET_BACKLIGHT(x)						(uint8_t)(LED_MAX/100 * x)		

extern APP_DATA data;
extern DS3232RTC dsRTC;

//display_state_t GUI_STATE;


// EASY MACROS, TO MORE DIRECTLY USE SCREEN-EDITOR TOOL TO COMPOSE SCREENS
/*
#define cmd_dlstart()							FTImpl.DLStart()
#define cmd_text(x,y,font,options,string)		FTImpl.Cmd_Text(x,y,font,options,string)
#define cmd_button(x,y,w,h,font,options,string)	FTImpl.Cmd_Button(x,y,w,h,font,options,string)
#define cmd_fgcolor(value)						FTImpl.Cmd_FGColor(value)
#define cmd_gradcolor(value)					FTImpl.Cmd_GradColor(value)

#ifdef CLEAR_COLOR_RGB
#undef CLEAR_COLOR_RGB
#endif
#ifdef CLEAR
#undef CLEAR
#endif
#define CLEAR_COLOR_RGB(red,green,blue)			FTImpl.ClearColorRGB(red,green,blue)
#define CLEAR()									FTImpl.Clear()
*/

/* Api to bootup ft800, verify FT800 hardware and configure display/audio pins */
/* Returns 0 in case of success and 1 in case of failure */
int16_t BootupConfigure()
{
	uint32_t chipid = 0;
	
	FTImpl.Init(FT_DISPLAY_RESOLUTION);		//configure the display to the WQVGA

	delay(20);//for safer side
	//chipid = FTImpl.Read32(FT_ROM_CHIPID);
	//printf("Read Chip ID Code: 0x%08lx",chipid);	
	/* Identify the chip */
	
	/*
	if(FT800_CHIPID != chipid)
	{
		printf("<-- Did not match!\r\n");
		//printf(chipid,HEX);
		return 1;
	}
	*/
	//printf("<!-- FT800 found.\r\n");
	
	/* Set the Display & audio pins */
	FTImpl.SetDisplayEnablePin(FT_DISPENABLE_PIN);
	FTImpl.SetAudioEnablePin(FT_AUDIOENABLE_PIN);
	FTImpl.DisplayOn();
	//FTImpl.AudioOff();
	FTImpl.AudioOff();
	FTImpl.SetSoundVolume(0x08);

	/*Platform pressure sensitivity adjustment*/
	//FTImpl.Write16(REG_TOUCH_RZTHRESH,0xFFFF);
	
	/* Backlight */
	//FTImpl.Write(REG_PWM_DUTY,16);
	display_set_backlight(50);
	//LPR_SETTINGS_SCREEN.setBacklight(50);
	//FTImpl.Write(REG_PWM_DUTY,SET_BACKLIGHT(50));
	
	// Set Default Sensible Touchscreen Values
	/* 320x240
	 * configure touchscreen
	 * values generated from calibration feature of VM800
	*/
	
	FTImpl.Write32(REG_TOUCH_TRANSFORM_A,0x0000552e);
	FTImpl.Write32(REG_TOUCH_TRANSFORM_B,0x00000067);
	FTImpl.Write32(REG_TOUCH_TRANSFORM_C,0xfffabcb0);
	FTImpl.Write32(REG_TOUCH_TRANSFORM_D,0x0000005d);
	FTImpl.Write32(REG_TOUCH_TRANSFORM_E,0xffffb9c9);
	FTImpl.Write32(REG_TOUCH_TRANSFORM_F,0x00fd6add);
	
	//display_calibrate();
	
	return 0;
}

void display_startup()
{
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,50);
	FTImpl.Clear();
	
	FTImpl.ColorRGB(255,255,255); // text color
	FTImpl.Cmd_Text(160,50,28, 1536, "Intellectual Ventures Laboratory");
	FTImpl.Cmd_Text(159,89,27, 1536, "Pediatric Oxygen");
	FTImpl.Cmd_Text(120,175,26, 1536, "Software Build "  __DATE__ "" __TIME__);
	FTImpl.DLEnd();//end the display list
	FTImpl.Finish();//render the display list and wait for the completion of the DL

}

void display_helloworld()	{
	//FTImpl.Cmd_Logo();
	//while(FTImpl.CheckLogo() != FT_GE_FINISHED)	{
		//printf("Waiting for FTDI logo to finish...");
	//}
	//delay_ms(10000);
	
	FTImpl.DLStart();
	FTImpl.ClearColorRGB(0x25,0x00,0x00);
	FTImpl.Clear();
	FTImpl.Cmd_Text(240,120,31,FT_OPT_CENTERX,"MUFFIN SCREEN");
	FTImpl.DLEnd();
	FTImpl.Finish();
	
	
	delay_ms(1000);
	
	
	FTImpl.DLStart();
	FTImpl.ClearColorRGB(0x00,0x00,0x00);
	FTImpl.Clear();
	FTImpl.ColorRGB(0,0,255);
	FTImpl.Cmd_Text(240,120,31,FT_OPT_CENTERX,"BLUE MUFFIN");
	FTImpl.DLEnd();
	FTImpl.Finish();
	
	
	
}


void isr_display()	{
	static bool acceptNewTouch = true;
	static bool toogle = false;
	
	/* Introducing critical section to avoid problems due to attempting to update screen at same time. */
	cpu_irq_enter_critical();
//	taskENTER_CRITICAL();

	// clears interrupt
	uint8_t ireg = FTImpl.ReadIntReg();
	if(acceptNewTouch)	{
		//port_pin_toggle_output_level(FT_VM800_LED_PIN);
		
		//LED_On(LED1);
		//printf("~-~-~-~-~- DISPLAY ISR: Register 0x%0xd ",ireg);
		if(ireg & FT_INT_TOUCH)	{
			printf("TOUCH.\r\n ");
			//toogle = !toogle;
			//setDisplayPowerState(toogle);
		}
		sTagXY coorddata;
		FTImpl.GetTagXY(coorddata);
			
		if(ireg & FT_INT_TAG)	{
			//sTagXY coorddata;
			FTImpl.GetTagXY(coorddata);
			TOUCHSCREEN_INFO.touchNeedsProcessing = true;
			TOUCHSCREEN_INFO.tag = coorddata.tag;
			printf("TAG %d",TOUCHSCREEN_INFO.tag);
			// if TAG = 0, and LAST_TAG != 0, then a widget was just released, and LAST_TAG is the one that was pressed!!
			if((touchscreenTagReceiver != NULL) && (TOUCHSCREEN_INFO.tag == 0) && (LAST_TOUCHSCREEN_INFO.tag != 0) && (LAST_TOUCHSCREEN_INFO.tag != 255) )	{
				
				FTImpl.AudioOn();
				FTImpl.PlaySound(0xFF,FT_CLICK);
				
				// call the application's touchscreen TAG handler with the tag which was just released by the finger
				ACTIVE_SCREEN->ProcessIncomingTouch(LAST_TOUCHSCREEN_INFO.tag);
				
				//touchscreenTagReceiver(LAST_TOUCHSCREEN_INFO.tag);
			}//else {
			//	ACTIVE_SCREEN->ProcessIncomingTouch(LAST_TOUCHSCREEN_INFO.tag);
			//}
			LAST_TOUCHSCREEN_INFO = TOUCHSCREEN_INFO;
		}
		printf("\r\n");
		//port_pin_toggle_output_level(FT_VM800_LED_PIN);
		//LED_Off(LED1);
	}
	
	/* Introducing critical section to avoid buffer corruption. */
	cpu_irq_leave_critical();
//	taskEXIT_CRITICAL();
	FTImpl.StopSound();
	FTImpl.AudioOff();
}

void ledCallback()
{
	// clears interrupt
	uint8_t ireg = FTImpl.ReadIntReg();
	
	port_pin_toggle_output_level(FT_VM800_LED_PIN);
}

void RegisterForTouches(void)	
{
	extint_register_callback(isr_display, FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
	extint_chan_enable_callback(FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
}

void UnregisterForTouches(void)	
{
	extint_unregister_callback(isr_display,FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
	extint_chan_disable_callback(FT_VM800_INTERRUPT, EXTINT_CALLBACK_TYPE_DETECT);
}

void setDisplayPowerState(bool state) 
{
	if (state){
		FTImpl.DisplayOn();
		display_set_backlight(50);
	}else {
		FTImpl.DisplayOff();
		display_set_backlight(0);
	}
}

void ConfigTouchInterrupt(void)	{

	// configure EXT for INT PIN of display
	struct extint_chan_conf config_extint_chan;
	extint_chan_get_config_defaults(&config_extint_chan);
	
	config_extint_chan.gpio_pin = FT_VM800_INTERRUPT_PIN;
	config_extint_chan.gpio_pin_mux = FT_VM800_PINMUX;
	config_extint_chan.gpio_pin_pull = EXTINT_PULL_UP;
	config_extint_chan.detection_criteria = EXTINT_DETECT_FALLING;
	config_extint_chan.enable_async_edge_detection = true;

	extint_chan_set_config(FT_VM800_INTERRUPT, &config_extint_chan);
	
	// Enable FT800 interrupt pin
	volatile uint8_t iflag = FTImpl.ReadIntReg();
	volatile uint8_t iflag2 = FTImpl.ReadIntReg();
	UNUSED(iflag);
	UNUSED(iflag2);
	//FTImpl.EnableInterrupts(1, FT_INT_TOUCH + FT_INT_TAG );
	FTImpl.EnableInterrupts(1, FT_INT_TOUCH + FT_INT_TAG );
	
	// Touchscreen handler function point, set to VOID
	//touchscreenTagReceiver = NULL;
	
	// Register
	RegisterForTouches();
	
	//setDisplayPowerState(false);
}

void display_init(void)
{
	printf("Running BootupConfigure()\r\n");
	BootupConfigure();
	printf("Finished BootupConfigure()\r\n");
		
//	display_touchcalibrate();
	
	//display_calibrate();
		
	ConfigTouchInterrupt();
	printf("Finished Touch Interrupt()\r\n");
	display_startup();
	printf("Startup Display()\r\n");
	delay_ms(1000);
	
	//ACTIVE_HOME_SCREEN = &LPR_HOME_SCREEN;
	//setActiveScreen(ACTIVE_HOME_SCREEN);
	//ACTIVE_SCREEN->Show();

	setActiveScreen(&LPR_SIMPLE_HOME_SCREEN);
	ACTIVE_SCREEN->Show();
	ACTIVE_HOME_SCREEN = &LPR_SIMPLE_HOME_SCREEN;
	
	printf("Display Active\r\n");
	//display_home_full();

}

void taskResume_Display() 
/*
 * DISPLAY active screen, virtual method
 * SHOW() implimented by SCREEN_xxxxxx class members
 */
{
	ACTIVE_SCREEN->Show();
}

void setActiveScreen(DISP_SCREEN *activeScreen)
/*
 * set ACTIVE SCREEN, called within SCREEN_xxxxx class members
 *
 */
{
	ACTIVE_SCREEN = activeScreen;
}


void display_set_backlight(uint8_t value)
/*
 * set display backlight brightness
 * \value(in) - 0-100 duty cycle
 */
{
	if (value > 100) {value = 100;}
	if (value <= 0) {value = 0;}
		
	uint8_t backlight = SET_BACKLIGHT(value);
	FTImpl.Write(REG_PWM_DUTY,backlight);
	LPR_SETTINGS_SCREEN.backlight = backlight;
}	

/* Font specific macros */
#define Roboto_BoldCondensed_Size (19348)
#include "Roboto_BoldCondensed.h"
#include "LargeTemperatureFont.h"
void load_fonts(void)	{
	uint32_t fontaddr = FT_RAM_G;
	uint16_t blocklen = FT_FONT_TABLE_SIZE;
	uint8_t FontIdxTable[FT_FONT_TABLE_SIZE],*pbuff;//font index table
	
	pbuff = FontIdxTable;
	
	/* Copy the header from starting of the array into FT_RAM_G */
	FTImpl.Writefromflash(FT_RAM_G+1000,LargeTemperatureFont,sizeof(LargeTemperatureFont));	// metric block + bitmap data
	//FTImpl.Writefromflash(FT_RAM_G,Roboto_BoldCondensed,FT_FONT_TABLE_SIZE);
	/* update the address of the font data - last 4 bytes of the index table contains the font data address */
	//FTImpl.Write32(FT_RAM_G + FT_FONT_TABLE_SIZE - 4,1024);//FT_RAM_G + 1024 is the starting address of the font raw data, out of which first 32 characters are dummy
	/* download the custom font data - note that first 32 characters in ascii table are control commands and hence need to take care of offset */
	
	/* Next download the data at location 32*8*25 - skip the first 32 characters */
	/* each character is 8x25 bytes */
	//fontaddr = (FT_RAM_G + 1024+32*8*25);//make sure space is left at the starting of the buffer for first 32 characters
	//FTImpl.Writefromflash( fontaddr,&Roboto_BoldCondensed[FT_FONT_TABLE_SIZE],1L*(Roboto_BoldCondensed_Size - FT_FONT_TABLE_SIZE));
}
void display_sandbox()	{
	FTImpl.DLStart();
	FTImpl.ClearColorRGB(0x00,0x00,0x00);
	FTImpl.Clear();	
	
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(FT_DISPLAYWIDTH/2,FT_DISPLAYHEIGHT/2-100,31,FT_OPT_CENTERX,"Custom Font Below");
	
	FTImpl.BitmapHandle(7);
	FTImpl.BitmapSource(626);
	FTImpl.BitmapLayout(FT_L4,23,87);
	FTImpl.BitmapSize(FT_NEAREST,FT_BORDER,FT_BORDER,46,87);

	FTImpl.Cmd_SetFont(7, FT_RAM_G + 1000);
	
	FTImpl.Cmd_Text(FT_DISPLAYWIDTH/2,FT_DISPLAYHEIGHT/2,8,FT_OPT_CENTER,"3");
	
	FTImpl.DLEnd();//end the display list
	FTImpl.Finish();//render the display list and wait for the completion of the DL
		
	while(1)	{};
}

void display_spinner_waiting(void)
{
	FTImpl.DLStart();
	
	FTImpl.ClearColorRGB(0x00,0x00,0x00);
	FTImpl.Clear();
	
	FTImpl.ColorRGB(44, 117, 159);
	FTImpl.Cmd_Text(247, 21, 31, FT_OPT_RIGHTX, "Intellectual");
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Text(254, 20, 31, 0, "Ventures");
	FTImpl.Cmd_Text(240, 55, 31, FT_OPT_CENTERX, "Laboratory");
	FTImpl.ColorRGB(255, 255, 127);
	FTImpl.Cmd_Text(247, 117, 31, FT_OPT_CENTERX, "Please Wait...");
	FTImpl.ColorRGB(0, 0, 255);
	FTImpl.Cmd_Text(238, 246, 22, FT_OPT_CENTERX, "Software build " __DATE__ " " __TIME__);
	FTImpl.ColorRGB(255, 255, 255);
	FTImpl.Cmd_Spinner(240, 184, 1, 1);

	FTImpl.DLEnd();		//end the display list
	FTImpl.Finish();	//render the display list and wait for the completion of the DL
	
	
	//uint8_t Ptch = FT_MIDI_C_6;
	//uint8_t Snd = FT_PIANO;
	//FTImpl.PlaySound(0x65,(Ptch << 8) | Snd); // C8 MIDI note on xylophone
}


void display_engineering_toolbox()	{
	
/*
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,0);
	FTImpl.Clear(1,1,1);
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(240,25,31,FT_OPT_CENTER,"Engineering Toolbox");
	
	FTImpl.Tag(TAG_ENGRTOOLBOX_SETCLOCK);
	FTImpl.Cmd_Button(10,62,109,34,23,0,"Set Clock");
	
	FTImpl.Tag(TAG_BACKBUTTON);
	FTImpl.Cmd_Button(10,230,109,34,23,0,"Back");
	
	FTImpl.Tag(TAG_ENGRTOOLBOX_TOUCHCAL);
	FTImpl.Cmd_Button(127,62,109,34,21,0,"Calibrate Touch");
	
	
	
	FTImpl.Tag(TAG_UNDEFINED);		// back to 255 (no actionable tags)
	FTImpl.Cmd_Button(244,62,109,34,23,0,"Unused3");
	FTImpl.Tag(0);
	FTImpl.Cmd_Button(361,62,109,34,23,0,"Unused4");
	FTImpl.Display();
	FTImpl.Cmd_Swap();
	FTImpl.DLEnd();
	FTImpl.Finish();
*/
}

void display_calibrate()
{
	//uint8_t *pbuff;
	//uint32_t NumBytesGen = 0,TransMatrix[6];
	uint32_t TransMatrix[6];
	//uint16_t CurrWriteOffset = 0;

	FTImpl.DLStart();
	FTImpl.ClearColorRGB(64,64,64);
	FTImpl.Clear();
	FTImpl.ColorRGB(255, 255, 255);
	//FTImpl.ColorA(30);
	FTImpl.Cmd_Text((FT_DISPLAYWIDTH/2), (FT_DISPLAYHEIGHT/2), 30, FT_OPT_CENTER, "Please Tap on the dots");
	FTImpl.Cmd_Text((FT_DISPLAYWIDTH/2), (FT_DISPLAYHEIGHT/2)+30, 28, FT_OPT_CENTER, "to calibrate the display.");
	FTImpl.Cmd_Calibrate(0);
	FTImpl.Finish();	// Wait till coprocessor completes the operation
	
	//read all the 6 coefficients
	FTImpl.Read(REG_TOUCH_TRANSFORM_A,(uint8_t *) TransMatrix,4*6);
	printf("Touch screen transform values are:\r\n");
	printf("\tA=0x%08lx\r\n",TransMatrix[0]);
	printf("\tB=0x%08lx\r\n",TransMatrix[1]);
	printf("\tC=0x%08lx\r\n",TransMatrix[2]);
	printf("\tD=0x%08lx\r\n",TransMatrix[3]);
	printf("\tE=0x%08lx\r\n",TransMatrix[4]);
	printf("\tF=0x%08lx\r\n",TransMatrix[5]);

	FTImpl.DLStart();
	FTImpl.ClearColorRGB(64,64,64);
	FTImpl.Clear();
	FTImpl.ColorRGB(0, 0xFF, 0);
	FTImpl.Cmd_Text((FT_DISPLAYWIDTH/2), (FT_DISPLAYHEIGHT/2), 30, FT_OPT_CENTER, "Success!");
	FTImpl.DLEnd();//end the display list
	FTImpl.Finish();//render the display list and wait for the completion of the DL

	delay_ms(1000);
}

void display_touchcalibrate()	{
	
	uint32_t TransMatrix[6];
	
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(90,90,90);
	FTImpl.Clear();
	
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(240,128,30,FT_OPT_CENTER,"Please Tap on the Dots");
	FTImpl.Cmd_Text(240,158,28,FT_OPT_CENTER,"to calibrate the display.");
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	//FTImpl.Display();
	//FTImpl.Cmd_Swap();
	
	//FTImpl.DLEnd();
	//FTImpl.Finish();
	
	FTImpl.Cmd_Calibrate(0);
	
	FTImpl.Display();
	FTImpl.DLEnd();
	FTImpl.Finish();	// Wait till coprocessor completes the operation
	
	//read all the 6 coefficients
	FTImpl.Read(REG_TOUCH_TRANSFORM_A,(uint8_t *) TransMatrix,4*6);
	printf("Touch screen transform values are:\r\n");
	printf("\tA=0x%08lx\r\n",TransMatrix[0]);
	printf("\tB=0x%08lx\r\n",TransMatrix[1]);
	printf("\tC=0x%08lx\r\n",TransMatrix[2]);
	printf("\tD=0x%08lx\r\n",TransMatrix[3]);
	printf("\tE=0x%08lx\r\n",TransMatrix[4]);
	printf("\tF=0x%08lx\r\n",TransMatrix[5]);
	
	// -- BLOCK AND WAIT UNTIL DISPLAY IS DONE //	
}

void display_success()	{
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(170,255,127);
	FTImpl.Clear(1,1,1);
	FTImpl.ColorRGB(0,0,255);
	FTImpl.Cmd_Text(240,128,31,FT_OPT_CENTER,"SUCCESS!");
	FTImpl.Display();
	FTImpl.Cmd_Swap();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}

void display_refreshsensors(void)
{
	FTImpl.DLStart();
	//FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,0);
	FTImpl.Clear(1,1,1);
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(240,128,31,FT_OPT_CENTER,"Refreshing sensors...");
	FTImpl.Cmd_Spinner(240,160,3,0);
	FTImpl.Display();
	FTImpl.Cmd_Swap();
	
	FTImpl.DLEnd();
	FTImpl.Finish();
}

static uint8_t sk=0;
uint8_t Read_Keys()
{
	static uint8_t Read_tag=0,ret_tag=0,temp_tag=0;
	Read_tag = FTImpl.Read(REG_TOUCH_TAG);
	ret_tag = NULL;
	if(Read_tag!=NULL)								// Allow if the Key is released
	{
		if(temp_tag!=Read_tag)
		{
			temp_tag = Read_tag;
			sk = Read_tag;										// Load the Read tag to temp variable
		}
	}
	else
	{
		if(temp_tag!=0)
		{
			ret_tag = temp_tag;
			temp_tag = 0;
		}
		sk = 0;
	}
	return ret_tag;
}

void display_home_full()
{
	FTImpl.DLStart();
	FTImpl.Cmd_DLStart();
	FTImpl.ClearColorRGB(0,0,0);
	FTImpl.Clear();
	
	//	FTImpl.TagMask(0);
	
	FTImpl.SaveContext();
	FTImpl.ColorRGB(0,56,112);
	FTImpl.LineWidth(16);
	FTImpl.Begin(FT_RECTS);
	FTImpl.Vertex2f(32,1888);
	FTImpl.Vertex2f(5088,2736);
	FTImpl.End();
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	
	
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_BGColor(541065216);
	//FTImpl.TagMask(1);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_GUAGE);
	FTImpl.Cmd_Gauge(98,51,37,FT_OPT_NOBACK,5,5,0,200);
	//FTImpl.TagMask(0);
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.LineWidth(45);
	FTImpl.ColorRGB(0,56,112);
	FTImpl.Begin(FT_LINES);
	FTImpl.Vertex2f(0,2880);
	FTImpl.Vertex2f(5120,2880);
	FTImpl.End();
	
	
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	//	FTImpl.TagMask(1);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_GASREMAINING_NUM);
	FTImpl.Cmd_Number(213,47,31,FT_OPT_MONO|FT_OPT_CENTERY|FT_OPT_RIGHTX,0);
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(248,49,26,FT_OPT_CENTERX,"minutes");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_FGColor(946864128);
	FTImpl.Cmd_GradColor(1099511562240);
	//	FTImpl.TagMask(1);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_TO_SETTINGS);
	FTImpl.Cmd_Button(190,189,125,41,29,0,"Settings");
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	//	FTImpl.TagMask(1);
	FTImpl.Tag((uint8_t) TAG_MAIN_FUL_FLOWRATE_NUM);
	FTImpl.Cmd_Number(63,145,31,FT_OPT_CENTERY|FT_OPT_RIGHTX,(uint32_t)data.slpm_flow_rate);
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(49,99,26,FT_OPT_CENTERX,"SLPM");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	//	FTImpl.TagMask(1);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_PRESSURE_NUM);
	FTImpl.Cmd_Number(162,145,31,FT_OPT_SIGNED | FT_OPT_CENTER, data.psig_pressure_1);
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(162,99,26,FT_OPT_CENTERX,"PSIG");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.PointSize(144);
	
	if (data.ac_switch_status)
	{
		SET_COLOR_BRIGHT_GREEN;
		}else{
		SET_COLOR_RED;
	}
	//FTImpl.ColorRGB(255,15,7);
	//	FTImpl.TagMask(1);
	FTImpl.Begin(FT_POINTS);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_SWITCH_STATUS);
	FTImpl.Vertex2f(3600,2096);
	FTImpl.End();
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.PointSize(144);
	
	if (data.ac_line_status)
	{
		SET_COLOR_BRIGHT_GREEN;
		}else{
		SET_COLOR_RED;
	}
	
	//FTImpl.ColorRGB(255,15,7);
	//	FTImpl.TagMask(1);
	FTImpl.Begin(FT_POINTS);
	FTImpl.Tag((uint8_t) TAG_MAIN_FULL_POWER_STATUS);
	FTImpl.Vertex2f(3600,2480);
	FTImpl.End();
	//	FTImpl.TagMask(0);
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(274,155,23,FT_OPT_CENTER,"Power");
	FTImpl.RestoreContext();
	FTImpl.SaveContext();
	FTImpl.ColorRGB(255,255,255);
	FTImpl.Cmd_Text(274,131,23,FT_OPT_CENTER,"Switch");
	FTImpl.RestoreContext();
	FTImpl.Display();
	
	delay_ms(40);
	//FTImpl.Cmd_Swap();
	
	FTImpl.DLEnd();
	FTImpl.Finish();

	// update state variable
	//GUI_STATE = MAIN_FULL;
	}