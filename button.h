#ifndef BUTTON_H
#define BUTTON_H

#include "main.h"
#include <stdint.h>

#define BUTTON_COUNT           4
#define BUTTON_DEBOUNCE_COUNT  5
#define BUTTON_HOLD_TIME_MS   1000

typedef enum
{
    BUTTON_1 = 0,
    BUTTON_2,
    BUTTON_3,
    BUTTON_4
} Button_ID;

void Button_Init(void);

/* Quet mot nut */
void Button_ScanOne(uint8_t button);

/* Quet tat ca cac nut */
void Button_ScanAll(void);

/* Phat hien nhan moi */
uint8_t isButtonPressed(uint8_t button);

/* Nhan giu du 1 giay */
uint8_t isButtonHeld(uint8_t button);

/* Trang thai dang nhan */
uint8_t isButtonDown(uint8_t button);

#endif