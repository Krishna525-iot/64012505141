//#include "main.h"
//#include "limit_switch.h"
//#include "led_control.h"
//#include "mode_handler.h"
//#include "uart_handler.h"   // for isDataReady()
//
///* Extern globals from mode_handler.c */
//extern uint8_t prevIntensity;
//extern ColorMode prevColorMode;
//extern uint8_t prvFocusMode;
//extern uint8_t fieldmode;
//extern uint8_t lampState;
//
///* Public states */
//uint8_t limitSwitch1State = 0;
//uint8_t limitSwitch2State = 0;
//
///* Internal state for edge detection */
//static GPIO_PinState lastSwitch1State = GPIO_PIN_SET;
//static GPIO_PinState lastSwitch2State = GPIO_PIN_SET;
//
///* Intensity steps */
//static const uint8_t intensitySteps[] = {2, 4, 6, 8, 10};
//static uint8_t stepIndex = 0;
//
///* Debounce / lock */
//#define DEBOUNCE_DELAY_MS  50
//static uint32_t lastPress1 = 0;
//static uint32_t lastPress2 = 0;
//static uint8_t lock1 = 0;
//static uint8_t lock2 = 0;
//
///* ---------------- FUNCTIONS ---------------- */
//
//void IncreaseIntensity(void)
//{
//    if (fieldmode == 1) {
//        fieldmode = 0;   // turn off fieldmode when intensity is changed
//        prvFocusMode = 0;
//    }
//
//    stepIndex++;
//    if (stepIndex >= (sizeof(intensitySteps) / sizeof(intensitySteps[0]))) {
//        stepIndex = 0;
//    }
//
//    prevIntensity = intensitySteps[stepIndex];
//    setColorMode(prevColorMode, prevIntensity);
//}
//
//void IncreaseFocusMode(void)
//{
//    if (fieldmode == 0) {
//        fieldmode = 1;
//    }
//
//    if (prvFocusMode < medium || prvFocusMode > large) {
//        prvFocusMode = medium;
//    } else {
//        prvFocusMode = (prvFocusMode == medium) ? large : medium;
//    }
//
//    setFieldIntensity(prvFocusMode);
//}
//
//void ReadLimitSwitches(void)
//{
//    uint32_t now = HAL_GetTick();
//
//    /* -------- RULE 1: If lamp is off, ignore switches -------- */
//    if (lampState == 0) {
//        return;
//    }
//
//    /* -------- RULE 2: If UART has new data, disable focus mode -------- */
//    if (isDataReady()) {
//        fieldmode = 0;
//        prvFocusMode = 0;
//    }
//
//    /* -------- SWITCH 1 : Focus -------- */
//    GPIO_PinState current1 = HAL_GPIO_ReadPin(GPIOC, limit_switch_1_Pin);
//
//    if (current1 == GPIO_PIN_RESET && lastSwitch1State == GPIO_PIN_SET) {
//        if (!lock1 && (now - lastPress1 > DEBOUNCE_DELAY_MS)) {
////            IncreaseFocusMode();
//            IncreaseIntensity();
//            lastPress1 = now;
//            lock1 = 1;
//        }
//    }
//
//    if (current1 == GPIO_PIN_SET && lastSwitch1State == GPIO_PIN_RESET) {
//        lock1 = 0;
//        lastPress1 = now;
//    }
//
//    lastSwitch1State = current1;
//
//    /* -------- SWITCH 2 : Intensity -------- */
//    GPIO_PinState current2 = HAL_GPIO_ReadPin(GPIOC, limit_switch_2_Pin);
//
//    if (current2 == GPIO_PIN_RESET && lastSwitch2State == GPIO_PIN_SET) {
//        if (!lock2 && (now - lastPress2 > DEBOUNCE_DELAY_MS)) {
////            IncreaseIntensity();
//            IncreaseFocusMode();
//            lastPress2 = now;
//            lock2 = 1;
//        }
//    }
//
//    if (current2 == GPIO_PIN_SET && lastSwitch2State == GPIO_PIN_RESET) {
//        lock2 = 0;
//        lastPress2 = now;
//    }
//
//    lastSwitch2State = current2;
//
//    /* Exported states */
//    limitSwitch1State = (current1 == GPIO_PIN_RESET) ? 1 : 0;
//    limitSwitch2State = (current2 == GPIO_PIN_RESET) ? 1 : 0;
//}
