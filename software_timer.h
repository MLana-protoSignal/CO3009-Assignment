#ifndef __SOFTWARE_TIMER__
#define __SOFTWARE_TIMER__

#include "main.h"
#include "scheduler.h"

#define CLOCK_PERIOD_MS 10
#define MAX_TIMER 256

typedef struct {
    uint32_t Time;
    uint16_t Timer_ID;
    uint8_t Flag;
    uint8_t Used;
} timer_manage ;

uint16_t timer_count;
struct timer_manage timer_process[256]; 

void timer_reset(void);
uint16_t set_new_timer(uint32_t);
void set_timer(uint16_t, uint32_t);
void timer_run(void);

#endif