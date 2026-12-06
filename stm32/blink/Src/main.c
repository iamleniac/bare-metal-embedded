#include "stm32f446xx.h"

void GPIO_LED_Init(void);
void TIM2_Interrupt_Init(void);

int main(void)
{
    GPIO_LED_Init(); // Initialize GPIO for LEDs
    TIM2_Interrupt_Init(); // Initialize TIM2 for interrupts

    while (1)
    {
        // Main loop does nothing, LED toggling is handled in the interrupt
    }
}

void GPIO_LED_Init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; // Enable GPIOA clock

    GPIOA->MODER &= ~(GPIO_MODER_MODE5 | GPIO_MODER_MODE6); // Clear mode bits for PA5 and PA6
    GPIOA->MODER |= (GPIO_MODER_MODE5_0 | GPIO_MODER_MODE6_0); // Set PA5 and PA6 as output mode

    GPIOA->BSRR = GPIO_BSRR_BS5 | GPIO_BSRR_BR6; // Set PA5 high and PA6 low (turn on LED1 and turn off LED2)
}

void TIM2_Interrupt_Init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN; // Enable TIM2 clock

    TIM2->PSC = 1600 - 1; // Set prescaler to 1600 (assuming 16 MHz clock, this gives 10 kHz timer clock)
    TIM2->ARR = 5000 - 1; // Set auto-reload value to 5000 (this gives a period of 5000 ms, or 2 Hz frequency)

    TIM2->DIER |= TIM_DIER_UIE; // Enable update interrupt
    NVIC_EnableIRQ(TIM2_IRQn); // Enable TIM2 interrupt in NVIC

    TIM2->EGR = TIM_EGR_UG; // Generate an update event to load the prescaler value
    TIM2->SR &= ~TIM_SR_UIF; // Clear update interrupt flag
    TIM2->CR1 |= TIM_CR1_CEN; // Enable TIM2
}

void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF) // Check if update interrupt flag is set
    {
        TIM2->SR &= ~TIM_SR_UIF; // Clear update interrupt flag

        GPIOA->ODR ^= (GPIO_ODR_OD5 | GPIO_ODR_OD6); // Toggle PA5 and PA6 (LED1 and LED2)
    }
}