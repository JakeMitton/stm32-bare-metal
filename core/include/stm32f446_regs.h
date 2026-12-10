/* SPDX-License-Identifier: MIT */
/**
 * @file
 * @brief Register definitions for the STM32F446RE.
 *
 */

#ifndef STM32F446RE_REGS_H
#define STM32F446RE_REGS_H

#include <stdint.h>

#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)
#define GPIOA_BSRR (*(volatile uint32_t *) 0x40020018)

#endif
