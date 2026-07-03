#include "led_control.h"
#include "mode_handler.h"
#include "adc_sensor.h"


uint32_t depthModeStartTime = 0;
uint8_t depthModeActive = 0;
uint8_t depthModeTimerExpired = 0;



uint8_t check_level;

uint8_t var;
uint8_t ld = 0;
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim14;
extern TIM_HandleTypeDef htim15;
extern TIM_HandleTypeDef htim16;

extern uint8_t depthMode;

extern ColorMode prevColorMode;

extern uint8_t state_change_flag;
const int32_t intensitydepth[3] = {40, 65, 90};


const int32_t intensityTable[3][10] = {
	{55, 58, 61, 64, 67, 70, 73, 75, 78, 80}, // Cool White
	{55, 58, 61, 64, 67, 70, 73, 75, 78, 80}, // Warm White
	{53, 55, 57, 59, 61, 63, 65, 67, 68, 70}  // Neutral White
};

// Intensity table for green light (1 to 10 levels)
const int32_t greenIntensityTable[10] = {30, 36, 42, 48, 54, 60, 66, 72, 78, 90};

// Intensity table for red light (1 to 10 levels)
const int32_t redIntensityTable[10] = {24, 30, 36, 40, 46, 52, 58, 64, 70, 76};


static ColorMode currentColorMode = COOL_WHITE;
static int currentIntensityLevel = 5;
static int activeSensor = -1; // -1 means no sensor is active


void initializeLEDs(void) {

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
	/* inner port_IP1*/+
	HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim14, TIM_CHANNEL_1);

	/* outer port_OP2*/
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
	/* Outer port_OP1*/
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);

	/* RED AND GREEN port*/
	HAL_TIM_PWM_Start(&htim15, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim15, TIM_CHANNEL_2);

    // Set default states
    lampState = 1; // Lamp on
    endoMode = 0;  // Endo mode off
    currentColorMode = NEUTRAL_WHITE; // Default color mode
    currentIntensityLevel = 9; // Default intensity level


    setColorMode(NEUTRAL_WHITE,2);

//    setLEDIntensity(green_light, 5);
//    setLEDIntensity(red_light, 5);

    setLEDIntensity(green_light, greenIntensityTable[0]); // 95
    setLEDIntensity(red_light, redIntensityTable[0]);     // 95



    // Smoothly transition all LEDs to full brightness
//    for (int port = inner_port1_warm; port <= outer_port3_white; port++) {
//        smoothSetLEDIntensity(port, 0, intensityTable[currentColorMode][currentIntensityLevel - 1], 5); // Step delay of 5 ms
//    }
//
//    // Initialize red and green lig o"
//    smoothSetLEDIntensity(red_light, 0, 0, 5);

    // Additional hardware-specific initialization
    // For example, configuring timers, setting GPIOs, etc.
}
void led_pwm_setvalue(int _channel, int32_t value) {
	value = 100-value;
    switch (_channel) {
        case inner_port1_warm:
            TIM16->CCR1 = value;
            break;
        case inner_port1_white:
            TIM14->CCR1 = value;
            break;
        case outer_port1_warm:
            TIM3->CCR3 = value;
            break;
        case outer_port1_white:
            TIM3->CCR4 = value;
            break;
        case outer_port2_warm:
            TIM1->CCR4 = value;
            break;
        case outer_port2_white:
            TIM1->CCR3 = value;
            break;
        case outer_port3_warm:
            TIM1->CCR2 = value;
            break;
        case outer_port3_white:
            TIM1->CCR1 = value;
            break;
        case green_light:
            TIM15->CCR2 = value;
            break;
        case red_light:
            TIM15->CCR1 = value;
            break;
        default:
            break;
    }
}






