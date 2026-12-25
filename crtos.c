#include "crtos.h"
#include "stm32f446.h"
#include "bsp.h"

static Thread *threadManager[8];
static volatile uint32_t threadCount = 0;
static Thread* volatile currentThread ;
static Thread* volatile nextThread;  
static uint32_t nextThreadIndex = 0;
static volatile uint32_t pendSV_counter = 0;

static Thread idle;
_Alignas(8) static uint32_t IdleSTack[128]; 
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
void CRTOS_Idle(void){
    while (1){
        __asm volatile("wfi");
    }
}
Thread *CRTOS_SelectNext(void){
        for(uint32_t count = 0U; count < threadCount; count++){
            if(threadManager[nextThreadIndex%threadCount]->state != THREAD_SLEEPING){
                if(currentThread!=0 && currentThread->state!=THREAD_SLEEPING){
                    currentThread->state=THREAD_READY;
                }
                nextThread=threadManager[nextThreadIndex%threadCount];
                nextThread->state=THREAD_RUNNING;
                nextThreadIndex=((nextThreadIndex + 1 ) % threadCount );
                return nextThread;
            }else{
                nextThreadIndex=((nextThreadIndex + 1 ) % threadCount );
            }
        } 
        nextThread=&idle;
        nextThread->state=THREAD_RUNNING;
        return nextThread;  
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
        thread->wakeTrigger=0;
        thread->state = THREAD_READY;
        return 1;
    } else return 0;
    
                  
}

void CRTOS_RequestSwitch(void){
    ICSR=ICSR_PENDSV_ENABLE;
}
void CRTOS_Init(){
    SHPR3 |= PEND_SV_LOW_PRIORITY;
    Thread_init(&idle, CRTOS_Idle, IdleSTack,128);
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
    "cpsid i \n"
    "bl CRTOS_SelectNext\n"
    "mov r1, r0\n"
    "ldr r0, [r1]\n"
    "ldr r3 , =idle\n"
    "cmp r1, r3\n"
    "beq trace_idle\n"

    "ldr r2 , =threadManager\n"
    "ldr r2 , [r2]\n"
    "cmp r2 , r1\n"
    "beq trace_first\n"

    "ldr r3, =0x00400080\n"
    "b trace_write\n"

    "trace_idle:\n"
    "ldr r3 , =0x00C00000\n"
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
    "cpsie i \n"
    "bx lr\n"
   );

}

void CRTOS_Yield(void){
    //CRTOS_SelectNext();
    CRTOS_RequestSwitch();
}

void CRTOS_Tick(void){
    for(uint32_t i = 0;i  < threadCount;i++){
        uint32_t diff = BSP_GetSysTick() - threadManager[i]->wakeTrigger;
        if(threadManager[i]->state==THREAD_SLEEPING && diff < 0x80000000U){
            threadManager[i]->state=THREAD_READY;
        }
    }
    if(currentThread!=0){
        CRTOS_Yield();
    }
}

void CRTOS_Sleep(uint32_t sleep_ticks){
    uint32_t primask=CRTOS_EnterCritical();
    currentThread->state=THREAD_SLEEPING;
    currentThread->wakeTrigger=BSP_GetSysTick()+sleep_ticks;
   
    CRTOS_Yield();
    CRTOS_ExitCritical(primask);
}

uint32_t CRTOS_EnterCritical(void){
    uint32_t primask;
    __asm volatile("mrs %0, PRIMASK\n"
                    "cpsid i    " 
                   : "=r"(primask)
                   :
                   : "memory");
    return primask;               
}
void CRTOS_ExitCritical(uint32_t primask){
    __asm volatile("msr PRIMASK, %0"
               :
               : "r"(primask)
               : "memory");
}