#include "main.h"

static bool is_there_error_i2c = false;

void I2C_INIT(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN; // Enable GPIO PORT B and Alt. Func. Clock
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN; // Enable I2C1 Clock

    GPIOB->CRL |= GPIO_CRL_CNF6 | GPIO_CRL_CNF7 | GPIO_CRL_MODE6_0 | GPIO_CRL_MODE7_0;

    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    I2C1->CR2 |= 36; // PCLK1 = 36 Мгц
    I2C1->CCR |= 180;
    I2C1->TRISE |= 37;
    I2C1->CR1 |= I2C_CR1_PE;
}



bool get_is_there_error_i2c(void)
{
    return is_there_error_i2c;
}

static void set_is_there_error_i2c(void)
{
    is_there_error_i2c = true;
}

void I2C_SEND_4_BYTES(const uint8_t* data)
{
    const uint32_t timeout = GetTick();
    uint8_t size = 4;
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB))
    {
        if (TIMEOUT_I2C_SEND(timeout))
        {
            set_is_there_error_i2c();
            return;
        }
    }
    I2C1->DR = LCD_ADDR;
    while (!(I2C1->SR1 & I2C_SR1_ADDR))
    {
        if (TIMEOUT_I2C_SEND(timeout))
        {
            set_is_there_error_i2c();
            return;
        }
    }
    uint8_t temp __attribute__((unused)) = I2C1->SR2;
    while (size--)
    {
        I2C1->DR = *data++;
        while (!(I2C1->SR1 & I2C_SR1_TXE))
        {
            if (TIMEOUT_I2C_SEND(timeout))
            {
                set_is_there_error_i2c();
                return;
            }
        }
    }
    while (!(I2C1->SR1 & I2C_SR1_BTF))
    {
        if (TIMEOUT_I2C_SEND(timeout))
        {
            set_is_there_error_i2c();
            return;
        }
    }
    I2C1->CR1 |= I2C_CR1_STOP;
}
