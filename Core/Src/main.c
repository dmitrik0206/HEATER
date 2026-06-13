#include "main.h"

int main(void)
{
    RCC_INIT();
    UART_DMA_INIT();
    TIMERS_Init();
    I2C_INIT();
    LCD_INIT();
    set_name_next_task(ERROR_RECEIVE);
    reset_is_there_error_timer();

    while (true)
    {
        FSM();
    }
}
