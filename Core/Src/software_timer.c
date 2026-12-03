#include "software_timer.h"

/*
 * Delta-list software timer (same algorithm as before):
 *   - the list is sorted by expiry time, every node stores the time RELATIVE
 *     to the previous node, so timer_run() only touches the head -> O(1).
 *
 * Changes versus the first version:
 *   - No malloc/free any more. Every timer ID owns one static node and one
 *     static flag. The old code never freed the malloc'ed flag (memory leak on
 *     every timeout) and called free() inside the interrupt (not safe while
 *     the main loop is inside malloc()).
 *   - The flag pointer returned by set_timer() stays valid forever.
 *   - Added timer_isExpired() and timer_Remaining() (used for the LCD countdown).
 */

static volatile uint32_t timer_count;
static timer_manage *timer_head;
static timer_manage timer_pool[MAX_TIMER];
static volatile uint8_t timer_flags[MAX_TIMER];

static inline uint32_t timer_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void timer_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}

void timer_init(void){
    uint32_t i;
    timer_count = 0;
    timer_head = NULL;
    for (i = 0; i < MAX_TIMER; i++){
        timer_flags[i] = 0;
        timer_pool[i].Time = 0;
        timer_pool[i].Flag = (uint8_t*)&timer_flags[i];
        timer_pool[i].Timer_ID = i;
        timer_pool[i].next = NULL;
    }
}

uint8_t* set_timer(uint32_t ID, uint32_t TIME){
    if (ID >= MAX_TIMER) return NULL;

    uint32_t time_tick = TIME / CLOCK_PERIOD_MS;
    timer_manage *node = &timer_pool[ID];
    timer_manage **pp;
    uint32_t key = timer_Lock();

    /* 1. If this ID is already running, unlink it and give its remaining
          time to the node behind it (keeps the delta list consistent). */
    pp = &timer_head;
    while (*pp != NULL){
        if (*pp == node){
            *pp = node->next;
            if (*pp != NULL) (*pp)->Time += node->Time;
            timer_count--;
            break;
        }
        pp = &(*pp)->next;
    }

    /* 2. Find the insert position: skip every node that expires before (or
          at the same time as) the new one, consuming its delta. */
    uint32_t rest = time_tick;
    pp = &timer_head;
    while (*pp != NULL && (*pp)->Time <= rest){
        rest -= (*pp)->Time;
        pp = &(*pp)->next;
    }

    /* 3. Insert and fix the delta of the node behind. */
    timer_flags[ID] = 0;
    node->Time = rest;
    node->next = *pp;
    if (node->next != NULL) node->next->Time -= rest;
    *pp = node;
    timer_count++;

    timer_Unlock(key);
    return node->Flag;
}

void timer_run(void){
    if (timer_count == 0) return;

    if (timer_head->Time > 0) timer_head->Time--;
    while (timer_head != NULL && timer_head->Time == 0){
        *(timer_head->Flag) = 1;
        timer_head = timer_head->next;
        timer_count--;
    }
}

void timer_start(TIM_HandleTypeDef* htim_run){
    HAL_TIM_Base_Start_IT(htim_run);
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim->Instance == TIM2){
        timer_run();
        SCH_Update();
    }
}

uint32_t timer_Num(void){
    return timer_count;
}

uint8_t timer_isExpired(uint32_t ID){
    if (ID >= MAX_TIMER) return 0;
    return timer_flags[ID];
}

uint32_t timer_Remaining(uint32_t ID){
    if (ID >= MAX_TIMER) return 0;
    uint32_t key = timer_Lock();
    uint32_t sum = 0;
    timer_manage *p = timer_head;
    while (p != NULL){
        sum += p->Time;
        if (p->Timer_ID == ID){
            timer_Unlock(key);
            return sum * CLOCK_PERIOD_MS;
        }
        p = p->next;
    }
    timer_Unlock(key);
    return 0;
}
