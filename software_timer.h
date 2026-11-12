#ifndef __SOFTWARE_TIMER__
#define __SOFTWARE_TIMER__

#include "main.h"
#include "scheduler.h"

#define CLOCK_PERIOD_MS 10
#define TIMER_SET_SUCCESSFULLY 0
#define TIMER_SET_FAILED 1

typedef struct {
    uint32_t Time;
    uint8_t *Flag;
    uint32_t Timer_ID;
    struct timer_manage *next;
} timer_manage;

static volatile uint32_t timer_count_tick;
static volatile uint32_t timer_count;
static volatile struct timer_manage *timer_head;

static inline uint32_t timer_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void timer_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}

uint8_t read_timer_flag(uint8_t*);
uint8_t* set_timer(uint32_t, uint32_t);
void timer_run(void);

#endif