void setLEDIntensity(int port, int32_t intensity) {
    if (port == ALL_PORTS) {
        led_pwm_setvalue(inner_port1_warm, intensity);
        led_pwm_setvalue(inner_port1_white, intensity);
        led_pwm_setvalue(outer_port1_warm, intensity);
        led_pwm_setvalue(outer_port1_white, intensity);
        led_pwm_setvalue(outer_port2_warm, intensity);
        led_pwm_setvalue(outer_port2_white, intensity);
        led_pwm_setvalue(outer_port3_warm, intensity);
        led_pwm_setvalue(outer_port3_white, intensity);
    } else {
        led_pwm_setvalue(port, intensity);
    }
}
void setFieldIntensity(FieldType mode) {
	int32_t intensityValue;
	if (fieldmode) {
	    if (mode == small) {
	      //    		focusValue = 2;
	      intensityValue = intensitydepth[small - 1];
	    }
	    if (mode == medium) {
	      //    		focusValue = 5;
	      intensityValue = intensitydepth[medium - 1];
	    }
	    if (mode == large) {
	      //    		focusValue = 9;
	      intensityValue = intensitydepth[large - 1];
	    }
//    	int32_t intensityValue = intensityTable[NEUTRAL_WHITE][focusValue];

		setLEDIntensity(inner_port1_white, intensityValue);
		setLEDIntensity(inner_port1_warm, intensityValue);
		setLEDIntensity(outer_port1_white, intensityValue);
		setLEDIntensity(outer_port1_warm, intensityValue);
		setLEDIntensity(outer_port2_white, intensityValue);
		setLEDIntensity(outer_port2_warm, intensityValue);
		setLEDIntensity(outer_port3_white, intensityValue);
		setLEDIntensity(outer_port3_warm, intensityValue);
    }

}

int32_t getIntensityLevel(int level) {
    if (level < 1 || level > 10) return 0;
    return intensityLevels[level - 1];
}


void handleSensorInput(void)
{
int low_inten =35;
int x = 2;


	if(lampState == 0)
	{
		return;
	}
    if (state_change_flag) {
        activeSensor = -1; // Reset active sensor
        for (int i = 0; i < 3; i++) {
            if (currentState[i] == 1) {
                activeSensor = i + 1; // Set active sensor (1-indexed)
                break;
            }
        }
        state_change_flag = 0; // Reset the flag
    }

    if (activeSensor != -1 ) {

    	check_level = prevIntensity + x;
    	if(check_level >=9)
    	{
    		prevIntensity =prevIntensity-x;
    	}
        for (int i = 0; i < 3; i++) {
            if ((i + 1) == activeSensor) {
                if (currentColorMode == COOL_WHITE) {
                    setLEDIntensity(outer_port1_white + i * 2, low_inten); // Intensity level 2
                    setLEDIntensity(outer_port1_warm + i * 2, 0); // Turn off warm
                } else if (currentColorMode == WARM_WHITE) {
                    setLEDIntensity(outer_port1_warm + i * 2, low_inten); // Intensity level 2
                    setLEDIntensity(outer_port1_white + i * 2, 0); // Turn off cool
                } else if (currentColorMode == NEUTRAL_WHITE) {
                    setLEDIntensity(outer_port1_white + i * 2, low_inten);
                    setLEDIntensity(outer_port1_warm + i * 2, low_inten);
                }
            } else {
                if (currentColorMode == COOL_WHITE) {
                    setLEDIntensity(outer_port1_white + i * 2, intensityTable[COOL_WHITE][prevIntensity + x]); // Intensity level 10
                    setLEDIntensity(outer_port1_warm + i * 2, 0); // Turn off warm
                } else if (currentColorMode == WARM_WHITE) {
                    setLEDIntensity(outer_port1_warm + i * 2, intensityTable[WARM_WHITE][prevIntensity + x]); // Intensity level 10
                    setLEDIntensity(outer_port1_white + i * 2, 0); // Turn off cool
                } else if (currentColorMode == NEUTRAL_WHITE) {
                    setLEDIntensity(outer_port1_white + i * 2, intensityTable[NEUTRAL_WHITE][prevIntensity + x]);
                    setLEDIntensity(outer_port1_warm + i * 2, intensityTable[NEUTRAL_WHITE][prevIntensity + x]);
                }
            }
        }
    } else {
        setColorMode(currentColorMode, currentIntensityLevel); // Restore previous settings
    }
}

