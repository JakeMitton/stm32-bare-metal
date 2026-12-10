/* SPDX-License-Identifier: MIT */
/**
 * @file 
 * @brief Public interface for systick.c 
 *
 */

#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>
#include <stdbool.h>

void SysTick_init(bool enable_exception);

bool SysTick_countflag_status(void);

uint32_t SysTick_get_total_ticks(void);

#endif
