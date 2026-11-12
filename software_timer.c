#include "software_timer.h"

void timer_init(void){
    timer_count = 0;
    timer_head = NULL;
}

uint8_t* set_timer(uint16_t ID, uint32_t TIME){
    uint32_t time_tick = TIME / CLOCK_PERIOD_MS;
    uint32_t key = timer_Lock();
    if(timer_head == NULL){
        struct timer_manage *timer_add = malloc(sizeof(struct timer_manage));
        if(timer_add == NULL){
            timer_Unlock(key);
            return NULL;
        }
        
        timer_add->Time = time_tick;                  
        timer_add->Flag = malloc(sizeof(uint8_t));
        *(timer_add->Flag) = 0;
        timer_add->Timer_ID = ID;
        timer->next = NULL;
        timer_head = timer_add;

        timer_count++;
        timer_Unlock(key);
        return timer_add->Flag;
    }

    if(timer_head->TimerID == ID){
        struct timer_manage *timer_delete = timer_head;
        timer_head = timer_head->next;
        if (timer_delete->Flag != 1) timer_count--;
        free(timer_delete);
        timer_Unlock(key);
        return set_timer(ID, TIME);
    }
    
    struct timer_manage *timer_current = timer_head;
    while(timer_current->next != NULL){
        if(timer_current->next->TimerID == ID){
            struct timer_manage *timer_delete = timer_current->next;
            timer_current->next = timer_delete->next;
            if (timer_delete->Flag != 1) timer_count--;
            free(timer_delete);
            timer_current = NULL;
            timer_Unlock(key);
            return set_timer(ID, TIME);
        }
        
        timer_current = timer_current->next;
    }
    timer_current = NULL;

    if(timer_head->Time > time_tick){
        struct timer_manage *timer_add = malloc(sizeof(struct timer_manage));
        if(timer_add == NULL){
            timer_current = NULL;

            timer_Unlock(key);
            return NULL;
        }
        
        timer_add->Time = time_tick;                 
        timer_add->Flag = malloc(sizeof(uint8_t));
        *(timer_add->Flag) = 0;
        timer_head->Time = timer_head->Time - time_tick;
        timer_add->Timer_ID = ID;

        SCH_count++;
        timer_Unlock(key);
        return timer_add->Flag;
    }

    timer_current = timer_head;
    uint32_t time_sum = 0;
    while(timer_current->next != NULL){
        if(timer_current->next->Time + time_sum > time_tick){
            struct timer_manage *SCH_task_add = malloc(sizeof(struct timer_manage));
            if(time_add == NULL){
                time_current = NULL;

                timer_Unlock(key);
                return NULL;
            }

            timer_add->Time = time_tick - time_sum;          
            if(timer_current->next != NULL) timer_current->next->Time = timer_current->next->Time - TIME;
            timer_add->Flag = malloc(sizeof(uint8_t));
            *(timer_add->Flag) = 0;
            timer_add->Timer_ID = ID;
            timer_add->next = timer_current->next;
            timer_current->next = timer_add;

            timer_count++;
            timer_current = NULL;
            timer_Unlock(key);
            return timer_add->Flag;
        }
        
        time_sum += timer_current->Time; 
        timer_current = timer_current->next;
    }

    struct timer_manage *timer_add = malloc(sizeof(struct timer_manage));
    if(timer_add == NULL){
        timer_current = NULL;

        timer_Unlock(key);
        return NULL;
    }
    timer_add->Time = time_tick - time_sum - timer_current->Time;   
    timer_add->Flag = malloc(sizeof(uint8_t));
    *(timer_add->Flag) = 0;
    timer_add->TaskID = ID;
    timer_add->next = NULL;
    timer_current->next = SCH_task_add;

    timer_count++;
    timer_current = NULL;
    timer_Unlock(key);
    return timer_add->Flag;
}

void timer_run(void){
    if (timer_cout == 0) return;

    struct timer_manage *timer_current = timer_head;
    if (timer_current->Time > 0) timer_current->Time--;
    if (timer_current->Time <= 0) {
        while (timer_current->next != NULL && timer_current->Time <= 0)
        {
            *(timer_current->Flag) = 1;
            timer_count--;
            timer_current = timer_current->next;   
        }
        if (timer_current->Time <= 0) {
            *(timer_current->Flag) = 1;
            timer_count--;
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim->Instance == TIM2){
        timer_run();
        SCH_Update();
    }
}