void setColorMode(ColorMode mode, int level) {


    currentColorMode = mode; // Update current color mode
    currentIntensityLevel = level; // Update current intensity level

    int32_t intensityValue = intensityTable[mode][level - 1];
    if (mode == COOL_WHITE) {
        setLEDIntensity(inner_port1_white, intensityValue);
        setLEDIntensity(outer_port1_white, intensityValue);
        setLEDIntensity(outer_port2_white, intensityValue);
        setLEDIntensity(outer_port3_white, intensityValue);

        setLEDIntensity(inner_port1_warm, 0);
        setLEDIntensity(outer_port1_warm, 0);
        setLEDIntensity(outer_port2_warm, 0);
        setLEDIntensity(outer_port3_warm, 0);
    } else if (mode == WARM_WHITE) {
        setLEDIntensity(inner_port1_warm, intensityValue);
        setLEDIntensity(outer_port1_warm, intensityValue);
        setLEDIntensity(outer_port2_warm, intensityValue);
        setLEDIntensity(outer_port3_warm, intensityValue);

        setLEDIntensity(inner_port1_white, 0);
        setLEDIntensity(outer_port1_white, 0);
        setLEDIntensity(outer_port2_white, 0);
        setLEDIntensity(outer_port3_white, 0);
    } else if (mode == NEUTRAL_WHITE) {
        setLEDIntensity(inner_port1_white, intensityValue);
        setLEDIntensity(inner_port1_warm, intensityValue);
        setLEDIntensity(outer_port1_white, intensityValue);
        setLEDIntensity(outer_port1_warm, intensityValue);
        setLEDIntensity(outer_port2_white, intensityValue);
        setLEDIntensity(outer_port2_warm, intensityValue);
        setLEDIntensity(outer_port3_white, intensityValue);
        setLEDIntensity(outer_port3_warm, intensityValue);
    }
}

void setColorModeToEndo(ColorMode mode, int level) {
    currentColorMode = mode; // Update current color mode
    currentIntensityLevel = level; // Update current intensity level

    int32_t intensityValue = intensityTable[mode][level - 1];
    if (mode == COOL_WHITE) {
        setLEDIntensity(inner_port1_white, intensityValue);
        setLEDIntensity(inner_port1_warm, 0); // Turn off warm for cool mode
    } else if (mode == WARM_WHITE) {
        setLEDIntensity(inner_port1_warm, intensityValue);
        setLEDIntensity(inner_port1_white, 0); // Turn off cool for warm mode
    } else if (mode == NEUTRAL_WHITE) {
        setLEDIntensity(inner_port1_white, intensityValue);
        setLEDIntensity(inner_port1_warm, intensityValue);
    }
    setLEDIntensity(outer_port1_warm, 0);
    setLEDIntensity(outer_port1_white, 0);
    setLEDIntensity(outer_port2_warm, 0);
    setLEDIntensity(outer_port2_white, 0);
    setLEDIntensity(outer_port3_warm, 0);
    setLEDIntensity(outer_port3_white, 0);
}


void lampOn(void)
{

		ld = 99;

	uint8_t  depthIntensityLevel = intensitydepth[2];

	if(depthMode)
	{
		ld = 80;

		setLEDIntensity(inner_port1_white, depthIntensityLevel);
		setLEDIntensity(inner_port1_warm, depthIntensityLevel);
		setLEDIntensity(outer_port1_white, depthIntensityLevel);
		setLEDIntensity(outer_port1_warm, depthIntensityLevel);
		setLEDIntensity(outer_port2_white, depthIntensityLevel);
		setLEDIntensity(outer_port2_warm, depthIntensityLevel);
		setLEDIntensity(outer_port3_white, depthIntensityLevel);
		setLEDIntensity(outer_port3_warm, depthIntensityLevel);
		setLEDIntensity(inner_port1_white, depthIntensityLevel);
		setLEDIntensity(inner_port1_warm, depthIntensityLevel);
	}
	else
	{
		 if(fieldmode)
		 {
			 if (prvFocusMode == small)
			 {
				 ld = 91;
				 depthIntensityLevel = intensitydepth[0];
			 }
			 else if(prvFocusMode == medium)
			 {
				 ld =92;
				    depthIntensityLevel = intensitydepth[1];
			 }
			 else
			 {
				 ld = 93;
				 	 depthIntensityLevel = intensitydepth[2];

			 }
				setLEDIntensity(inner_port1_white, depthIntensityLevel);
				setLEDIntensity(inner_port1_warm, depthIntensityLevel);
				setLEDIntensity(outer_port1_white, depthIntensityLevel);
				setLEDIntensity(outer_port1_warm, depthIntensityLevel);
				setLEDIntensity(outer_port2_white, depthIntensityLevel);
				setLEDIntensity(outer_port2_warm, depthIntensityLevel);
				setLEDIntensity(outer_port3_white, depthIntensityLevel);
				setLEDIntensity(outer_port3_warm, depthIntensityLevel);
				setLEDIntensity(inner_port1_white, depthIntensityLevel);
				setLEDIntensity(inner_port1_warm, depthIntensityLevel);


		 }
		 else
		 {
			 ld = 70;
			 // load prv color
		      if (endoMode == 1) {
		        if (prevColorMode == COOL_WHITE ) {
		          setColorModeToEndo(COOL_WHITE, prevIntensity);
		        } else if (prevColorMode == WARM_WHITE ) {
		          setColorModeToEndo(WARM_WHITE, prevIntensity);
		        } else {
		          setColorModeToEndo(NEUTRAL_WHITE, prevIntensity);
		        }
		      } else {
		    	  if (prevColorMode == COOL_WHITE ) {
		          setColorMode(COOL_WHITE, prevIntensity);
		        } else if (prevColorMode == WARM_WHITE ) {
		          setColorMode(WARM_WHITE, prevIntensity);
		        } else {
		          setColorMode(NEUTRAL_WHITE, prevIntensity);
		        }
		      }
		 }
	}

}
void lampOff(void) {
    setLEDIntensity(ALL_PORTS, 0); // Turn off all LEDs
}

