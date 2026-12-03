#ifndef __INPUT_H__
#define __INPUT_H__

#include "global.h"
#include "button.h"      /* team driver: Button_ScanAll, isButtonPressed, isButtonDown */

/* 4 buttons. Role depends on the screen, see README. */
#define BTN_MODE   BUTTON_1   /* BTN1 : AUTO <-> MAN        | in SET: cancel            */
#define BTN_SET    BUTTON_2   /* BTN2 : enter SET / next item / save                    */
#define BTN_UP     BUTTON_3   /* BTN3 : SET: +  | MAN: next phase | AUTO: previous screen */
#define BTN_DOWN   BUTTON_4   /* BTN4 : SET: -  | AUTO/MAN: next screen                  */

void    input_init(void);
void    input_task(void);              /* scheduler task, period 10 ms */

/* Events are valid for ONE frame (until the next input_task call).
 * button.c's isButtonPressed() clears itself after one read, so it can feed
 * only ONE reader. This layer reads it once per tick and lets every FSM see
 * the same event in that tick. */
uint8_t input_pressed(uint8_t id);     /* 1 on the (debounced) press edge          */
uint8_t input_step(uint8_t id);        /* 0, or 1 / 5 / 10 : press + hold repeat    */

#endif
