#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;
extern uint32_t _sbss, _ebss;

int main(void);

void Reset_Handler(void) {
    // Copy .data section from Flash to SRAM
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;
    while (dst < &_edata) {
        *dst++ = *src++;
    }

    // Zero-initialize .bss section in SRAM
    dst = &_sbss;
    while (dst < &_ebss) {
        *dst++ = 0;
    }

    main();

    while (1) {}
}

void Default_Handler(void) {
    while (1) {}
}

// Minimal Cortex-M0+ Vector Table (16 core exceptions + 26 RP2040 IRQs)
__attribute__((section(".vector_table"), used))
const uint32_t vector_table[48] = {
    (uint32_t)&_estack,          // 0: Initial Stack Pointer
    (uint32_t)Reset_Handler,     // 1: Reset Handler
    (uint32_t)Default_Handler,   // 2: NMI
    (uint32_t)Default_Handler,   // 3: HardFault
    0, 0, 0, 0, 0, 0, 0,         // 4-10: Reserved
    (uint32_t)Default_Handler,   // 11: SVCall
    0, 0,                        // 12-13: Reserved
    (uint32_t)Default_Handler,   // 14: PendSV
    (uint32_t)Default_Handler,   // 15: SysTick
    // Remaining 32 peripheral interrupts default to 0 (or Default_Handler)
};
