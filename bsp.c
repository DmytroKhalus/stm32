#include "bsp.h"
#include "crtos.h"

static volatile uint32_t systick_counter = 0U;

void BSP_Init(void) {
    RCC->AHB1ENR |= (1U << 0); // Enable GPIOA clock
    GPIOA->MODER &= ~(3U << 10); // Clear PA5 mode
    GPIOA->MODER &= ~(3U << 12); // Clear PA6 mode
    GPIOA->MODER &= ~(3U << 14); // Clear PA7 mode
    GPIOA->MODER |= (1U << 10); // Set PA5 to output mode
    GPIOA->MODER |= (1U << 12); // Set PA6 to output mode
    GPIOA->MODER |= (1U << 14); // Set PA7 to output mode

    SysTick->LOAD = (SYS_CLOCK_HZ / TICK_HZ) - 1; // Set reload value for 1 second delay (assuming 16 MHz clock)
    SysTick->VAL = 0U; // Clear current value
    SysTick->CTRL |= (1U << 0) | (1U << 1) | (1U << 2); // Enable SysTick 
}

void BSP_LED_On(void) {
    GPIOA->BSRR = LED_ON; // Set PA5 (turn on LED)
}

void SysTick_Handler(void) {
    systick_counter++;
    CRTOS_Tick();
}
void BSP_LED_Off(void) {
    GPIOA->BSRR = LED_OFF; // Reset PA5 (turn off LED)
}

uint32_t BSP_GetSysTick(void) {
    uint32_t current_value;
    current_value = systick_counter;
    return current_value;
}

void BSP_Delay(uint32_t cycles) {
    uint32_t start_tick = BSP_GetSysTick();
    while ((BSP_GetSysTick() - start_tick) < cycles) {

    }
    

}