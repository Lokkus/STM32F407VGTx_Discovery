/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "hw_init.h"
#include "test_hardware.h"

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    hw_init();
    //test_hw_timer6();
    test_hw_printf("Hello, STM32F4!\n\r");
    test_read_temperature_in_loop(40); // Read temperature every 40 seconds
    
    while (1);
}