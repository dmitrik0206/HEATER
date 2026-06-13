#include "main.h"

/* === System Clock 72MHz from HSE (8MHz) === */
static void SystemClock_Config(void)
{
    /* 1. Увімкнути HSE */
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY))
    {
    }

    /* 2. Flash latency = 2 WS (72MHz) */
    FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    /* 3. PLL source = HSE, PLLMUL = 9 → 8MHz * 9 = 72MHz */
    RCC->CFGR = RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9
        | RCC_CFGR_HPRE_DIV1 /* AHB = 72 */
        | RCC_CFGR_PPRE1_DIV2 /* APB1 = 36 */
        | RCC_CFGR_PPRE2_DIV1; /* APB2 = 72 */

    /* 4. Увімкнути PLL */
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY))
    {
    }

    /* 5. Перемикаємо SYSCLK на PLL */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL)
    {
    }
}

static void SWD_Enable(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
    /* залишає SWDIO+SWCLK, відключає JTAG */
}

void RCC_INIT(void)
{
    SystemClock_Config();
    SWD_Enable();
}
