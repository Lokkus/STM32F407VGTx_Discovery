#include "test_ds18b20_timer.h"
#include "stm32f4xx_hal.h"
#include "lib_DS18B20_timer.h"
#include "main.h"
#include "hw_init.h"
#include <stdio.h>


static void ds18b20_test_init_config(DS18B20_Config* config)
{
    if (config == NULL || config->timerHandle == NULL || config->dataPort == NULL)
    {
        return;
    }
    config->timerHandle = get_timer6_handle();
    config->dataPort = GPIOB; 
    config->dataPin = GPIO_PIN_0;

}

void test_read_rom()
{
    DS18B20_Config config;
    ds18b20_test_init_config(&config);

    HAL_StatusTypeDef status = DS18B20_Init(&config);
    if (status != HAL_OK)
    {
        // Handle initialization error
        return;
    }

    uint8_t rom[8];
    status = DS18B20_ReadROM(&config, rom);
    if (status == HAL_OK)
    {
        // Successfully read ROM code, process or print it
        for (int i = 0; i < 8; i++)
        {
            printf("ROM[%d]: %02X\n\r", i, rom[i]);
        }
    }
    else
    {
        // Handle read error
    }

    DS18B20_DeInit(&config);
}

void test_read_temperature()
{
    DS18B20_Config config;
    ds18b20_test_init_config(&config);

    HAL_StatusTypeDef status = DS18B20_Init(&config);
    if (status != HAL_OK)
    {
        // Handle initialization error
        return;
    }

    float temperature;
    status = DS18B20_ReadTemperature(&config, &temperature);
    if (status == HAL_OK)
    {
        // Successfully read temperature, process or print it
        printf("Current Temperature: %.2f °C\n\r", temperature);
    }
    else
    {
        // Handle read error
    }

    DS18B20_DeInit(&config);
}

void test_read_temperature_in_loop(uint16_t time_in_s)
{
    DS18B20_Config config;
    ds18b20_test_init_config(&config);

    HAL_StatusTypeDef status = DS18B20_Init(&config);
    if (status != HAL_OK)
    {
        // Handle initialization error
        return;
    }

    for (uint16_t i = 0; i < time_in_s; i++)
    {
        float temperature;
        status = DS18B20_ReadTemperature(&config, &temperature);
        if (status == HAL_OK)
        {
            // Successfully read temperature, process or print it
            printf("Current Temperature: %.2f °C\n\r", temperature);
        }
        else
        {
            // Handle read error
            printf("Error reading temperature\n\r");
        }
        HAL_Delay(1000); // Delay between readings
    }

    DS18B20_DeInit(&config);
}



