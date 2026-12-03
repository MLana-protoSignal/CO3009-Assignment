#ifndef LCD_H
#define LCD_H

#include "main.h"
#include <stdint.h>

#define LCD_ADDRESS  (0x21 << 1)

/* LCD 20x4 */
#define LCD_20X4

void LCD_Init(I2C_HandleTypeDef *hi2c);

/* Goi lien tuc trong while(1) */
void LCD_Task(void);

/* 1 = da khoi tao xong va hang doi rong */
uint8_t LCD_IsIdle(void);

void LCD_Clear(void);

void LCD_SetCursor(uint8_t row, uint8_t col);

void LCD_SendString(char *str);

void LCD_SendNumber(int32_t number);

void LCD_SendFloat(float number, uint8_t decimal);

void LCD_Backlight(uint8_t state);

#endif
