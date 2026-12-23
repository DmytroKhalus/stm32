#include "bsp.h"

int main(void) {
  
    BSP_Init();

    while (1) {
     
      BSP_LED_On();
    
      BSP_Delay(SECOND); // Delay for 1 second

      BSP_LED_Off();

      BSP_Delay(SECOND); // Delay for 1 second
      
    }

    return 0;
}