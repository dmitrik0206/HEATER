#include "main.h"
#include "stdio.h"

static void lcd_send(const uint8_t data, const TYPE_SEND_I2C type_send)
{
    static uint8_t data_u, data_l;
    static uint8_t data_t[4];
    data_u = data & 0xf0;
    data_l = data << 4 & 0xf0;
    data_t[0] = data_u | 0x0C | type_send;
    data_t[1] = data_u | 0x08 | type_send;
    data_t[2] = data_l | 0x0C | type_send;
    data_t[3] = data_l | 0x08 | type_send;
    I2C_SEND_4_BYTES(data_t);
}

static void lcd_send_string(const char* str)
{
    while (*str) lcd_send((uint8_t)*str++, DATA);
}

void LCD_INIT(void)
{
    DELAY_MS(40);
    lcd_send(0x30, COMMAND);
    DELAY_MS(10);
    lcd_send(0x02, COMMAND);
    DELAY_MS(10);
    lcd_send(0x0C, COMMAND);
    DELAY_MS(10);
    lcd_send(0x01, COMMAND);
    DELAY_MS(10);
}

void PRINT_LCD_ERROR(void)
{
    if (get_is_there_error_i2c()) return;
    static const char *charge = " NO CONNECTION  ";
    static const char *heat   = "TO THE INVERTER ";
    lcd_send(0x80, COMMAND); // set cursor to first line
    lcd_send_string(charge);
    lcd_send(0xC0, COMMAND); // set cursor to second line
    lcd_send_string(heat);
}

void PRINT_LCD_DATA(void)
{
    // for 2004: 1-0x80, 2-0xC0, 3-0x9C, 4-0xD4
    set_state_current_task(RUNNING);
    if (get_is_there_error_i2c())
    {
        set_name_next_task(ON_TIMER);
        return;
    }
    static char s[22];
    static const char *charge = "%2d,%dV CHARGE%3dA";
    static const char *heat   = "%4dW  HEAT %3d%%";
    const uint16_t int_voltage = get_voltage_battery() / 10;
    const uint16_t frac_voltage = get_voltage_battery() % 10;
    snprintf(s, 22, charge, int_voltage, frac_voltage, get_current_battery());
    lcd_send(0x80, COMMAND); // set cursor to first line
    lcd_send_string(s);
    snprintf(s, 22, heat, get_power_battery(), get_percent_battery());
    lcd_send(0xC0, COMMAND); // set cursor to second line
    lcd_send_string(s);
    set_name_next_task(ON_TIMER);
}