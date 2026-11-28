#ifndef INC_LCD_H_
#define INC_LCD_H_

void lcd_init(void);
void lcd_clear(void);
void lcd_set_cursor(int row, int col);
void lcd_print_string(const char *text);
void lcd_print_number(int value);

#endif /* INC_LCD_H_ */
