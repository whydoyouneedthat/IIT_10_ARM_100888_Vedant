
#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;

// Change to 0x3F if your LCD uses that address
#define LCD_ADDRESS (0x27 << 1)

// PCF8574 pin mapping
#define RS 0x01
#define EN 0x04
#define BL 0x08

static void lcd_write(uint8_t data)
{
    uint8_t value = data | BL;

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);

    value |= EN;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);

    HAL_Delay(1);

    value &= ~EN;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS,
                            &value, 1, HAL_MAX_DELAY);
}

static void lcd_send(uint8_t data, uint8_t mode)
{
    uint8_t high = (data & 0xF0) | mode;
    uint8_t low = ((data << 4) & 0xF0) | mode;

    lcd_write(high);
    lcd_write(low);
}

void lcd_send_cmd(char cmd)
{
    lcd_send((uint8_t)cmd, 0x00);

    if ((uint8_t)cmd == 0x01 ||
        (uint8_t)cmd == 0x02)
    {
        HAL_Delay(2);
    }
}

void lcd_send_data(char data)
{
    lcd_send((uint8_t)data, RS);
}

void lcd_send_string(char *str)
{
    while (*str)
    {
        lcd_send_data(*str);
        str++;
    }
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);
}

void lcd_init(void)
{
    HAL_Delay(50);

    // Initialize LCD in 4-bit mode
    lcd_write(0x30);
    HAL_Delay(5);

    lcd_write(0x30);
    HAL_Delay(1);

    lcd_write(0x30);
    HAL_Delay(1);

    lcd_write(0x20);
    HAL_Delay(1);

    lcd_send_cmd(0x28); // 4-bit, 2-line mode
    lcd_send_cmd(0x0C); // Display ON, cursor OFF
    lcd_send_cmd(0x06); // Auto increment cursor
    lcd_send_cmd(0x01); // Clear display
}
/*
 * lcd.c
 *
 *  Created on: 29-Dec-2026
 *      Author: Prajol
 */


