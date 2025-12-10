#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include "pwm.h"

static void clock_setup(void) {
    /* HSE 8MHz → 72MHz system clock */
    rcc_clock_setup_in_hse_8mhz_out_72mhz(); // deprecated, safe for now
}

static void gpio_setup(void) {
    /* Enable GPIOA clock */
    rcc_periph_clock_enable(RCC_GPIOA);

    /* Configure PA0 as output push-pull */
    gpio_set_mode(GPIOA, GPIO_MODE_OUTPUT_2_MHZ, GPIO_CNF_OUTPUT_PUSHPULL, GPIO0);
}

int main(void) {
    clock_setup();
    gpio_setup();
    pwm_setup();  // initialize timer for PWM

    while (1) {
        /* Toggle PA0 every ~500ms */
        gpio_toggle(GPIOA, GPIO0);
        for (volatile int i = 0; i < 800000; i++); // crude delay
    }
}
