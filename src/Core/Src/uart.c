#include "uart.h"

#include "stm32wlxx_ll_bus.h"
#include "stm32wlxx_ll_gpio.h"
#include "stm32wlxx_nucleo.h"


void uart_init(void) {

    RCC->AHB2ENR |= (1UL << 0U);


    GPIOA->MODER &= ~(3U << 4);
    GPIOA->MODER |= (2U << 4);

    GPIOA->MODER &= ~(3U << 6);
    GPIOA->MODER |= (2U << 6);


    GPIOA->AFR[0] &= ~(0xFU << 8);
    GPIOA->AFR[0] |= (8U << 8);

    GPIOA->AFR[0] &= ~(0xFU << 12);
    GPIOA->AFR[0] |= (8U << 12);


    RCC->CR |= (1U << 8);

    while ((RCC->CR & (1U << 10)) == 0) {
    }


    RCC->CCIPR &= ~(3U << 10);
    RCC->CCIPR |= (2U << 10);


    RCC->APB1ENR2 |= (1U << 0);


    LPUART1->PRESC = 0;
    LPUART1->BRR = 0x8AE4;

    LPUART1->CR1 = 0;
    LPUART1->CR2 = 0;
    LPUART1->CR3 = 0;

    LPUART1->CR1 |= (1U << 3);
    // LPUART1->CR1 |= (1U << 2);
    LPUART1->CR1 |= (1U << 0);
}


void send_char_uart(char c) {

    while ((LPUART1->ISR & (1U << 7)) == 0U) {
    }

    LPUART1->TDR = c;
}


char uart_receive_char(void) {
    while ((LPUART1->ISR & (1U << 5)) == 0U) {
    }

    return (char)LPUART1->RDR;
}


void uprintf(const char* string) {

    while (*string) {

        send_char_uart(*string++);
    }
}

