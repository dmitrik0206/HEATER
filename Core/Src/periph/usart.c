#include "main.h"

static void uart_gpio_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    GPIOA->CRL &= ~(GPIO_CRL_MODE2 | GPIO_CRL_CNF2 |
                    GPIO_CRL_MODE3 | GPIO_CRL_CNF3);

    GPIOA->CRL |= GPIO_CRL_CNF2_1 |
    GPIO_CRL_MODE2_0 | GPIO_CRL_CNF3_0;
/*
    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1 |
        GPIO_CRL_MODE2 | GPIO_CRL_CNF2 |
        GPIO_CRL_MODE3 | GPIO_CRL_CNF3);

    GPIOA->CRL |= GPIO_CRL_MODE1_1 | GPIO_CRL_CNF2_1 |
        GPIO_CRL_MODE2 | GPIO_CRL_CNF3_0;
*/
}

/* -------------------- USART2 init -------------------- */
static void uart_init(void)
{
    USART2->BRR = 0x0EA6; // 36 MHz / (16*9600) = 234.375 → 0x0EA6

    USART2->CR3 |= USART_CR3_DMAT | USART_CR3_DMAR; // DMA enable
    USART2->CR1 |= USART_CR1_TE | USART_CR1_RE | USART_CR1_UE; // TX, RX, USART enable
    USART2->CR1 &= ~USART_CR1_TCIE; // disable TC interrupt initially

    //NVIC_SetPriority(USART2_IRQn, 0);
    NVIC_EnableIRQ(USART2_IRQn);
   // NVIC_SetPriority(DMA1_Channel6_IRQn, 0);
    NVIC_EnableIRQ(DMA1_Channel6_IRQn);
}

/* -------------------- Init wrapper -------------------- */
void UART_DMA_INIT(void)
{
    uart_gpio_init();
    uart_init();
}

/* -------------------- Start TX with DMA (Ch7) -------------------- */
void UART_TX(void)
{
    set_state_current_task(RUNNING);
    //UART_RTS_ON();
    static uint8_t txBuf[8] = {0x01, 0x03, 0x01, 0x01, 0x00, 0x02, 0x94, 0x37};

    /* 1) Скинути TC перед стартом */
    USART2->SR &= ~USART_SR_TC;

    /* 2) Налаштувати DMA1 Channel 7 (TX) */
    DMA1_Channel7->CCR &= ~DMA_CCR_EN;
    DMA1_Channel7->CPAR = (uint32_t)&USART2->DR;
    DMA1_Channel7->CMAR = (uint32_t)txBuf;
    DMA1_Channel7->CNDTR = 8;

    DMA1_Channel7->CCR =
        DMA_CCR_MINC | // memory increment
        DMA_CCR_DIR | // mem->periph
        DMA_CCR_PL_0; // medium priority

    /* 3) Увімкнути DMA */
    DMA1_Channel7->CCR |= DMA_CCR_EN;

    /* 4) Увімкнути TCIE тільки тепер */
    USART2->CR1 |= USART_CR1_TCIE;
}

/* -------------------- RX one-shot (DMA Ch6) -------------------- */
void UART_RX(void)
{
    set_state_current_task(RUNNING);
    DMA1_Channel6->CCR &= ~DMA_CCR_EN;

    DMA1_Channel6->CPAR = (uint32_t)&USART2->DR;
    DMA1_Channel6->CMAR = (uint32_t)get_rx_buffer();
    DMA1_Channel6->CNDTR = 9;

    DMA1_Channel6->CCR =
        DMA_CCR_MINC | // memory increment
        DMA_CCR_TCIE | // interrupt on transfer complete
        DMA_CCR_PL_0; // medium priority

    DMA1_Channel6->CCR |= DMA_CCR_EN;
}

/* -------------------- IRQ Handlers -------------------- */
void USART2_IRQHandler(void)
{
    if (USART2->SR & USART_SR_TC && USART2->CR1 & USART_CR1_TCIE)
    {
        USART2->CR1 &= ~USART_CR1_TCIE;
        //UART_RTS_OFF();
        set_name_next_task(RECEIVE_DATA);
    }
}

void DMA1_Channel6_IRQHandler(void)
{
    if (DMA1->ISR & DMA_ISR_TCIF6)
    {
        DMA1->IFCR = DMA_IFCR_CTCIF6;
        TIM2_STOP();
        set_name_next_task(CALC_DATA);
    }
}
