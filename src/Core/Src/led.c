#include "led.h"

#include "stm32wlxx_ll_bus.h"
#include "stm32wlxx_ll_gpio.h"
#include "stm32wlxx_nucleo.h"


void led_init(void) {

    RCC->AHB2ENR |= (1UL << 1U);

    (void)RCC->AHB2ENR;

    GPIOB->MODER &= ~(3UL << LEDSHIFT);
    GPIOB->MODER |= (1UL << LEDSHIFT);

    GPIOB->OTYPER &= ~LEDMASK;

    GPIOB->OSPEEDR &= ~(3UL << LEDSHIFT);

    GPIOB->PUPDR &= ~(3UL << LEDSHIFT);

    GPIOB->BSRR = (LEDMASK << 16U);
}

