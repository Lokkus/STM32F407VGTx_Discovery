#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include "test_ds18b20_timer.h"
#include "hw_init.h"

void test_hw_gpiod();
void test_hw_timer6();
void test_hw_printf(char* str);
TIM_HandleTypeDef* get_timer6_handle();
UART_HandleTypeDef* get_uart1_handle();

#ifdef __cplusplus
}
#endif