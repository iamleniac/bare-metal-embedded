#include <stdint.h>

/* Reset controller: release peripherals and check when they are ready. */
#define RESET_CONTROLLER_BASE        0x4000C000u
#define RESETS_RESET_CLEAR           (*(volatile uint32_t *)(RESET_CONTROLLER_BASE + 0x3000u))
#define RESETS_RESET_DONE            (*(volatile uint32_t *)(RESET_CONTROLLER_BASE + 0x8u))

/* IO_BANK0 selects the hardware function connected to each GPIO. */
#define IO_BANK0_BASE                0x40014000u
#define GPIO_17_CONTROL_REGISTER      (*(volatile uint32_t *)(IO_BANK0_BASE + 0x08Cu))
#define GPIO_21_CONTROL_REGISTER      (*(volatile uint32_t *)(IO_BANK0_BASE + 0x0ACu))

/* SIO controls GPIO output values and output enables. */
#define SIO_BASE                     0xD0000000u
#define SIO_GPIO_OUTPUT_ENABLE_SET   (*(volatile uint32_t *)(SIO_BASE + 0x024u))
#define SIO_GPIO_OUTPUT_SET          (*(volatile uint32_t *)(SIO_BASE + 0x014u))
#define SIO_GPIO_OUTPUT_CLEAR        (*(volatile uint32_t *)(SIO_BASE + 0x018u))
#define SIO_GPIO_OUTPUT_XOR          (*(volatile uint32_t *)(SIO_BASE + 0x01Cu))

/* PADS_BANK0 configures the electrical pads. */
#define PADS_BANK0_BASE              0x4001C000u
#define GPIO_17_PAD_REGISTER          (*(volatile uint32_t *)(PADS_BANK0_BASE + 0x48u))
#define GPIO_21_PAD_REGISTER          (*(volatile uint32_t *)(PADS_BANK0_BASE + 0x58u))

/* Bit positions in the reset and GPIO registers. */
#define RESET_PADS_BANK0_BIT         (1u << 8)
#define RESET_IO_BANK0_BIT           (1u << 5)
#define RESET_TIMER_BIT              (1u << 21)

#define GPIO_17_BIT_MASK             (1u << 17)
#define GPIO_21_BIT_MASK             (1u << 21)

#define GPIO_FUNCTION_SIO            5u
#define GPIO_PAD_ENABLED             0x10u

#define NVIC_INTERRUPT_SET_ENABLE    (*(volatile uint32_t *)0xE000E100u)
#define NVIC_INTERRUPT_CLEAR_PENDING (*(volatile uint32_t *)0xE000E280u)

/* TIMER_RAW_LOW and ALARM0 use the RP2040 timer's microsecond counter. */
#define TIMER_BASE                   0x40054000u
#define TIMER_RAW_LOW                (*(volatile uint32_t *)(TIMER_BASE + 0x28u))
#define TIMER_ALARM0                 (*(volatile uint32_t *)(TIMER_BASE + 0x10u))
#define TIMER_INTERRUPT_STATUS       (*(volatile uint32_t *)(TIMER_BASE + 0x34u))
#define TIMER_INTERRUPT_ENABLE       (*(volatile uint32_t *)(TIMER_BASE + 0x38u))

#define TIMER_ALARM0_IRQ_MASK        (1u << 0)
#define NVIC_TIMER_IRQ_0_MASK        (1u << 0)
#define BLINK_INTERVAL_US            500000u

void timer_irq_0_handler(void) {
    if ((TIMER_INTERRUPT_STATUS & TIMER_ALARM0_IRQ_MASK) != 0u) {
        TIMER_INTERRUPT_STATUS = TIMER_ALARM0_IRQ_MASK;
        SIO_GPIO_OUTPUT_XOR = GPIO_17_BIT_MASK | GPIO_21_BIT_MASK;
        TIMER_ALARM0 = TIMER_RAW_LOW + BLINK_INTERVAL_US;
    }
}

static void initialize_timer(void) {
    RESETS_RESET_CLEAR = RESET_TIMER_BIT;
    while ((RESETS_RESET_DONE & RESET_TIMER_BIT) == 0u) {}
}

static void initialize_timer_interrupt(void) {
    TIMER_INTERRUPT_STATUS = TIMER_ALARM0_IRQ_MASK;
    TIMER_ALARM0 = TIMER_RAW_LOW + BLINK_INTERVAL_US;
    TIMER_INTERRUPT_ENABLE |= TIMER_ALARM0_IRQ_MASK;
    NVIC_INTERRUPT_CLEAR_PENDING = NVIC_TIMER_IRQ_0_MASK;
    NVIC_INTERRUPT_SET_ENABLE = NVIC_TIMER_IRQ_0_MASK;
}

int main(void) {
    initialize_timer();

    /* Release the GPIO routing and pad-control peripherals from reset. */
    const uint32_t gpio_peripheral_reset_mask =
        RESET_IO_BANK0_BIT | RESET_PADS_BANK0_BIT;
    RESETS_RESET_CLEAR = gpio_peripheral_reset_mask;
    while ((RESETS_RESET_DONE & gpio_peripheral_reset_mask) != gpio_peripheral_reset_mask) {}

    /* Configure the LED pads and route GPIO17 and GPIO21 to SIO. */
    GPIO_17_PAD_REGISTER = GPIO_PAD_ENABLED;
    GPIO_21_PAD_REGISTER = GPIO_PAD_ENABLED;
    GPIO_17_CONTROL_REGISTER = GPIO_FUNCTION_SIO;
    GPIO_21_CONTROL_REGISTER = GPIO_FUNCTION_SIO;

    /* Start with GPIO17 on and GPIO21 off, then enable both outputs. */
    SIO_GPIO_OUTPUT_CLEAR = GPIO_21_BIT_MASK;
    SIO_GPIO_OUTPUT_SET = GPIO_17_BIT_MASK;
    SIO_GPIO_OUTPUT_ENABLE_SET = GPIO_17_BIT_MASK | GPIO_21_BIT_MASK;

    initialize_timer_interrupt();

    while (1) {
        __asm volatile ("wfi");
    }
}