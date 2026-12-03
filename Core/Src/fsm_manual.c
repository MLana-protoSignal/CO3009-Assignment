#include "fsm_traffic.h"
#include "fsm_manual.h"
#include "input.h"

/* MAN states ("traffic officer" mode):
 *  - GREEN/RED phases are HELD until BTN3 is pressed.
 *  - AMBER phases are never held: they end by themselves (flag[0]) so a
 *    forgotten press can never leave a road in amber, and BTN3 is ignored
 *    during amber (amber can not be skipped).
 *  - BTN1 or BTN2 -> back to AUTO with the same phase. BTN2 also opens the
 *    SET screens, so setting times always happens while the lights are AUTO.  */
void fsm_manual_run(void){
    traffic_state_t s = traffic_state();
    uint8_t phase = TS_PHASE(s);
    uint8_t amber = (phase == PH_RED_AMBER || phase == PH_AMBER_RED);

    /* SET screens always run with AUTO lights. Normally BTN2 does that (below); this
     * also covers BTN1 + BTN2 pressed in the same 10 ms frame, where the lights went
     * to MAN while the UI entered SET and BTN3 then moved the phase by mistake. */
    if (setmodes != 0 || input_pressed(BTN_MODE) || input_pressed(BTN_SET)){
        /* held phase: give it a full fresh duration; amber: keep running timer */
        traffic_goto(TS_MAKE(0, phase), !amber);
        return;
    }

    if (amber){
        if (timer_isExpired(TIMER_PHASE))                /* flag[0]==1 */
            traffic_goto(TS_MAKE(1, TS_NEXT(phase)), 0);
    } else if (input_pressed(BTN_UP)){                  /* BTN3 */
        traffic_goto(TS_MAKE(1, TS_NEXT(phase)), 1);
    }
}
