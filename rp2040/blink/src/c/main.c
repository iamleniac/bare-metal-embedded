#include <stdint.h>

/* Reset controller: release peripherals and check when they are ready. */
#define RESET_CONTROLLER_BASE        0x4000C000u
#define RESETS_RESET_CLEAR           (*(volatile uint32_t *)(RESET_CONTROLLER_BASE + 0x3000u))
#define RESETS_RESET_DONE            (*(volatile uint32_t *)(RESET_CONTROLLER_BASE + 0x8u))

/* IO_BANK0 selects the hardware function connected to GPIO25. */
#define IO_BANK0_BASE                0x40014000u
#define GPIO_17_CONTROL_REGISTER      (*(volatile uint32_t *)(IO_BANK0_BASE + 0x08Cu))
#define GPIO_21_CONTROL_REGISTER      (*(volatile uint32_t *)(IO_BANK0_BASE + 0x0ACu))

/* SIO controls GPIO output values and output enables. */
#define SIO_BASE                     0xD0000000u
#define SIO_GPIO_OUTPUT_ENABLE_SET   (*(volatile uint32_t *)(SIO_BASE + 0x024u))
#define SIO_GPIO_OUTPUT_SET          (*(volatile uint32_t *)(SIO_BASE + 0x014u))
#define SIO_GPIO_OUTPUT_CLEAR        (*(volatile uint32_t *)(SIO_BASE + 0x018u))

/* PADS_BANK0 configures the electrical pad connected to GPIO25. */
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

/* TIMER_RAW_LOW counts elapsed time in microseconds. */
#define TIMER_BASE                   0x40054000u
#define TIMER_RAW_LOW                (*(volatile uint32_t *)(TIMER_BASE + 0x28u))

static void initialize_timer(void) {
    RESETS_RESET_CLEAR = RESET_TIMER_BIT;
    while ((RESETS_RESET_DONE & RESET_TIMER_BIT) == 0u) {}
}

static void wait_microseconds(uint32_t duration_in_microseconds) {
    uint32_t start_time_us = TIMER_RAW_LOW;

    while ((uint32_t)(TIMER_RAW_LOW - start_time_us) < duration_in_microseconds) {
    }
}

int main(void) {
    initialize_timer();

    /* Release the GPIO routing and pad-control peripherals from reset. */
    const uint32_t gpio_peripheral_reset_mask =
        RESET_IO_BANK0_BIT | RESET_PADS_BANK0_BIT;
    RESETS_RESET_CLEAR = gpio_peripheral_reset_mask;
    while ((RESETS_RESET_DONE & gpio_peripheral_reset_mask) != gpio_peripheral_reset_mask) {}

    /* Enable the pad input and route GPIO25 to the SIO GPIO controller. */
    GPIO_17_PAD_REGISTER = GPIO_PAD_ENABLED;
    GPIO_21_PAD_REGISTER = GPIO_PAD_ENABLED;
    GPIO_17_CONTROL_REGISTER = GPIO_FUNCTION_SIO;
    GPIO_21_CONTROL_REGISTER = GPIO_FUNCTION_SIO;

    /* Start low, then enable GPIO25 as an output. */
    SIO_GPIO_OUTPUT_CLEAR = GPIO_17_BIT_MASK;
    SIO_GPIO_OUTPUT_CLEAR = GPIO_21_BIT_MASK;
    SIO_GPIO_OUTPUT_ENABLE_SET = GPIO_17_BIT_MASK;
    SIO_GPIO_OUTPUT_ENABLE_SET = GPIO_21_BIT_MASK;

    while (1) {
        SIO_GPIO_OUTPUT_SET = GPIO_21_BIT_MASK;
        wait_microseconds(500000u);
        SIO_GPIO_OUTPUT_CLEAR = GPIO_21_BIT_MASK;
        SIO_GPIO_OUTPUT_SET = GPIO_17_BIT_MASK;
        wait_microseconds(500000u);
        SIO_GPIO_OUTPUT_CLEAR = GPIO_17_BIT_MASK;
    }
}