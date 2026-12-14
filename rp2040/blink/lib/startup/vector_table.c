#include <stdint.h>

extern uint32_t _estack;
extern uint32_t _sidata, _sdata, _edata;
extern uint32_t _sbss, _ebss;

int main(void);
void timer_irq_0_handler(void);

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

// Cortex-M0+ Vector Table: 16 core exceptions and 32 NVIC IRQ slots.
__attribute__((section(".vector_table"), used))
const uint32_t vector_table[48] = {
    (uint32_t)(uintptr_t)&_estack,              // 0: Initial Stack Pointer
    (uint32_t)(uintptr_t)Reset_Handler,          // 1: Reset Handler
    (uint32_t)(uintptr_t)Default_Handler,        // 2: NMI
    (uint32_t)(uintptr_t)Default_Handler,        // 3: HardFault
    0, 0, 0, 0, 0, 0, 0,                        // 4-10: Reserved
    (uint32_t)(uintptr_t)Default_Handler,        // 11: SVCall
    0, 0,                                       // 12-13: Reserved
    (uint32_t)(uintptr_t)Default_Handler,        // 14: PendSV
    (uint32_t)(uintptr_t)Default_Handler,        // 15: SysTick
    (uint32_t)(uintptr_t)timer_irq_0_handler,    // 16: TIMER_IRQ_0
    (uint32_t)(uintptr_t)Default_Handler,        // 17: TIMER_IRQ_1
    (uint32_t)(uintptr_t)Default_Handler,        // 18: TIMER_IRQ_2
    (uint32_t)(uintptr_t)Default_Handler,        // 19: TIMER_IRQ_3
    (uint32_t)(uintptr_t)Default_Handler,        // 20: PWM_IRQ_WRAP
    (uint32_t)(uintptr_t)Default_Handler,        // 21: USBCTRL_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 22: XIP_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 23: PIO0_IRQ_0
    (uint32_t)(uintptr_t)Default_Handler,        // 24: PIO0_IRQ_1
    (uint32_t)(uintptr_t)Default_Handler,        // 25: PIO1_IRQ_0
    (uint32_t)(uintptr_t)Default_Handler,        // 26: PIO1_IRQ_1
    (uint32_t)(uintptr_t)Default_Handler,        // 27: DMA_IRQ_0
    (uint32_t)(uintptr_t)Default_Handler,        // 28: DMA_IRQ_1
    (uint32_t)(uintptr_t)Default_Handler,        // 29: IO_IRQ_BANK0
    (uint32_t)(uintptr_t)Default_Handler,        // 30: IO_IRQ_QSPI
    (uint32_t)(uintptr_t)Default_Handler,        // 31: SIO_IRQ_PROC0
    (uint32_t)(uintptr_t)Default_Handler,        // 32: SIO_IRQ_PROC1
    (uint32_t)(uintptr_t)Default_Handler,        // 33: CLOCKS_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 34: SPI0_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 35: SPI1_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 36: UART0_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 37: UART1_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 38: ADC_IRQ_FIFO
    (uint32_t)(uintptr_t)Default_Handler,        // 39: I2C0_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 40: I2C1_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 41: RTC_IRQ
    (uint32_t)(uintptr_t)Default_Handler,        // 42-47: Reserved
    (uint32_t)(uintptr_t)Default_Handler,
    (uint32_t)(uintptr_t)Default_Handler,
    (uint32_t)(uintptr_t)Default_Handler,
    (uint32_t)(uintptr_t)Default_Handler,
    (uint32_t)(uintptr_t)Default_Handler,
};
