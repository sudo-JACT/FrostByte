#include "main.h"

#include "i2c.h"
#include "led.h"
#include "stm32wlxx_ll_bus.h"
#include "stm32wlxx_ll_gpio.h"
#include "stm32wlxx_nucleo.h"
#include "uart.h"

int main(void) {

    HAL_Init();

    led_init();
    uart_init();
    i2c_init();


    while (1) {
        uprintf("LOL\n");
        BSP_LED_Toggle(LED_GREEN);

        HAL_Delay(500);
    }
}

void Error_Handler(void) {
    __disable_irq();

    while (1) {
    }
}
