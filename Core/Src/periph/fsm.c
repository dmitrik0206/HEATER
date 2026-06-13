#include "main.h"

static volatile TASK_STATE task_state;

void (*main_functions[6])(void) = {
    TIM2_StartOnePulse, TIM2_StartErrorTimer, UART_TX, UART_RX, ENABLE_HEAT, PRINT_LCD_DATA
};

STATE_CURRENT_TASK get_state_current_task(void)
{
    return task_state.state_current_task;
}

void set_state_current_task(const STATE_CURRENT_TASK state_current_task)
{
    task_state.state_current_task = state_current_task;
}

TASK_NAME get_name_next_task(void)
{
    return task_state.next_task;
}

void set_name_next_task(const TASK_NAME name_next_task)
{
    task_state.next_task = name_next_task;
    task_state.state_current_task = FINISHED;
}

void FSM(void)
{
    if (get_state_current_task())
    {
        main_functions[get_name_next_task()]();
    }
}