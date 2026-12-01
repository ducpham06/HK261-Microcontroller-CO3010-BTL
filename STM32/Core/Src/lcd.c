#include "main.h"
#include "lcd.h"

// TODO: 7-bit address from the I2C scan (step 3.4). Common values: 0x27, 0x3F, 0x21.
#define LCD_ADDR            (0x27 << 1)

// PCF8574 backpack wiring (the usual one): P0 = RS, P2 = EN, P3 = backlight, P4-P7 = D4-D7
#define LCD_RS              0x01
#define LCD_EN              0x04
#define LCD_BACKLIGHT       0x08

extern I2C_HandleTypeDef hi2c1;

// 4-bit mode: send the high half, then the low half, each latched by an EN pulse
static void lcd_send(uint8_t value, uint8_t rs) {
    uint8_t high = (value & 0xF0) | rs | LCD_BACKLIGHT;
    uint8_t low = (uint8_t)(value << 4) | rs | LCD_BACKLIGHT;
    uint8_t data[4] = {high | LCD_EN, high, low | LCD_EN, low};
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data, 4, 10);
}

// Only used while switching the LCD to 4-bit mode
static void lcd_send_half(uint8_t half) {
    uint8_t data[2] = {half | LCD_EN | LCD_BACKLIGHT, half | LCD_BACKLIGHT};
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, data, 2, 10);
}

// Call before the scheduler starts (it waits about 60 ms)
void lcd_init(void) {
    HAL_Delay(50);              // LCD power-up
    lcd_send_half(0x30);
    HAL_Delay(5);
    lcd_send_half(0x30);
    HAL_Delay(1);
    lcd_send_half(0x30);
    HAL_Delay(1);
    lcd_send_half(0x20);        // 4-bit mode
    HAL_Delay(1);

    lcd_send(0x28, 0);          // 2 lines, 5x8 font
    lcd_send(0x08, 0);          // Display off
    lcd_clear();
    lcd_send(0x06, 0);          // Cursor moves right after each character
    lcd_send(0x0C, 0);          // Display on, cursor hidden
}

// Takes about 2 ms: use at start-up or on a mode change, not in every refresh
void lcd_clear(void) {
    lcd_send(0x01, 0);
    HAL_Delay(2);
}

// row 0-1, col 0-15
void lcd_set_cursor(int row, int col) {
    lcd_send(0x80 | (uint8_t)(row * 0x40 + col), 0);
}

void lcd_print_string(const char *text) {
    while (*text) {
        lcd_send((uint8_t)*text, LCD_RS);
        text++;
    }
}

void lcd_print_number(int value) {
    char text[12];
    int i = 11;
    text[i] = '\0';

    unsigned int digits = (unsigned int)value;
    if (value < 0) digits = 0u - digits;

    do {
        i--;
        text[i] = (char)('0' + digits % 10);
        digits /= 10;
    } while (digits > 0);

    if (value < 0) text[--i] = '-';
    lcd_print_string(&text[i]);
}
