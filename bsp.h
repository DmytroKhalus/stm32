#ifndef BSP_H
#define BSP_H

#define LED_ON (1U << 5) // PA5
#define LED_OFF (1U << (5 + 16)) // PA5#
#define SECOND (1U)
#define SYS_CLOCK_HZ (16000000U)

#include "stm32f446.h"
#include <stdint.h>

void BSP_Init(void);
void BSP_Delay(uint32_t cycles);
void BSP_LED_On(void);
void BSP_LED_Off(void);
uint32_t BSP_GetSysTick(void);

#endif // BSP_H 