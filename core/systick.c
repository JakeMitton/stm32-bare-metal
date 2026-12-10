/* SPDX-License-Identifier: MIT */
/**
 * @file
 * @brief Interrupt handler for SysTick as well as access functions to SysTick
 *
 */

#include "systick.h"
#include "stm32f446_sys.h"

#define STK_CTRL  (*(volatile uint32_t *)0xE000E010)
#define STK_LOAD  (*(volatile uint32_t *)0xE000E014)
#define STK_VAL   (*(volatile uint32_t *)0xE000E018)
#define STK_CTRL_ENABLE (1U << 0)
#define STK_CTRL_TICKINT (1U << 1)
#define STK_CTRL_CLKSOURCE (1U << 2)
#define STK_CTRL_COUNTFLAG (1U << 16)
#define TICKS_PER_SECOND 1000U

static volatile uint32_t systick_total_ticks_in_ms = 0U; 

void SysTick_Handler(void) {
    systick_total_ticks_in_ms++;
}

void SysTick_init(bool enable_exception) {
    STK_LOAD = ((CLOCK_SPEED_IN_HZ / TICKS_PER_SECOND) - 1); 
    STK_VAL = 0;
    if (enable_exception) {
        STK_CTRL = (STK_CTRL_ENABLE | STK_CTRL_TICKINT | STK_CTRL_CLKSOURCE);
    } else {
        STK_CTRL = (STK_CTRL_ENABLE | STK_CTRL_CLKSOURCE);
    }
}

// If exceptions are not enabled this function can be used to check the counterflag bit. 
bool SysTick_countflag_status(void) {
    if (STK_CTRL & STK_CTRL_COUNTFLAG) {
        return true;
    }
    return false;
}

uint32_t SysTick_get_total_ticks(void) {
    return systick_total_ticks_in_ms;
}


