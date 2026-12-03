#ifndef __FSM_TRAFFIC_H__
#define __FSM_TRAFFIC_H__

#include "global.h"

/* FSM 1 : 8 states = {AUTO, MAN} x 4 phases. Names read "road1_road2".
 *   phase 0 RED_GREEN : road1 red,   road2 green  (lasts GREEN2)
 *   phase 1 RED_AMBER : road1 red,   road2 amber  (lasts AMBER2)
 *   phase 2 GREEN_RED : road1 green, road2 red    (lasts GREEN1)
 *   phase 3 AMBER_RED : road1 amber, road2 red    (lasts AMBER1)
 * state = (manual ? 4 : 0) | phase  -> toggling AUTO/MAN keeps the phase. */
typedef enum {
    TS_AUTO_RED_GREEN = 0, TS_AUTO_RED_AMBER, TS_AUTO_GREEN_RED, TS_AUTO_AMBER_RED,
    TS_MAN_RED_GREEN  = 4, TS_MAN_RED_AMBER,  TS_MAN_GREEN_RED,  TS_MAN_AMBER_RED
} traffic_state_t;

#define PH_RED_GREEN 0
#define PH_RED_AMBER 1
#define PH_GREEN_RED 2
#define PH_AMBER_RED 3

#define TS_IS_MAN(s)    ((s) >= TS_MAN_RED_GREEN)
#define TS_PHASE(s)     ((s) & 3)
#define TS_MAKE(man, p) ((traffic_state_t)(((man) ? 4 : 0) | ((p) & 3)))
#define TS_NEXT(s)      (((s) + 1) & 3)

void            fsm_traffic_init(void);
void            fsm_traffic_run(void);            /* scheduler task, 10 ms */

/* used by fsm_automatic.c / fsm_manual.c */
void            traffic_goto(traffic_state_t next, uint8_t restart_timer);
traffic_state_t traffic_state(void);

/* read-only info for the display / UI */
uint8_t         traffic_is_manual(void);
light_color_t   traffic_color(road_t road);
int16_t         traffic_remaining(road_t road);   /* seconds, -1 = not known (MAN hold) */

#endif