void setEndoMode(int mode) {
	 int32_t intensityValue = intensityTable[currentColorMode][9]; // Full brightness based on color mode
    if (mode == 1) {
        if (currentColorMode == COOL_WHITE) {
            setLEDIntensity(inner_port1_white,intensityValue);
            setLEDIntensity(inner_port1_warm, 0);
        } else if (currentColorMode == WARM_WHITE) {
            setLEDIntensity(inner_port1_warm, intensityValue);
            setLEDIntensity(inner_port1_white, 0);
        } else if (currentColorMode == NEUTRAL_WHITE) {
            setLEDIntensity(inner_port1_white, intensityValue);
            setLEDIntensity(inner_port1_warm, intensityValue);
        }
        setLEDIntensity(outer_port1_warm, 0);
        setLEDIntensity(outer_port1_white, 0);
        setLEDIntensity(outer_port2_warm, 0);
        setLEDIntensity(outer_port2_white, 0);
        setLEDIntensity(outer_port3_warm, 0);
        setLEDIntensity(outer_port3_white, 0);
    } else {
//        setLEDIntensity(ALL_PORTS, 0); // Turn off all LEDs in Endo mode
    	  if (currentColorMode == COOL_WHITE) {
    	        setLEDIntensity(inner_port1_white,  intensityValue);
    	        setLEDIntensity(outer_port1_white,  intensityValue);
    	        setLEDIntensity(outer_port2_white,  intensityValue);
    	        setLEDIntensity(outer_port3_white,  intensityValue);
    	    } else if (currentColorMode == WARM_WHITE) {
    	        setLEDIntensity(inner_port1_warm,  intensityValue);
    	        setLEDIntensity(outer_port1_warm,  intensityValue);
    	        setLEDIntensity(outer_port2_warm,  intensityValue);
    	        setLEDIntensity(outer_port3_warm,  intensityValue);
    	    } else if (currentColorMode == NEUTRAL_WHITE) {
    	        setLEDIntensity(inner_port1_white, intensityValue);
    	        setLEDIntensity(inner_port1_warm,  intensityValue);
    	        setLEDIntensity(outer_port1_white, intensityValue);
    	        setLEDIntensity(outer_port1_warm,  intensityValue);
    	        setLEDIntensity(outer_port2_white, intensityValue);
    	        setLEDIntensity(outer_port2_warm,  intensityValue);
    	        setLEDIntensity(outer_port3_white, intensityValue);
    	        setLEDIntensity(outer_port3_warm,  intensityValue);
    	    }

    }
}

