#include "mode_handler.h"
#include "led_control.h"
#include "main.h"

uint8_t lampState = 0;
uint8_t depthMode = 0;
uint8_t fieldmode = 0;
uint8_t endoMode = 0;
uint8_t prevEndoMode = 0;
uint8_t prevIntensity = 1;
uint8_t prvFocusMode = 0;
uint8_t test_mode = 0;
uint32_t depthModeTimer = 0;

ColorMode prevColorMode = NEUTRAL_WHITE;
extern const int32_t redIntensityTable[10];
extern const int32_t greenIntensityTable[10];
static uint8_t greenLightState = 0;
static uint8_t redLightState = 0;
int x;
static uint8_t last_greenLightState = 0;
static uint8_t last_redLightState = 0;

void systemResetState(void)
{
	depthMode = 0;
	fieldmode = 0;
	endoMode = 0;
	lampState = 1;
	setDepthMode(0);
	prevIntensity = 1;
	prevColorMode = NEUTRAL_WHITE;
	lampOn();
	setColorMode(NEUTRAL_WHITE, 1);
	initializeLEDs();
	HAL_GPIO_WritePin(ak_lazer_GPIO_Port, ak_lazer_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(relay1_GPIO_Port, relay1_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(relay2_GPIO_Port, relay2_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(relay3_GPIO_Port, relay3_Pin, GPIO_PIN_SET);
	setLEDIntensity(green_light, greenIntensityTable[0]);
	setLEDIntensity(red_light, redIntensityTable[0]);
}

Command parseCommand(const char *cmdString) {
	Command cmd = { CMD_UNKNOWN, 0, 0 };
	if (cmdString[0] != '@') {
		memset(getRxBuffer(), 0, 5);
		return cmd;
	}
	switch (cmdString[1]) {

		case 'I':
			cmd.type = CMD_INTENSITY;
			if (cmdString[2] == '0' && cmdString[3] == ':') {
				cmd.value = 10;
			} else {
				cmd.value = atoi(&cmdString[2]);
			}
			break;
		case 'C':
			cmd.type = CMD_COLOR;
			cmd.subType = cmdString[2];
			cmd.value = atoi(&cmdString[3]);
			break;
		case 'P':
			if (cmdString[2] == 'A') {
				cmd.type = CMD_LASER;
				cmd.value = cmdString[3] - '0';
			}
			break;
		case 'E':
			cmd.type = CMD_ENDO;
			cmd.value = cmdString[3] - '0';
			break;

		case 'L':
			cmd.type = CMD_LAMP;
			cmd.value = cmdString[3] - '0';
			break;

		case 'D':
			test_mode = 1;
			cmd.type = CMD_DEPTH;
			cmd.value = cmdString[3] - '0';
			if (cmd.value == 0) {
				depthMode = 0;
			}
			break;
		case 'N':
			cmd.type = CMD_RESET;
			cmd.value = cmdString[3] - '0';
			break;

		case 'F':
			cmd.type = CMD_FIELD;
			cmd.subType = cmdString[2];
			cmd.value = cmdString[3] - '0';
			if ((cmd.value == 1 || cmd.value == 2 || cmd.value == 3)) {
				fieldmode = 1;
			} else {
				fieldmode = 0;
			}
			break;
		case 'G':
			if (cmdString[2] == '_') {
				cmd.type = CMD_GREEN;
				cmd.subType = cmdString[2];
				cmd.value = cmdString[3] - '0';
			} else {
				cmd.type = CMD_GREEN;
				if (cmdString[2] == '0' && cmdString[3] == ':') {
					cmd.value = 10;
				} else {
					cmd.value = atoi(&cmdString[2]);
				}
			}
			break;
		case 'R':
			if (cmdString[2] == '_') {
				cmd.type = CMD_RED;
				cmd.subType = cmdString[2];
				cmd.value = cmdString[3] - '0';
			} else {
				cmd.type = CMD_RED;
				if (cmdString[2] == '0' && cmdString[3] == ':') {
					cmd.value = 10;
				} else {
					cmd.value = atoi(&cmdString[2]);
				}
			}
			break;
		case 'O':
			cmd.type = CMD_SENSOR_CONTROL;
			cmd.value = cmdString[3] - '0';
			break;
		case 'M':
			cmd.type = CMD_RELAY;
			cmd.subType = cmdString[1];
			cmd.value = cmdString[3] - '0';
			break;
		default:
			break;
	}

	return cmd;
}

void handleCommand(const Command cmd) {
	if (cmd.type == CMD_RESET) {
		systemResetState();
		return;
	}
	if (lampState == 0 && cmd.type != CMD_LAMP && cmd.type != CMD_RED && cmd.type != CMD_GREEN) {
		lampOff();
		return;
	}

	if (depthMode == 1 && cmd.type != CMD_LAMP && cmd.type != CMD_RED && cmd.type != CMD_GREEN && cmd.type != CMD_DEPTH) {
		test_mode = 4;
		fieldmode = 0;
		return;
	}
	if (fieldmode == 1) {
		Stop_ADC_DMA();
		if (cmd.type == CMD_INTENSITY || cmd.type == CMD_COLOR || cmd.type == CMD_ENDO || cmd.type == CMD_SENSOR_CONTROL || cmd.type == CMD_DEPTH)
			return;
	}
	switch (cmd.type) {
		case CMD_INTENSITY:
			prevIntensity = cmd.value;
			if (endoMode == 1) {
				setColorModeToEndo(prevColorMode, cmd.value);
			} else {
				setColorMode(prevColorMode, cmd.value);
			}
			break;
		case CMD_COLOR:
			prevColorMode = (cmd.subType == '+') ? COOL_WHITE : (cmd.subType == '-') ? WARM_WHITE
			                                                                         : NEUTRAL_WHITE;
			if (endoMode == 1) {
				if (cmd.subType == '+') {
					setColorModeToEndo(COOL_WHITE, prevIntensity);
				} else if (cmd.subType == '-') {
					setColorModeToEndo(WARM_WHITE, prevIntensity);
				} else {
					setColorModeToEndo(NEUTRAL_WHITE, prevIntensity);
				}
			} else {
				if (cmd.subType == '+') {
					setColorMode(COOL_WHITE, prevIntensity);
				} else if (cmd.subType == '-') {
					setColorMode(WARM_WHITE, prevIntensity);
				} else {
					setColorMode(NEUTRAL_WHITE, prevIntensity);
				}
			}
			break;
		case CMD_LAMP:
			lampState = cmd.value;
			if (lampState) {
				lampOn();
			} else {
				lampOff();
			}
			break;
		case CMD_ENDO:
			prevEndoMode = endoMode;
			if (cmd.value == 1) {
				endoMode = cmd.value;
				setEndoMode(endoMode);
				setColorModeToEndo(prevColorMode, prevIntensity);
			} else if (cmd.value == 0) {
				endoMode = cmd.value;
				setEndoMode(endoMode);
				setColorMode(prevColorMode, prevIntensity);
			}
			break;
		case CMD_DEPTH:
			depthMode = cmd.value;
			if (depthMode == 0) {
				setDepthMode(0);
				if (endoMode == 1) {
					setEndoMode(1);
					setColorModeToEndo(prevColorMode, prevIntensity);
				} else {
					setColorMode(prevColorMode, prevIntensity);
				}
			} else {
				setDepthMode(depthMode);
				depthModeTimer = HAL_GetTick();
			}
			break;
		case CMD_LASER:
			if (cmd.value == 1) {
				HAL_GPIO_WritePin(ak_lazer_GPIO_Port, ak_lazer_Pin, GPIO_PIN_RESET);
			} else {
				HAL_GPIO_WritePin(ak_lazer_GPIO_Port, ak_lazer_Pin, GPIO_PIN_SET);
			}
			break;

		case CMD_FIELD:
			if (depthMode == 1) {
				test_mode = 6;
				fieldmode = 0;
				return;
			}

			if (fieldmode) {
				test_mode = 8;
				if (cmd.value == small) {
					setFieldIntensity(small);
					prvFocusMode = small;
				} else if (cmd.value == medium) {
					setFieldIntensity(medium);
					prvFocusMode = medium;
				} else if (cmd.value == large) {
					setFieldIntensity(large);
					prvFocusMode = large;
				}
			} else {
				test_mode = 9;
				fieldmode = 0;
				setFieldIntensity(0);
				if (endoMode == 1) {
					setColorModeToEndo(prevColorMode, prevIntensity);
				} else {
					setColorMode(prevColorMode, prevIntensity);
				}
			}
			break;
		case CMD_GREEN:
			if (cmd.subType == '_') {
				greenLightState = cmd.value;
				x = 1;
				if (greenLightState) {
					setLEDIntensity(green_light, greenIntensityTable[last_greenLightState]);
				} else {
					setLEDIntensity(green_light, 0);
				}
			} else {
				if (greenLightState) {
					setLEDIntensity(green_light, greenIntensityTable[cmd.value - 1]);
					last_greenLightState = cmd.value - 1;
				}
			}
			break;
		case CMD_RESET:
			systemResetState();
			break;
		case CMD_RED:
			if (cmd.subType == '_') {
				redLightState = cmd.value;
				if (redLightState) {
					setLEDIntensity(red_light, redIntensityTable[last_redLightState]);
				} else {
					setLEDIntensity(red_light, 0);
				}
			} else {
				if (redLightState) {
					setLEDIntensity(red_light, redIntensityTable[cmd.value - 1]);
					last_redLightState = cmd.value - 1;
				}
			}
			break;
		case CMD_SENSOR_CONTROL:
			if (cmd.value == 1) {
				Start_ADC_DMA();
			} else if (cmd.value == 0) {
				Stop_ADC_DMA();
			}
			break;
		case CMD_RELAY:
			if (cmd.subType == 'M') {
				switch (cmd.value) {
					case 0:
						HAL_GPIO_WritePin(relay1_GPIO_Port, relay1_Pin, GPIO_PIN_SET);
						break;
					case 1:
						HAL_GPIO_WritePin(relay1_GPIO_Port, relay1_Pin, GPIO_PIN_RESET);
						break;
					case 2:
						HAL_GPIO_WritePin(relay2_GPIO_Port, relay2_Pin, GPIO_PIN_RESET);
						HAL_Delay(100);
						HAL_GPIO_WritePin(relay2_GPIO_Port, relay2_Pin, GPIO_PIN_SET);
						break;
					case 3:
						HAL_GPIO_WritePin(relay3_GPIO_Port, relay3_Pin, GPIO_PIN_RESET);
						HAL_Delay(100);
						HAL_GPIO_WritePin(relay3_GPIO_Port, relay3_Pin, GPIO_PIN_SET);
						break;
				}
			} else {
				HAL_GPIO_WritePin(GPIOA, relay1_Pin, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOA, relay2_Pin, GPIO_PIN_SET);
				HAL_GPIO_WritePin(GPIOA, relay3_Pin, GPIO_PIN_SET);
			}
			break;
		default:
			break;
	}
}

void updateDepthModeTimer(void) {
	if (depthMode == 1 && HAL_GetTick() - depthModeTimer >= 15000) {
		depthMode = 0;
		setDepthMode(0);
		if (prevEndoMode == 1) {
			setEndoMode(1);
			setColorModeToEndo(NEUTRAL_WHITE, 9);
		} else {
			setColorMode(NEUTRAL_WHITE, 9);
		}
	}
}
