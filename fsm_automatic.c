#include "fsm_traffic.h"
#include "fsm_automatic.h"
#include "input.h"

/* AUTO states: the phase timer (flag[0]) moves to the next phase.
 * BTN1 -> MAN, keeping the same phase and the running timer (no glitch). */
void fsm_automatic_run(void){
    traffic_state_t s = traffic_state();

    if (setmodes == 0 && input_pressed(BTN_MODE)){      /* BTN1 && setmodes==0 */
        traffic_goto(TS_MAKE(1, TS_PHASE(s)), 0);
        return;
    }
    if (timer_isExpired(TIMER_PHASE))                    /* flag[0]==1 */
        traffic_goto(TS_MAKE(0, TS_NEXT(TS_PHASE(s))), 1);
}
