#ifndef __FSM_UI_H__
#define __FSM_UI_H__

#include "global.h"

/* FSM 2 : LCD user interface.
 *   VIEW : LIGHT -> TEMP -> HUMI (BTN4 next, BTN3 previous in AUTO, 5 s timeout)
 *   SET  : G1 -> A1 -> G2 -> A2 (BTN2 next / save, BTN3 +, BTN4 -, BTN1 cancel) */
typedef enum {
    UI_VIEW_LIGHT = 0, UI_VIEW_TEMP, UI_VIEW_HUMI,
    UI_SET_G1, UI_SET_A1, UI_SET_G2, UI_SET_A2
} ui_state_t;

typedef enum { NOTICE_NONE = 0, NOTICE_SAVED, NOTICE_CANCELED } ui_notice_t;

void        fsm_ui_init(void);
void        fsm_ui_run(void);              /* scheduler task, 10 ms */

void        ui_goto(ui_state_t next);      /* used by fsm_tuning.c  */
ui_state_t  fsm_ui_state(void);
void        ui_show_notice(ui_notice_t n);
ui_notice_t ui_notice(void);               /* NOTICE_NONE once it timed out */

#endif
