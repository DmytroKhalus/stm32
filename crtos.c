#include "crtos.h"
#include "stm32f446.h"


static Thread *threadManager[8];

static volatile uint32_t threadCount = 0;

static Thread* volatile currentThread ;
static Thread* volatile nextThread;  
static uint32_t nextThreadIndex = 0;

static volatile uint32_t pendSV_counter = 0;

int CRTOS_AddThread(Thread *thread){
 if (thread!= 0 ){
    if (threadCount <8){
        threadManager[threadCount] = thread;
        threadCount++;
        return 1;
    } else return 0;
 }
    else return 0;
}

Thread *CRTOS_SelectNext(void){
   if (threadCount!=0){
        nextThread=threadManager[nextThreadIndex%threadCount];
        nextThreadIndex=((nextThreadIndex + 1 ) % threadCount );
        return nextThread;
   }else{
        return 0;
   }
}
void Thread_Exit(void){
    while (1){

    }
}
int Thread_init(Thread  *thread,
                ThreadEntry entry,
                uint32_t *stack,
                uint32_t stackCount){
   
    if(thread !=0 && entry != 0 && stack !=0 && stackCount>=16){
         uint32_t *sp = stack + stackCount;
         if (((uintptr_t)sp & 7U) != 0U) {
            return 0;
        }
        *(--sp) = XPSP_THUMB_MODE; // XPSR
        *(--sp) = (uint32_t)((uintptr_t)entry & ~1U);//PC
        *(--sp) = (uint32_t)(uintptr_t)Thread_Exit; //LR
        *(--sp) = 0 ; //R12
        *(--sp) = 0 ; //r3
        *(--sp) = 0 ; //r2
        *(--sp) = 0 ; //r1
        *(--sp) = 0 ; //r0
        *(--sp) = 0 ; //r11
        *(--sp) = 0 ; //r10
        *(--sp) = 0 ; //r9
        *(--sp) = 0 ; //r8
        *(--sp) = 0 ; //r7
        *(--sp) = 0 ; //r6
        *(--sp) = 0 ; //r5
        *(--sp) = 0 ; //r4
        thread->sp=sp;
        return 1;
    } else return 0;
    
                  
}

void CRTOS_RequestSwitch(void){
    ICSR=ICSR_PENDSV_ENABLE;
}
void CRTOS_Init(){
    SHPR3 |= PEND_SV_LOW_PRIORITY;
}
__attribute__((naked))void PendSV_Handler(void){

   __asm volatile(
    "ldr r1, =currentThread\n"
    "ldr r1, [r1]\n"
    "cmp r1, #0\n"
    "beq skip\n"
    "mrs r0, PSP\n"
    "stmdb r0!, {r4-r11}\n"
    "str r0,[r1]\n"

    "skip:\n"
    "ldr r1, =nextThread\n"
    "ldr r1, [r1]\n"
    "ldr r0, [r1]\n "

    "ldr r2 , =threadManager\n"
    "ldr r2 , [r2]\n"
    "cmp r2 , r1\n"
    "beq trace_first\n"

    "ldr r3, =0x00400080\n"
    "b trace_write\n"


    "trace_first:\n"

    "ldr r3, =0x00800040\n"

    "trace_write:\n"
    "ldr r2 , =0x40020000\n"
    "str r3, [r2, #24]\n"

    "ldmia r0!, {r4-r11}\n"
    "msr PSP, r0\n"
    "ldr r2, =currentThread\n"
    "str r1, [r2]\n"
    "ldr lr, =0xFFFFFFFD\n"
    "bx lr\n"
   );

}

void CRTOS_Yield(void){
    CRTOS_SelectNext();
    CRTOS_RequestSwitch();
}

void CRTOS_Tick(void){
    if(currentThread!=0){
        CRTOS_Yield();
    }
}