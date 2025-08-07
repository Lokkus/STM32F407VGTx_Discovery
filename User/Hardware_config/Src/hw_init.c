/**
 * @file    hw_init.c
 * @author  Lokkus
 * @date    31 Jul 2025
 * @brief   Hardware-initialisation routines for STM32F4-Discovery.
 */

#include "hw_init.h"

/* Private constants ------------------------------------------------------- */
#define SYSCLK_HZ              168000000U   /*!< System-clock frequency after PLL       */
#define TIMER6_PRESCALER       (83U)  /* 1 µs tick at 84 MHz on APB1 */

/* Private variables ------------------------------------------------------- */
static TIM_HandleTypeDef  htim6;
static UART_HandleTypeDef huart1;

/* Forward declarations of local functions --------------------------------- */
static void SystemClock_Config(void);
static void GPIO_Init(void);
static void Timer6_Init(void);
static void UART1_Init(void);

/* Local helper functions -------------------------------------------------- */

/**
 * @brief Configure GPIOs
 *        - PD12–PD15: on-board LEDs (push-pull)
 *        - PB0      : 1-Wire bus (open-drain)
 *        - PB6/PB7  : USART1 TX/RX (AF7)
 */
static void GPIO_Init(void)
{
    /* --- Port D: LEDs ----------------------------------------------------- */
    __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitTypeDef io = {
        .Pin   = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15,
        .Mode  = GPIO_MODE_OUTPUT_PP,
        .Pull  = GPIO_NOPULL,
        .Speed = GPIO_SPEED_FREQ_LOW
    };
    HAL_GPIO_Init(GPIOD, &io);

    /* --- Port B: 1-Wire + USART1 ----------------------------------------- */
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* PB0: 1-Wire open-drain output */
    io.Pin  = GPIO_PIN_0;
    io.Mode = GPIO_MODE_OUTPUT_OD;
    HAL_GPIO_Init(GPIOB, &io);

    /* PB6/PB7: USART1 alternate function */
    io.Pin       = GPIO_PIN_6 | GPIO_PIN_7;
    io.Mode      = GPIO_MODE_AF_PP;
    io.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    io.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOB, &io);
}

/**
 * @brief Configure Timer 6 as a basic up-counter with 1 µs resolution
 *        and the maximum period (0xFFFF).
 */
static void Timer6_Init(void)
{
    __HAL_RCC_TIM6_CLK_ENABLE();

    htim6.Instance               = TIM6;
    htim6.Init.Prescaler         = TIMER6_PRESCALER;
    htim6.Init.CounterMode       = TIM_COUNTERMODE_UP;
    htim6.Init.Period            = 0xFFFF;
    htim6.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if (HAL_TIM_Base_Init(&htim6) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief Configure USART1 to 115200 baud, 8N1, no flow control.
 */
static void UART1_Init(void)
{
    __HAL_RCC_USART1_CLK_ENABLE();

    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = 115200U;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart1) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief System-clock tree: HSE (8 MHz) → PLL ×168 / 2 → 168 MHz SYSCLK.
 */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    osc.OscillatorType      = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState            = RCC_HSE_ON;
    osc.PLL.PLLState        = RCC_PLL_ON;
    osc.PLL.PLLSource       = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLM            = 4;
    osc.PLL.PLLN            = 168;
    osc.PLL.PLLP            = RCC_PLLP_DIV2;
    osc.PLL.PLLQ            = 4;

    if (HAL_RCC_OscConfig(&osc) != HAL_OK) {
        Error_Handler();
    }

    clk.ClockType      = RCC_CLOCKTYPE_HCLK  | RCC_CLOCKTYPE_SYSCLK |
                         RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV4;
    clk.APB2CLKDivider = RCC_HCLK_DIV2;

    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_5) != HAL_OK) {
        Error_Handler();
    }
}

/* Public functions -------------------------------------------------------- */

void hw_init(void)
{
    HAL_Init();            /* Defensive: no-op if already called in startup */
    SystemClock_Config();
    GPIO_Init();
    Timer6_Init();
    UART1_Init();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
        /* Add breakpoint or LED blinking here if desired */
    }
}

int _write(int file, char *ptr, int len)
{
    /* Redirect printf to USART1 */
    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    return len;
}

/* Handle accessors -------------------------------------------------------- */
TIM_HandleTypeDef *get_timer6_handle(void)   { return &htim6; }
UART_HandleTypeDef *get_uart1_handle(void)   { return &huart1; }
