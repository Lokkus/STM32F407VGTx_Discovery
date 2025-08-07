#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include "lib_DS18B20_timer.h"

void test_read_rom();
void test_read_temperature();
void test_read_temperature_in_loop(uint16_t time_in_s);

#ifdef __cplusplus
}
#endif
