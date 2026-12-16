#include "bsp.h"

int main(void) {
    BSP_Init();

    while (1) {
        BSP_LED_On();
        BSP_Delay(1U);
        BSP_LED_Off();
        BSP_Delay(1U);
    }

    return 0;
}