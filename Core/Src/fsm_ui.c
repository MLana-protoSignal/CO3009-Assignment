#include "fsm_ui.h"
#include "fsm_tuning.h"
#include "fsm_traffic.h"
#include "input.h"

static ui_state_t  ui_cur;
static ui_notice_t notice;

void fsm_ui_init(void){
    ui_cur = UI_VIEW_LIGHT;
    setmodes = 0;
    notice = NOTICE_NONE;
}

ui_state_t fsm_ui_state(void){ return ui_cur; }

void ui_goto(ui_state_t next){
    ui_cur = next;
    setmodes = (next >= UI_SET_G1) ? (uint8_t)(next - UI_SET_G1 + 1) : 0;
    if (next == UI_VIEW_TEMP || next == UI_VIEW_HUMI)
        set_timer(TIMER_VIEW, VIEW_TIMEOUT_MS);          /* flag[3] */
    if (next >= UI_SET_G1)
        notice = NOTICE_NONE;
}

void ui_show_notice(ui_notice_t n){
    notice = n;
    set_timer(TIMER_NOTICE, NOTICE_TIME_MS);             /* flag[1] */
}

ui_notice_t ui_notice(void){
    if (notice != NOTICE_NONE && timer_isExpired(TIMER_NOTICE))
        notice = NOTICE_NONE;
    return notice;
}

/* VIEW states --------------------------------------------------------- */
static void fsm_view_run(void){
    if (input_pressed(BTN_SET)){                        /* BTN2: SET from any screen */
        cfg_edit = cfg_pending;                          /* start from the saved values */
        ui_goto(UI_SET_G1);
        return;
    }

    if (input_pressed(BTN_DOWN)){                       /* BTN4: next screen */
        ui_goto((ui_cur == UI_VIEW_HUMI) ? UI_VIEW_LIGHT : (ui_state_t)(ui_cur + 1));
    } else if (input_pressed(BTN_UP) && !traffic_is_manual()){   /* BTN3 (AUTO only): previous */
        ui_goto((ui_cur == UI_VIEW_LIGHT) ? UI_VIEW_HUMI : (ui_state_t)(ui_cur - 1));
    }

    if (ui_cur != UI_VIEW_LIGHT && timer_isExpired(TIMER_VIEW))   /* flag[3]==1 (5 s) */
        ui_goto(UI_VIEW_LIGHT);
}

void fsm_ui_run(void){
    if (ui_cur >= UI_SET_G1) fsm_tuning_run();
    else                     fsm_view_run();
}
