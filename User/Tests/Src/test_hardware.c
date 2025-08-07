#include "test_hardware.h"
void test_hw_gpiod()
{
    for (uint16_t i = 0; i < 20; i++)
    {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
        HAL_Delay(500); // Delay to observe the toggling
    }
}

static void delay_us(uint16_t us)
{
    // Assuming the timer is configured for 1us tick
    __HAL_TIM_SET_COUNTER(get_timer6_handle(), 0);

    while (__HAL_TIM_GET_COUNTER(get_timer6_handle()) < us);
}

void test_hw_timer6()
{
    if (HAL_TIM_Base_Start(get_timer6_handle()) != HAL_OK)
    {
        // Handle error
        Error_Handler();
    }

    for (uint16_t i = 0; i < 200; i++)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0); // Toggle the pin connected to DS18B20
        delay_us(5); // Delay for 50us
    }

    // Stop the timer
    if (HAL_TIM_Base_Stop(get_timer6_handle()) != HAL_OK)
    {
        // Handle error
        Error_Handler();
    }
}

void test_hw_printf(char* str)
{
    printf("Testing printf functionality: %s\r\n", str);
    char* buffer = "Hello from printf_test!\r\n";
    for (uint16_t i = 0; i < 1; i++)
    {
       printf(buffer);
    }
    float x = 3.14f;
    printf("Value of x: %f\r\n", x);
    printf("String: %s\r\n", str);
}