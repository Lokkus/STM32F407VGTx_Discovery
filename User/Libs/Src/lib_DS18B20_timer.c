#include "lib_DS18B20_timer.h"

/* --------------------------------------------------------------------------
 * Internal helper: micro-second busy-wait using the configured timer
 * --------------------------------------------------------------------------*/
static void DS18B20_DelayUs(DS18B20_Config *cfg, uint32_t us)
{
    __HAL_TIM_SET_COUNTER(cfg->timerHandle, 0U);
    while (__HAL_TIM_GET_COUNTER(cfg->timerHandle) < us) { }
}

/* --------------------------------------------------------------------------
 * Driver initialisation / de-initialisation
 * --------------------------------------------------------------------------*/
HAL_StatusTypeDef DS18B20_Init(DS18B20_Config *cfg)
{
    if (!cfg || !cfg->timerHandle || !cfg->dataPort) {
        return HAL_ERROR;
    }
    HAL_TIM_Base_Start(cfg->timerHandle);
    return HAL_OK;
}

void DS18B20_DeInit(DS18B20_Config *cfg)
{
    HAL_TIM_Base_Stop(cfg->timerHandle);
}

/* --------------------------------------------------------------------------
 * 1-Wire low-level primitives
 * --------------------------------------------------------------------------*/
static HAL_StatusTypeDef DS18B20_ResetPulse(DS18B20_Config *cfg)
{
    /* Master pulls bus low for ≥ 480 µs */
    HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_RESET);
    DS18B20_DelayUs(cfg, 480U);

    /* Release bus and wait 15-60 µs for presence pulse */
    HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_SET);
    DS18B20_DelayUs(cfg, 70U);

    uint8_t presence = (uint8_t)HAL_GPIO_ReadPin(cfg->dataPort, cfg->dataPin);

    /* Wait the remainder of the timeslot */
    DS18B20_DelayUs(cfg, 410U);
    return (presence == 0U) ? HAL_OK : HAL_ERROR;
}

static void DS18B20_WriteBit(DS18B20_Config *cfg, uint8_t bitVal)
{
    HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_RESET);

    if (bitVal) {
        DS18B20_DelayUs(cfg, 6U);
        HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_SET);
        DS18B20_DelayUs(cfg, 64U);
    } else {
        DS18B20_DelayUs(cfg, 60U);
        HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_SET);
        DS18B20_DelayUs(cfg, 10U);
    }
}

static uint8_t DS18B20_ReadBit(DS18B20_Config *cfg)
{
    HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_RESET);
    DS18B20_DelayUs(cfg, 6U);

    HAL_GPIO_WritePin(cfg->dataPort, cfg->dataPin, GPIO_PIN_SET);
    DS18B20_DelayUs(cfg, 9U);

    uint8_t bitVal = (uint8_t)HAL_GPIO_ReadPin(cfg->dataPort, cfg->dataPin);

    DS18B20_DelayUs(cfg, 55U);
    return bitVal;
}

static void DS18B20_WriteByte(DS18B20_Config *cfg, uint8_t byteVal)
{
    for (uint8_t i = 0U; i < 8U; i++) {
        DS18B20_WriteBit(cfg, byteVal & 0x01U);
        byteVal >>= 1U;
    }
}

static uint8_t DS18B20_ReadByte(DS18B20_Config *cfg)
{
    uint8_t byteVal = 0U;

    for (uint8_t i = 0U; i < 8U; i++) {
        byteVal >>= 1U;
        if (DS18B20_ReadBit(cfg)) {
            byteVal |= 0x80U;
        }
    }
    return byteVal;
}

/* --------------------------------------------------------------------------
 * CRC-8 (polynomial x^8 + x^5 + x^4 + 1, reflected 0x8C)
 * --------------------------------------------------------------------------*/
static uint8_t DS18B20_Crc8Byte(uint8_t crc, uint8_t byte)
{
    for (uint8_t i = 0U; i < 8U; i++) {
        uint8_t mix = (crc ^ byte) & 0x01U;
        crc >>= 1U;
        if (mix) {
            crc ^= 0x8CU;
        }
        byte >>= 1U;
    }
    return crc;
}

static uint8_t DS18B20_Crc8Buffer(const uint8_t *buf, int len)
{
    uint8_t crc = 0U;
    for (int i = 0; i < len; i++) {
        crc = DS18B20_Crc8Byte(crc, buf[i]);
    }
    return crc;
}

/* --------------------------------------------------------------------------
 * ROM commands
 * --------------------------------------------------------------------------*/
HAL_StatusTypeDef DS18B20_ReadROM(DS18B20_Config *cfg, uint8_t *rom)
{
    if (!rom) {
        return HAL_ERROR;
    }
    if (DS18B20_ResetPulse(cfg) != HAL_OK) {
        return HAL_ERROR;
    }

    DS18B20_WriteByte(cfg, DS18B20_CMD_READ_ROM);

    for (uint8_t i = 0U; i < 8U; i++) {
        rom[i] = DS18B20_ReadByte(cfg);
    }

    return (DS18B20_Crc8Buffer(rom, 7) == rom[7]) ? HAL_OK : HAL_ERROR;
}

/* --------------------------------------------------------------------------
 * Temperature conversion
 * --------------------------------------------------------------------------*/
static void DS18B20_StartConversion(DS18B20_Config *cfg)
{
    DS18B20_ResetPulse(cfg);
    DS18B20_WriteByte(cfg, DS18B20_CMD_SKIP_ROM);   /* single device on bus */
    DS18B20_WriteByte(cfg, DS18B20_CMD_CONVERT_T);
}

HAL_StatusTypeDef DS18B20_ReadTemperature(DS18B20_Config *cfg, float *temperature)
{
    if (!temperature) {
        return HAL_ERROR;
    }

    DS18B20_StartConversion(cfg);

    /* Maximum conversion time for 12-bit resolution. */
    HAL_Delay(750U);

    DS18B20_ResetPulse(cfg);
    DS18B20_WriteByte(cfg, DS18B20_CMD_SKIP_ROM);
    DS18B20_WriteByte(cfg, DS18B20_CMD_READ_SCRATCH);

    uint8_t lsb = DS18B20_ReadByte(cfg);
    uint8_t msb = DS18B20_ReadByte(cfg);

    int16_t raw = (int16_t)((msb << 8) | lsb);
    *temperature = raw * 0.0625f;   /* 1 LSB = 0.0625 °C */

    return HAL_OK;
}