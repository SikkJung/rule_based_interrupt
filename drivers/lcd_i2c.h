#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <avr/io.h>
#include "../config.h"

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_print(const char *str);
void lcd_print_number(int32_t num);
void lcd_display_status(RiskLevel level);

#endif // LCD_I2C_H
