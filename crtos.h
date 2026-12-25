#ifndef CRTOS_H
#define CRTOS_H

 


#include <stdint.h>


typedef enum {
    THREAD_READY,
    THREAD_RUNNING,
    THREAD_SLEEPING
} ThreadState;

typedef struct {
    uint32_t *sp;
    ThreadState state;
    uint32_t wakeTrigger;
} Thread;

int CRTOS_AddThread(Thread *thread);
Thread *CRTOS_SelectNext(void);
typedef void (*ThreadEntry)(void);
int Thread_init(Thread  *thread,
                ThreadEntry entry,
                uint32_t *stack,
                uint32_t stackCount);
void CRTOS_RequestSwitch(void);
void CRTOS_Init(void);
void CRTOS_Yield(void);
void CRTOS_Tick(void);
void CRTOS_Idle(void);
void CRTOS_Sleep(uint32_t sleep_ticks);
uint32_t CRTOS_EnterCritical(void);
void CRTOS_ExitCritical(uint32_t primask);
#endif
