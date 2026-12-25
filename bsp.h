#ifndef BSP_H
#define BSP_H

#define LED_ON (1U << 5) // PA5
#define LED_OFF (1U << (5 + 16)) // PA5#

#define PA6_ON (1U << 6) // PA6
#define PA6_OFF (1U << (6 + 16)) // PA6

#define PA7_ON (1U << 7) // PA7
#define PA7_OFF (1U << (7 + 16)) // PA7

#define TICK_HZ (1000U)
#define SECOND (TICK_HZ)
#define SYS_CLOCK_HZ (16000000U)

#include "stm32f446.h"
#include <stdint.h>

void BSP_Init(void);
void BSP_Delay(uint32_t cycles);
void BSP_LED_On(void);
void BSP_LED_Off(void);
uint32_t BSP_GetSysTick(void);

#endif // BSP_H 