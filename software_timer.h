#ifndef __SOFTWARE_TIMER__
#define __SOFTWARE_TIMER__

#include "main.h"
#include "scheduler.h"

#define CLOCK_PERIOD_MS 10
#define TIMER_SET_SUCCESSFULLY 0
#define TIMER_SET_FAILED 1

typedef struct timer_manage_t {
    uint32_t Time;
    uint8_t *Flag;
    uint32_t Timer_ID;
    struct timer_manage_t *next;
} timer_manage;

void timer_init(void);
uint8_t* set_timer(uint32_t, uint32_t);
void timer_run(void);
void timer_start(TIM_HandleTypeDef*);
uint32_t timer_Num(void);

#endif