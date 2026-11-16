#include "software_timer.h"

static volatile uint32_t timer_count;
static timer_manage *timer_head;

static inline uint32_t timer_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void timer_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}

void timer_init(void){
    timer_count = 0;
    timer_head = NULL;
}

uint8_t* set_timer(uint32_t ID, uint32_t TIME){
    uint32_t time_tick = TIME / CLOCK_PERIOD_MS;
    uint32_t key = timer_Lock();
    if(timer_head == NULL){
        timer_manage *timer_add = (timer_manage*)malloc(sizeof(timer_manage));
        if(timer_add == NULL){
            timer_Unlock(key);
            return NULL;
        }
                       
        timer_add->Flag = (uint8_t*)malloc(sizeof(uint8_t));
        if(timer_add->Flag == NULL){
            free(timer_add);
            timer_Unlock(key);
            return NULL;
        }
        *(timer_add->Flag) = 0;
        timer_add->Time = time_tick;   
        timer_add->Timer_ID = ID;
        timer_add->next = NULL;
        timer_head = timer_add;

        timer_count++;
        timer_Unlock(key);
        return timer_add->Flag;
    }

    if(timer_head->Timer_ID == ID){
        timer_manage *timer_delete = timer_head;
        timer_head = timer_head->next;
        if (*(timer_delete->Flag) != 1) timer_count--;
        if (timer_head != NULL) timer_head->Time += timer_delete->Time;
        free(timer_delete);
        timer_Unlock(key);
        return set_timer(ID, TIME);
    }
    
    timer_manage *timer_current = timer_head;
    while(timer_current->next != NULL){
        if(timer_current->next->Timer_ID == ID){
            timer_manage *timer_delete = timer_current->next;
            timer_current->next = timer_delete->next;
            if (*(timer_delete->Flag) != 1) timer_count--;
            if (timer_current->next != NULL) timer_current->next->Time += timer_delete->Time;
            free(timer_delete);
            timer_current = NULL;
            timer_Unlock(key);
            return set_timer(ID, TIME);
        }
        
        timer_current = timer_current->next;
    }
    timer_current = NULL;

    if(timer_head->Time > time_tick){
        timer_manage *timer_add = (timer_manage*)malloc(sizeof(timer_manage));
        if(timer_add == NULL){
            timer_Unlock(key);
            return NULL;
        }
                       
        timer_add->Flag = (uint8_t*)malloc(sizeof(uint8_t));
        if(timer_add->Flag == NULL){
            free(timer_add);
            timer_Unlock(key);
            return NULL;
        }
        *(timer_add->Flag) = 0;
        timer_add->Time = time_tick;  
        timer_add->Timer_ID = ID;
        timer_head->Time -= time_tick;
        timer_add->next = timer_head;
        timer_head = timer_add;

        timer_count++;
        timer_Unlock(key);
        return timer_add->Flag;
    }

    timer_current = timer_head;
    uint32_t time_sum = 0;
    while(timer_current->next != NULL){
        if(timer_current->Time + timer_current->next->Time + time_sum > time_tick){
            timer_manage *timer_add = (timer_manage*)malloc(sizeof(timer_manage));
            if(timer_add == NULL){
                timer_current = NULL;

                timer_Unlock(key);
                return NULL;
            }

            timer_add->Flag = (uint8_t*)malloc(sizeof(uint8_t));
            if(timer_add->Flag == NULL){
                free(timer_add);
                timer_current = NULL;
                timer_Unlock(key);
                return NULL;
            }
            *(timer_add->Flag) = 0;
            timer_add->Time = time_tick - time_sum - timer_current->Time; 
            timer_add->Timer_ID = ID;         
            timer_current->next->Time -= timer_add->Time;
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

    timer_manage *timer_add = (timer_manage*)malloc(sizeof(timer_manage));
    if(timer_add == NULL){
        timer_current = NULL;

        timer_Unlock(key);
        return NULL;
    }
    timer_add->Flag = (uint8_t*)malloc(sizeof(uint8_t));
    if(timer_add->Flag == NULL){
        free(timer_add);
        timer_current = NULL;
        timer_Unlock(key);
        return NULL;
    }
    *(timer_add->Flag) = 0;
    timer_add->Time = time_tick - time_sum - timer_current->Time; 
    timer_add->Timer_ID = ID;
    timer_add->next = NULL;
    timer_current->next = timer_add;

    timer_count++;
    timer_current = NULL;
    timer_Unlock(key);
    return timer_add->Flag;
}

void timer_run(void){
    if (timer_count == 0) return;

    if (timer_head->Time > 0) timer_head->Time--;
    if (timer_head->Time <= 0) {
        while (timer_head->Time <= 0)
        {
            *(timer_head->Flag) = 1;
            timer_head->Flag = NULL;
            timer_count--;
            timer_manage *timer_delete = timer_head;
            timer_head = timer_head->next;   
            free(timer_delete);
            if (timer_head == NULL) break;
        }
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