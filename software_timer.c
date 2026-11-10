#include "software_timer.h"

void timer_reset(void){
    timer_count = 0;

    for (int i = 0; i < MAX_TIMER; i++)
    {
        timer_process[i].Time = 0;
        timer_process[i].Flag = 0;
        timer_process[i].Timer_ID = 0;
        timer_process[i].Used = 0;
    }
}

uint16_t set_new_timer(uint32_t TIME){
    /* Prioritize selecting elements that have been declared but not yet reused */
    uint16_t index = 0;
    for (; index < min(MAX_TIMER, timer_count); index++)
    {
        if (timer_process[index].Flag != 1 && timer_process[index].Used == 0){
            break;
        }
    }
        
    if (index < min(MAX_TIMER, timer_count)){
        timer_process[index].Time = TIME / CLOCK_PERIOD_MS;
        timer_process[index].Flag = 0;
        timer_process[index].Timer_ID = index;
        timer_process[index].Used = 1;
        return index;
    }

    /* Check timer_count before using new ID */
    if (timer_count >= MAX_TIMER) return timer_count;

    /* timer_count is valid => Using new ID */
    timer_process[timer_count].Time = TIME / CLOCK_PERIOD_MS;
    timer_process[timer_count].Flag = 0;
    timer_process[timer_count].Timer_ID = timer_count;
    timer_process[timer_count].Used = 1;
    timer_count++;
    return timer_process[timer_count - 1].Timer_ID;
}

void set_timer(uint16_t ID, uint32_t TIME){
    timer_process[ID].Time = TIME / CLOCK_PERIOD_MS;
    timer_process[ID].Flag = 0;
    timer_process[ID].Timer_ID = ID;
    timer_process[ID].Used = 1;
}

void timer_run(void){
    for (int i = 0; i < timer_count; i++)
    {
        if (timer_process[i].Used == 0) continue;
        if (timer_process[i].Time > 0) timer_process[i].Time--;
        if (timer_process[i].Time <= 0){
            timer_process[i].Flag = 1;
            timer_process[i].Used = 0;
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim->Instance == TIM2){
        timer_run();
        SCH_Update();
    }
}
