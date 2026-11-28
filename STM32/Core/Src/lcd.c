#include "main.h"
#include "lcd.h"

// TODO: 7-bit address from the I2C scan (step 3.4); HAL wants it shifted left by 1
#define LCD_ADDR            (0x00 << 1)

extern I2C_HandleTypeDef hi2c1;

void lcd_init(void) {
    // TODO: init sequence for the LCD's I2C backpack (4-bit mode, display on, clear)
}

void lcd_clear(void) {
    // TODO
}

void lcd_set_cursor(int row, int col) {
    // TODO
    (void)row;
    (void)col;
}

void lcd_print_string(const char *text) {
    // TODO
    (void)text;
}

void lcd_print_number(int value) {
    // TODO
    (void)value;
}
