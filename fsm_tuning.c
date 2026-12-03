#include "fsm_tuning.h"
#include "fsm_ui.h"
#include "input.h"

/* SET items: G1(0) A1(1) G2(2) A2(3)  ->  road = item >> 1, amber = item & 1 */
static void adjust(int16_t delta){
    uint8_t item  = (uint8_t)(setmodes - 1);
    uint8_t road  = item >> 1;
    uint8_t amber = item & 1;
    uint8_t *p    = amber ? &cfg_edit.amber[road] : &cfg_edit.green[road];
    int16_t lo    = amber ? AMBER_MIN_S : GREEN_MIN_S;
    int16_t hi    = amber ? AMBER_MAX_S : GREEN_MAX_S;
    int16_t v     = (int16_t)(*p) + delta;

    if (v < lo) v = lo;                 /* invalid values are clamped, never stored */
    if (v > hi) v = hi;
    *p = (uint8_t)v;
}

void fsm_tuning_run(void){
    uint8_t item = (uint8_t)(setmodes - 1);

    if (input_pressed(BTN_MODE)){                       /* BTN1: cancel */
        ui_show_notice(NOTICE_CANCELED);
        ui_goto(UI_VIEW_LIGHT);
        return;
    }

    if (input_pressed(BTN_SET)){                        /* BTN2: next item / save */
        if (item == 3){
            cfg_pending = cfg_edit;                      /* loaded at the next cycle start */
            ui_show_notice(NOTICE_SAVED);
            ui_goto(UI_VIEW_LIGHT);
        } else {
            ui_goto((ui_state_t)(fsm_ui_state() + 1));
        }
        return;
    }

    /* BTN3 (+) / BTN4 (-): tap = 1, hold = 1 -> 5 -> 10 per step */
    uint8_t up = input_step(BTN_UP);
    uint8_t dn = input_step(BTN_DOWN);
    if (up || dn) adjust((int16_t)up - (int16_t)dn);
}
