#ifndef LIMIT_SWITCH_H
#define LIMIT_SWITCH_H

#include "stm32g0xx_hal.h"

extern uint8_t limitSwitch1State;
extern uint8_t limitSwitch2State;

void ReadLimitSwitches(void);
void IncreaseIntensity(void);
void IncreaseFocusMode(void);

#endif /* LIMIT_SWITCH_H */
