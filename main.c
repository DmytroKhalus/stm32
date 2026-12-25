#include "bsp.h"
#include "crtos.h"

Thread first;
Thread second;
_Alignas(8) static uint32_t ledStack[128];
_Alignas(8) static uint32_t ledStack2[128];
static volatile uint32_t second_thread_counter = 0;
void LED_TASK(){
  

    while (1) {
     
      BSP_LED_On();
    
      BSP_Delay(SECOND); // Delay for 1 second

      BSP_LED_Off();

      BSP_Delay(SECOND); // Delay for 1 second

      CRTOS_SelectNext();
  
      CRTOS_RequestSwitch();
    }
}
void SECOND_COUNTER(void){
  while(1){
  second_thread_counter++;
  CRTOS_SelectNext();
  
  CRTOS_RequestSwitch();
  }
}
int main(void) {

  CRTOS_Init();
  BSP_Init();

  Thread_init(&first, LED_TASK, ledStack, 128);
  Thread_init(&second, SECOND_COUNTER, ledStack2, 128);
  CRTOS_AddThread(&first);
  CRTOS_AddThread(&second);

  CRTOS_SelectNext();
  
  CRTOS_RequestSwitch();
  
 
}