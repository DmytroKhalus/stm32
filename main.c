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
    CRTOS_Sleep(SECOND);
    BSP_LED_Off();
    CRTOS_Sleep(SECOND);
  }
}
void SECOND_COUNTER(void){
  while(1){
  second_thread_counter++;
  }
}
int main(void) {

  CRTOS_Init();
  BSP_Init();

  Thread_init(&first, LED_TASK, ledStack, 128);
  Thread_init(&second, SECOND_COUNTER, ledStack2, 128);
  CRTOS_AddThread(&first);
  CRTOS_AddThread(&second);

  CRTOS_RequestSwitch();
 
}