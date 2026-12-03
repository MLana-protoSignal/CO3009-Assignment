#ifndef LED_H
#define LED_H

#include "main.h"
#include <stdint.h>

/* 4 trang thai cua module den */
typedef enum
{
    LED_STATE_OFF = 0,
    LED_STATE_YELLOW,
    LED_STATE_GREEN,
    LED_STATE_RED

} LED_State;


/* LED don LD2 */
void LED_Init(void);
void LED_On(void);
void LED_Off(void);
void LED_Toggle(void);
uint8_t LED_IsOn(void);


/* Dieu khien module den bang 2 chan A va B */
void LED_ModuleSetState(
    GPIO_TypeDef *portA,
    uint16_t pinA,
    GPIO_TypeDef *portB,
    uint16_t pinB,
    LED_State state
);


/* Dieu khien module TL1 */
void LED_TL1_SetState(LED_State state);


/* Dieu khien module TL2 */
void LED_TL2_SetState(LED_State state);

#endif