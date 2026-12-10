/* SPDX-License-Identifier: MIT */
/**
 * @file
 * @brief Makes the built in LED on an STM32F446RE blink
 *
 */

#include "stm32f446_regs.h"
#include "stm32f446_sys.h"
#include "systick.h"
#include <stdint.h>
#include <stdbool.h>

#define GPIOA_MODER_P5_MASK (3U << 10)
#define GPIOA_MODER_P5_OUTPUT (1U << 10)
#define RCC_AHB1ENR_GPIOAEN (1U << 0)
#define GPIOA_BSRR_BS5 (1U << 5)
#define GPIOA_BSRR_BR5 (1U << (5+16))
#define TOGGLE_INTERVAL_IN_MS 1000U

static void clock_init(void) {
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
}

static bool led_toggle_due(uint32_t ticks_at_last_toggle, uint32_t toggle_interval_in_ms) {
    uint32_t total_ticks = SysTick_get_total_ticks();
    if (total_ticks - ticks_at_last_toggle >= toggle_interval_in_ms) {
        return true;
    }
    return false;
}

int main(void) {
    clock_init();

    //Set pin PA5 to output mode
    GPIOA_MODER &= ~GPIOA_MODER_P5_MASK;
    GPIOA_MODER |= GPIOA_MODER_P5_OUTPUT;

    SysTick_init(true);

    bool led_state = false;
    uint32_t ticks_at_last_toggle = 0;

    while (1) {
        if (led_toggle_due(ticks_at_last_toggle, TOGGLE_INTERVAL_IN_MS)) {
            if (led_state) {
                GPIOA_BSRR = GPIOA_BSRR_BR5;
                led_state = false;
            } else {
                GPIOA_BSRR = GPIOA_BSRR_BS5;
                led_state = true;
            }
            ticks_at_last_toggle += TOGGLE_INTERVAL_IN_MS;
        }
    }
}
