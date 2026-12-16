#pragma once

#include "stm32f446.h"
#include <stdint.h>

void BSP_Init(void);
void BSP_Delay(uint32_t cycles);
void BSP_LED_On(void);
void BSP_LED_Off(void);
uint32_t BSP_GetSysTick(void);