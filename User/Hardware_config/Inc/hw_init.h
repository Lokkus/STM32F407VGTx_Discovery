/**
 * @file    hw_init.h
 * @author  Lokkus
 * @date    31 Jul 2025
 * @brief   Minimal HAL-based hardware-initialisation layer for STM32F4-Discovery.
 *
 * The module exposes a single entry point — @ref hw_init — plus accessors that
 * return the HAL handles of the peripherals it configures.  This prevents other
 * translation units from declaring their own global handles.
 *
 * @note    Implementation resides in @ref hw_init.c.
 */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdio.h>

/* Public API --------------------------------------------------------------- */

/**
 * @brief Complete initialisation of the system clock and the peripherals
 *        declared in this module.
 *
 * Call this function once, as early as possible in @c main().
 */
void hw_init(void);

/**
 * @brief Default blocking error handler.
 *
 * Because the symbol is weak, the application may override it with its own
 * implementation.
 */
void Error_Handler(void);

/**
 * @brief Get a pointer to the Timer 6 handle created by @ref hw_init.
 */
TIM_HandleTypeDef *get_timer6_handle(void);

/**
 * @brief Get a pointer to the USART1 handle created by @ref hw_init.
 */
UART_HandleTypeDef *get_uart1_handle(void);

#ifdef __cplusplus
}
#endif
