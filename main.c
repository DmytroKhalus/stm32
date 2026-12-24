#include "bsp.h"
#include "crtos.h"

Thread first;

_Alignas(8) static uint32_t ledStack[128];

void LED_TASK(){
  

    while (1) {
     
      BSP_LED_On();
    
      BSP_Delay(SECOND); // Delay for 1 second

      BSP_LED_Off();

      BSP_Delay(SECOND); // Delay for 1 second
      
    }
}
int main(void) {

  CRTOS_Init();
  BSP_Init();

  Thread_init(&first, LED_TASK, ledStack, 128);
  CRTOS_AddThread(&first);
  CRTOS_SelectNext();
  
  CRTOS_RequestSwitch();

  return 0;
}