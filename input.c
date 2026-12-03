#include "input.h"

/* Hold acceleration (ticks of 10 ms):
 *   tap                 -> 1
 *   hold  0.5 s .. 1.5 s -> 1 every 200 ms
 *   hold  1.5 s .. 3 s   -> 5 every 100 ms
 *   hold  > 3 s          -> 10 every 100 ms
 * e.g. 5 -> 60 takes about 2.5 s of holding instead of 55 presses.        */
#define HOLD_START_TICKS 50
#define HOLD_FAST_TICKS  150
#define HOLD_TURBO_TICKS 300

static uint8_t  ev_press[BUTTON_COUNT];
static uint8_t  ev_step[BUTTON_COUNT];
static uint16_t hold[BUTTON_COUNT];

void input_init(void){
    uint8_t i;
    Button_Init();
    for (i = 0; i < BUTTON_COUNT; i++){
        ev_press[i] = 0;
        ev_step[i]  = 0;
        hold[i]     = 0;
    }
}

void input_task(void){
    uint8_t i;
    Button_ScanAll();                                  /* debounce is done by button.c */

    for (i = 0; i < BUTTON_COUNT; i++){
        ev_press[i] = isButtonPressed(i);
        ev_step[i]  = 0;

        if (ev_press[i]){
            hold[i] = 0;
            ev_step[i] = 1;
        } else if (isButtonDown(i)){
            if (hold[i] < 0xFFFF) hold[i]++;
            if (hold[i] >= HOLD_START_TICKS){
                uint16_t t = hold[i] - HOLD_START_TICKS;
                if (hold[i] < HOLD_FAST_TICKS){
                    if (t % 20 == 0) ev_step[i] = 1;
                } else if (t % 10 == 0){
                    ev_step[i] = (hold[i] < HOLD_TURBO_TICKS) ? 5 : 10;
                }
            }
        } else {
            hold[i] = 0;
        }
    }
}

uint8_t input_pressed(uint8_t id){
    return (id < BUTTON_COUNT) ? ev_press[id] : 0;
}

uint8_t input_step(uint8_t id){
    return (id < BUTTON_COUNT) ? ev_step[id] : 0;
}
