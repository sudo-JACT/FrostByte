#include "i2c.h"

#include "stm32wlxx_ll_bus.h"
#include "stm32wlxx_ll_gpio.h"
#include "stm32wlxx_nucleo.h"


void i2c_init(void) {

    RCC->AHB2ENR |= (1U << 0);
}
