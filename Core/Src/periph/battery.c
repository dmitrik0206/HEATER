#include <main.h>

static Battery battery;
static uint8_t rxBuf[9];

uint16_t get_voltage_battery(void)
{
    return battery.v;
}

int16_t get_current_battery(void)
{
    return battery.a;
}

uint16_t get_power_battery(void)
{
    return battery.w;
}

uint16_t get_percent_battery(void)
{
    return battery.p;
}

uint8_t* get_rx_buffer(void)
{
    return rxBuf;
}

static bool is_sun_enough(void)
{
    battery.v = (uint16_t)rxBuf[3] << 8 | rxBuf[4];
    battery.a = (int16_t)(rxBuf[5] << 8 | rxBuf[6]) / -10;
    battery.w = 0;
    battery.p = 0;
    if (battery.a > 1 && battery.v >= MIN_BAT_VOLTAGE)
    {
        battery.w = battery.v * battery.a / 10;
        battery.p = 1000 / (LOAD_POWER / battery.w / 10);
        if (battery.p > 99) battery.p = 100;
        return true;
    }
    return false;
}

void ENABLE_HEAT(void)
{
    set_state_current_task(RUNNING);
    if (IS_TRUE_RECEIVED(rxBuf) && is_sun_enough())
    {
        TIM2->CCR3 = battery.p * 100; // 10000 is max
    }
    set_name_next_task(PRINT_DATA);
}
