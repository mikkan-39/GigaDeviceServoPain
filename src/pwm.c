#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/timer.h>

void pwm_setup(void) {
    /* Enable TIM1 clock */
    rcc_periph_clock_enable(RCC_TIM1);

    /* Configure TIM1: upcounting, edge-aligned */
    timer_set_mode(TIM1, TIM_CR1_CKD_CK_INT, TIM_CR1_CMS_EDGE, TIM_CR1_DIR_UP);

    /* Set prescaler and period for ~1kHz PWM */
    timer_set_prescaler(TIM1, 71);  // 72MHz / (71+1) = 1MHz timer clock
    timer_set_period(TIM1, 999);    // 1MHz / 1000 = 1kHz PWM

    /* Enable PWM on channel 1 (PA8 on GD32F130) */
    timer_enable_oc_output(TIM1, TIM_OC1);
    timer_set_oc_mode(TIM1, TIM_OC1, TIM_OCM_PWM1);
    timer_set_oc_value(TIM1, TIM_OC1, 500);  // 50% duty cycle

    /* Enable counter */
    timer_enable_counter(TIM1);
}
