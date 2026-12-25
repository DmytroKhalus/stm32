#ifndef CRTOS_H
#define CRTOS_H

 


#include <stdint.h>
typedef struct {
    uint32_t *sp;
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

#endif
