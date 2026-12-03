#include "fsm_traffic.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "traffic_light.h"

static traffic_state_t state;

/* colour of {road1, road2} in each phase. A phase is one row, so two green
 * roads at the same time is impossible by construction. */
static const light_color_t phase_color[4][NUM_ROADS] = {
    { LIGHT_RED,   LIGHT_GREEN },   /* RED_GREEN */
    { LIGHT_RED,   LIGHT_AMBER },   /* RED_AMBER */
    { LIGHT_GREEN, LIGHT_RED   },   /* GREEN_RED */
    { LIGHT_AMBER, LIGHT_RED   }    /* AMBER_RED */
};

static uint32_t phase_duration_s(uint8_t phase){
    switch (phase){
        case PH_RED_GREEN: return cfg_active.green[ROAD_2];
        case PH_RED_AMBER: return cfg_active.amber[ROAD_2];
        case PH_GREEN_RED: return cfg_active.green[ROAD_1];
        default:           return cfg_active.amber[ROAD_1];
    }
}

void fsm_traffic_init(void){
    state = TS_AUTO_RED_GREEN;
    traffic_set(ROAD_1, phase_color[PH_RED_GREEN][ROAD_1]);
    traffic_set(ROAD_2, phase_color[PH_RED_GREEN][ROAD_2]);
    set_timer(TIMER_PHASE, phase_duration_s(PH_RED_GREEN) * 1000UL);
}

/* The only place where the state changes and the lights are written. */
void traffic_goto(traffic_state_t next, uint8_t restart_timer){
    uint8_t phase = TS_PHASE(next);

    /* A new cycle starts when phase 0 is entered from another phase:
     * this is the only moment the saved settings are loaded, so both roads
     * always run one consistent set of times. */
    if (phase == PH_RED_GREEN && TS_PHASE(state) != PH_RED_GREEN)
        cfg_apply_pending();

    state = next;
    traffic_set(ROAD_1, phase_color[phase][ROAD_1]);
    traffic_set(ROAD_2, phase_color[phase][ROAD_2]);
    if (restart_timer)
        set_timer(TIMER_PHASE, phase_duration_s(phase) * 1000UL);
}

void fsm_traffic_run(void){
    if (TS_IS_MAN(state)) fsm_manual_run();
    else                  fsm_automatic_run();
}

traffic_state_t traffic_state(void){ return state; }
uint8_t traffic_is_manual(void){ return TS_IS_MAN(state); }
light_color_t traffic_color(road_t road){ return phase_color[TS_PHASE(state)][road]; }

int16_t traffic_remaining(road_t road){
    uint8_t phase = TS_PHASE(state);
    light_color_t color = phase_color[phase][road];
    uint32_t ms = timer_Remaining(TIMER_PHASE);
    int16_t r = (int16_t)((ms + 999) / 1000);

    if (TS_IS_MAN(state))                       /* green/red are held by the officer */
        return (color == LIGHT_AMBER) ? r : -1;

    if (color == LIGHT_RED){                    /* red lasts until the other road's amber ends */
        if (road == ROAD_1 && phase == PH_RED_GREEN) r += cfg_active.amber[ROAD_2];
        if (road == ROAD_2 && phase == PH_GREEN_RED) r += cfg_active.amber[ROAD_1];
    }
    return r;
}
