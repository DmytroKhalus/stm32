#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

extern int main(void);

void Reset_Handler(void) {
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0U;
    }

    main();

    while (1) {
    }
}

void Default_Handler(void) {
    while (1) {
    }
}

//extern void SysTick_Handler(void);


void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
//void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));

void HardFault_Handler_C(void) {
    while (1) {
    }
}

__attribute__((naked)) void HardFault_Handler(void) {
    __asm volatile (
        "ldr r0, =_estack\n"
        "mov sp, r0\n"
        "bl HardFault_Handler_C\n"
        "b .\n"
    );
}


__attribute__((section(".isr_vector")))
const uint32_t vector_table[] = {
    (uint32_t)&_estack,            // 0: Вершина стека (MSP)
    (uint32_t)&Reset_Handler,      // 1: Reset
    (uint32_t)&NMI_Handler,        // 2: NMI
    (uint32_t)&HardFault_Handler,  // 3: HardFault
    (uint32_t)&MemManage_Handler,  // 4: MemManage
    (uint32_t)&BusFault_Handler,   // 5: BusFault
    (uint32_t)&UsageFault_Handler, // 6: UsageFault
    0, 0, 0, 0,                    // 7..10: Reserved
    (uint32_t)&SVC_Handler,        // 11: SVCall
    (uint32_t)&DebugMon_Handler,   // 12: Debug Monitor
    0,                             // 13: Reserved
    (uint32_t)&PendSV_Handler,     // 14: PendSV
    (uint32_t)&SysTick_Handler     // 15: SysTick (0x0800003C)
};