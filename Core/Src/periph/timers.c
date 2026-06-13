#include "main.h"

static volatile uint32_t uwTick = 0;
static bool is_there_error = false;

static bool get_is_there_error_timer(void) {
    return is_there_error;
}

static void set_is_there_error_timer(void) {
    is_there_error = true;
}

void reset_is_there_error_timer(void) {
    is_there_error = false;
}

// --- GPIO PB0 як вихід TIM3_CH3 ---
static void GPIO_Init_PB10(void) {
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO->MAPR &= ~AFIO_MAPR_TIM2_REMAP; // очистити
    AFIO->MAPR |= (AFIO_MAPR_TIM2_REMAP_1 | AFIO_MAPR_TIM2_REMAP_0); // FULL REMAP

    // PB10 як AF PP
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    GPIOB->CRH &= ~(GPIO_CRH_MODE10 | GPIO_CRH_CNF10);
    GPIOB->CRH |= (GPIO_CRH_MODE10_0) | // 2 MHz
            (GPIO_CRH_CNF10_1);
}

static void TIM2_Init_OnePulse(void) {
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    TIM2->PSC = 14399;
    TIM2->ARR = 14999;
    TIM2->CCR3 = 0;
    // PWM mode 1 on CH3
    TIM2->CCMR2 |= (6 << TIM_CCMR2_OC3M_Pos); // PWM mode 1

    TIM2->CCER |= TIM_CCER_CC3E; // enable channel 3, active high
    TIM2->CR1 |= TIM_CR1_OPM; // auto-reload preload
    TIM2->DIER |= (TIM_DIER_UIE | TIM_DIER_CC3IE);
    NVIC_EnableIRQ(TIM2_IRQn);
}

// SysTick Init: 1мс
static void SysTick_Init(void) {
    SysTick->LOAD = 72000 - 1; // 72MHz/1000 - 1
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;
}

void TIMERS_Init(void) {
    GPIO_Init_PB10();
    TIM2_Init_OnePulse();
    SysTick_Init();
}


void TIM2_StartOnePulse(void) {
    set_state_current_task(RUNNING);
    // Скидаємо лічильник і прапори
    TIM2->CNT = 0;
    // Знову вмикаємо вихід
    TIM2->CCER |= TIM_CCER_CC3E;
    // Запуск
    TIM2->CR1 |= TIM_CR1_CEN;
}


void TIM2_StartErrorTimer(void) {
    set_state_current_task(RUNNING);
    get_is_there_error_timer() ? PRINT_LCD_ERROR() : set_is_there_error_timer();
    // Скидаємо лічильник і прапори
    TIM2->CNT = 0;
    // Запуск
    TIM2->CR1 |= TIM_CR1_CEN;
    set_name_next_task(SEND_DATA);
}

void TIM2_STOP(void) {
    TIM2->CR1 &= ~TIM_CR1_CEN;
    reset_is_there_error_timer();
}

// --- Обробник переривання ---
void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_CC3IF) {
        TIM2->SR &= ~TIM_SR_CC3IF;
        // Після одноразового запуску — вимикаємо вихід
        TIM2->CCER &= ~TIM_CCER_CC3E;
        //GPIOB->BSRR = GPIO_BSRR_BR10; // зразу посадимо в 0
    }
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF;
        set_name_next_task(ERROR_RECEIVE);
    }
}

void SysTick_Handler(void) {
    uwTick++;
}

uint32_t GetTick(void) {
    return uwTick;
}

bool TIMEOUT_I2C_SEND(const uint32_t timeout) {
    return GetTick() - timeout > I2C_TIMEOUT;
}

void DELAY_MS(const uint32_t Delay) {
    const uint32_t start = GetTick();
    while (GetTick() - start < Delay) {
        __WFI();
    }
}
