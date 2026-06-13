#pragma once
#include "stm32f1xx.h"
#include "stdbool.h"

#define LCD_ADDR           (0x27<<1) //(0x3F<<1)
//#define UART_RTS_ON()      (GPIOA->BSRR = GPIO_BSRR_BS1)
//#define UART_RTS_OFF()     (GPIOA->BSRR = GPIO_BSRR_BR1)
#define MIN_BAT_VOLTAGE    (285)    // must be x 10;
#define LOAD_POWER         (1500 * 100) // must be x 100;
#define I2C_TIMEOUT        (10) // (MS) timeout for send one char;

typedef struct
{
    int16_t  a;
    uint16_t v;
    uint16_t w;
    uint16_t p;
} Battery;

typedef enum { ON_TIMER, ERROR_RECEIVE, SEND_DATA, RECEIVE_DATA, CALC_DATA, PRINT_DATA } TASK_NAME;
typedef enum { RUNNING, FINISHED } STATE_CURRENT_TASK;
typedef enum { COMMAND, DATA } TYPE_SEND_I2C;

typedef struct { TASK_NAME next_task; STATE_CURRENT_TASK state_current_task; } TASK_STATE;

void RCC_INIT(void);
void TIMERS_Init(void);
void UART_DMA_INIT(void);
void UART_TX(void);
void UART_RX(void);
void TIM2_StartOnePulse(void);
void TIM2_StartErrorTimer(void);
void TIM2_STOP(void);
bool IS_TRUE_RECEIVED(const uint8_t*);
void ENABLE_HEAT(void);
void I2C_INIT(void);
void I2C_SEND_4_BYTES(const uint8_t*);
void LCD_INIT(void);
void PRINT_LCD_ERROR(void);
void PRINT_LCD_DATA(void);
uint32_t GetTick(void);
bool TIMEOUT_I2C_SEND(uint32_t);
void DELAY_MS(uint32_t);
STATE_CURRENT_TASK get_state_current_task(void);
void set_state_current_task(STATE_CURRENT_TASK);
TASK_NAME get_name_next_task(void);
void set_name_next_task(TASK_NAME);
void reset_is_there_error_timer(void);
bool get_is_there_error_i2c(void);
uint16_t get_voltage_battery(void);
int16_t get_current_battery(void);
uint16_t get_power_battery(void);
uint16_t get_percent_battery(void);
uint8_t* get_rx_buffer(void);
void FSM(void);