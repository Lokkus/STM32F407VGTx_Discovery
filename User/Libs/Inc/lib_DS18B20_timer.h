#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"

/* ---------------------------------------------------------------------- */
/* 1-Wire command set                                                     */
/* ---------------------------------------------------------------------- */
#define DS18B20_CMD_READ_ROM        0x33U
#define DS18B20_CMD_MATCH_ROM       0x55U
#define DS18B20_CMD_SKIP_ROM        0xCCU
#define DS18B20_CMD_SEARCH_ROM      0xF0U
#define DS18B20_CMD_ALARM_SEARCH    0xECU
#define DS18B20_CMD_CONVERT_T       0x44U
#define DS18B20_CMD_READ_SCRATCH    0xBEU
#define DS18B20_CMD_WRITE_SCRATCH   0x4EU
#define DS18B20_CMD_COPY_SCRATCH    0x48U
#define DS18B20_CMD_RECALL_E2       0xB8U
#define DS18B20_CMD_READ_PWR_SUPPLY 0xB4U

/**
 * @brief Hardware abstraction describing how the sensor is wired to the MCU.
 */
typedef struct
{
    TIM_HandleTypeDef *timerHandle;  /**< Timer used for micro-second delays. */
    GPIO_TypeDef      *dataPort;     /**< GPIO port used as 1-Wire data line. */
    uint16_t           dataPin;      /**< GPIO pin number of the data line.   */
} DS18B20_Config;

/* ---------------------------------------------------------------------- */
/* Public API                                                             */
/* ---------------------------------------------------------------------- */

/**
 * @brief Initialise the driver (starts the timer).
 * @param[in] cfg  Pointer to a pre-filled configuration structure.
 * @retval HAL_OK      Successful initialisation.
 * @retval HAL_ERROR   Invalid argument(s).
 */
HAL_StatusTypeDef DS18B20_Init(DS18B20_Config *cfg);

/**
 * @brief De-initialise the driver (stops the timer).
 * @param[in] cfg  Pointer to the configuration structure.
 */
void DS18B20_DeInit(DS18B20_Config *cfg);

/**
 * @brief Start a temperature conversion and read the result.
 * @note  Blocks for up to 750 ms (12-bit resolution worst-case time).
 * @param[in]  cfg         Pointer to the configuration structure.
 * @param[out] temperature Result in °C.
 * @retval HAL_OK      Success.
 * @retval HAL_ERROR   Null pointer or 1-Wire error.
 */
HAL_StatusTypeDef DS18B20_ReadTemperature(DS18B20_Config *cfg, float *temperature);

/**
 * @brief Read the 64-bit ROM code and verify the CRC-8.
 * @param[in]  cfg Pointer to the configuration structure.
 * @param[out] rom Eight-byte buffer to receive the ROM code.
 * @retval HAL_OK    CRC matches, data valid.
 * @retval HAL_ERROR Communication error or CRC mismatch.
 */
HAL_StatusTypeDef DS18B20_ReadROM(DS18B20_Config *cfg, uint8_t *rom);

#ifdef __cplusplus
}
#endif