void setDepthMode(int mode)
{
    if (mode) // Depth mode ON
    {
        depthModeActive = 1;
        depthModeTimerExpired = 0;
        depthModeStartTime = HAL_GetTick(); // Record current time in ms

        // Save current state for restoration later
        prevColorMode = currentColorMode;
        prevIntensity = currentIntensityLevel;

        // Set LEDs to max intensity in NEUTRAL_WHITE mode (depth mode color)
        uint8_t  depthIntensityLevel = intensitydepth[2];

        if (depthModeActive = 1){
        // Additionally set all relevant LEDs to max PWM from intensitydepth
        uint8_t  depthIntensityLevel = intensitydepth[2];


        setLEDIntensity(inner_port1_white, depthIntensityLevel);
        setLEDIntensity(inner_port1_warm, depthIntensityLevel);
        setLEDIntensity(outer_port1_white, depthIntensityLevel);
        setLEDIntensity(outer_port1_warm, depthIntensityLevel);
        setLEDIntensity(outer_port2_white, depthIntensityLevel);
        setLEDIntensity(outer_port2_warm, depthIntensityLevel);
        setLEDIntensity(outer_port3_white, depthIntensityLevel);
        setLEDIntensity(outer_port3_warm, depthIntensityLevel);
        }else if (depthModeActive = 0){

            uint8_t  depthIntensityLevel = intensityLevels[1];


            setLEDIntensity(inner_port1_white, depthIntensityLevel);
            setLEDIntensity(inner_port1_warm, depthIntensityLevel);
            setLEDIntensity(outer_port1_white, depthIntensityLevel);
            setLEDIntensity(outer_port1_warm, depthIntensityLevel);
            setLEDIntensity(outer_port2_white, depthIntensityLevel);
            setLEDIntensity(outer_port2_warm, depthIntensityLevel);
            setLEDIntensity(outer_port3_white, depthIntensityLevel);
            setLEDIntensity(outer_port3_warm, depthIntensityLevel);
            }
        depthMode = 1;
    }
    else
    	{
    	 uint8_t  depthIntensityLevel;
    		 if(fieldmode)
    		 {
    			 if (prvFocusMode == small)
    			 {
    				 ld = 91;
    				 depthIntensityLevel = intensitydepth[0];
    			 }
    			 else if(prvFocusMode == medium)
    			 {
    				 ld =92;
    				    depthIntensityLevel = intensitydepth[1];
    			 }
    			 else
    			 {
    				 ld = 93;
    				 	 depthIntensityLevel = intensitydepth[2];

    			 }
    				setLEDIntensity(inner_port1_white, depthIntensityLevel);
    				setLEDIntensity(inner_port1_warm, depthIntensityLevel);
    				setLEDIntensity(outer_port1_white, depthIntensityLevel);
    				setLEDIntensity(outer_port1_warm, depthIntensityLevel);
    				setLEDIntensity(outer_port2_white, depthIntensityLevel);
    				setLEDIntensity(outer_port2_warm, depthIntensityLevel);
    				setLEDIntensity(outer_port3_white, depthIntensityLevel);
    				setLEDIntensity(outer_port3_warm, depthIntensityLevel);
    				setLEDIntensity(inner_port1_white, depthIntensityLevel);
    				setLEDIntensity(inner_port1_warm, depthIntensityLevel);


    		 }
    		 else
    		 {
    			 ld = 70;
    			 // load prv color
    		      if (endoMode == 1) {
    		        if (prevColorMode == COOL_WHITE ) {
    		          setColorModeToEndo(COOL_WHITE, prevIntensity);
    		        } else if (prevColorMode == WARM_WHITE ) {
    		          setColorModeToEndo(WARM_WHITE, prevIntensity);
    		        } else {
    		          setColorModeToEndo(NEUTRAL_WHITE, prevIntensity);
    		        }
    		      } else {
    		    	  if (prevColorMode == COOL_WHITE ) {
    		          setColorMode(COOL_WHITE, prevIntensity);
    		        } else if (prevColorMode == WARM_WHITE ) {
    		          setColorMode(WARM_WHITE, prevIntensity);
    		        } else {
    		          setColorMode(NEUTRAL_WHITE, prevIntensity);
    		        }
    		      }
    		 }
    	}

}

void checkDepthModeTimeout(void)
{
	depthModeActive = depthMode ? 1 : 0;
//    depthModeActive = 0;
    if (depthModeActive == 1) {
        uint32_t now = HAL_GetTick();
        if ((now - depthModeStartTime) >= (3 * 60 * 1000)) // 3 minutes in ms
        {
            depthModeTimerExpired = 1;
            depthModeActive = 0;
//            depthMode = 0;

            // On timer expiration, restore to NEUTRAL_WHITE with intensity 9
            setColorMode(NEUTRAL_WHITE, 9);
        }
    }
}



void smoothSetLEDIntensity(int port, int32_t startIntensity, int32_t endIntensity, int stepDelay) {
    if (startIntensity < endIntensity) {
        for (int32_t value = startIntensity; value <= endIntensity; value++) {
            setLEDIntensity(port, value);
            HAL_Delay(stepDelay); // Adjust delay for smoothness
        }
    } else if (startIntensity > endIntensity) {
        for (int32_t value = startIntensity; value >= endIntensity; value--) {
            setLEDIntensity(port, value);
            HAL_Delay(stepDelay); // Adjust delay for smoothness
        }
    }
}
