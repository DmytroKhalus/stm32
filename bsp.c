#include "bsp.h"

static volatile uint32_t systick_counter = 0U;

void BSP_Init(void) {
    RCC->AHB1ENR |= (1U << 0); // Enable GPIOA clock
    GPIOA->MODER &= ~(3U << 10); // Clear PA5 mode
    GPIOA->MODER |= (1U << 10); // Set PA5 to output mode

    SysTick->LOAD = 16000000U - 1; // Set reload value for 1 second delay (assuming 16 MHz clock)
    SysTick->VAL = 0U; // Clear current value
    SysTick->CTRL |= (1U << 0) | (1U << 1) | (1U << 2); // Enable SysTick 
}

void BSP_LED_On(void) {
    GPIOA->BSRR = (1U << 5); // Set PA5 (turn on LED)
}

void SysTick_Handler(void) {
    systick_counter++;
}
void BSP_LED_Off(void) {
    GPIOA->BSRR = (1U << (5 + 16)); // Reset PA5 (turn off LED)
}

uint32_t BSP_GetSysTick(void) {
    uint32_t current_value;
    __asm volatile ("cpsid i"); // Disable interrupts
    current_value = systick_counter;
    __asm volatile ("cpsie i"); // Enable interrupts
    return current_value;
}

void BSP_Delay(uint32_t cycles) {
    uint32_t start_tick = BSP_GetSysTick();
    while ((BSP_GetSysTick() - start_tick) < cycles) {

    }

}