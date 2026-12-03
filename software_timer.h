#ifndef __SOFTWARE_TIMER__
#define __SOFTWARE_TIMER__

#include "main.h"
#include "scheduler.h"

#define CLOCK_PERIOD_MS 10
#define MAX_TIMER 8                 /* valid timer IDs: 0 .. MAX_TIMER-1 */
#define TIMER_SET_SUCCESSFULLY 0
#define TIMER_SET_FAILED 1

typedef struct timer_manage_t {
    uint32_t Time;                  /* delta time (ticks) relative to previous node */
    uint8_t *Flag;                  /* timeout flag of this timer (1 = expired) */
    uint32_t Timer_ID;
    struct timer_manage_t *next;
} timer_manage;

void      timer_init(void);
uint8_t*  set_timer(uint32_t, uint32_t);   /* (ID, TIME ms) -> pointer to its flag, NULL if ID invalid */
void      timer_run(void);                 /* call from the 10 ms timer interrupt */
void      timer_start(TIM_HandleTypeDef*);
uint32_t  timer_Num(void);                 /* number of running timers */
uint8_t   timer_isExpired(uint32_t ID);    /* 1 if the timer has timed out */
uint32_t  timer_Remaining(uint32_t ID);    /* remaining time in ms, 0 if not running */

#endif
