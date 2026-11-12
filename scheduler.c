#include "scheduler.h"

void SCH_Init(void){
    SCH_task_head = NULL;
    SCH_count = 0;
    countTick = 0;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD){
    uint32_t delay_tick = DELAY / CLOCK_PERIOD_MS;
    if(SCH_task_head == NULL){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return 0;
        }
            
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = delay_tick;           
        SCH_task_add->Period = PERIOD;          
        SCH_task_add->RunMe = 0;
        SCH_task_add->TaskID = 0;
        SCH_task_add->next = NULL;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        return SCH_task_add->TaskID;
    }

    if(SCH_task_head->Delay > delay_tick){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return 0;
        }
        
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = delay_tick;           
        SCH_task_add->Period = PERIOD;          
        SCH_task_add->RunMe = 0;
        SCH_task_head->Delay = SCH_task_head->Delay - delay_tick;
        SCH_task_add->TaskID = 0;
        struct sTask *SCH_task_update = SCH_task_head;
        while(SCH_task_update != NULL){
            SCH_task_update->TaskID++;
            SCH_task_update = SCH_task_update->next;
        }
        SCH_task_add->next = SCH_task_head;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        SCH_task_update = NULL;
        return SCH_task_add->TaskID;
    }

    struct sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->next->Delay + delay_sum > delay_tick){
            struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;

                return 0;
            }

            SCH_task_add->(*pTask) = (*pFunc);
            SCH_task_add->Delay = delay_tick - delay_sum;           
            SCH_task_add->Period = PERIOD;          
            SCH_task_add->RunMe = 0;
            if(SCH_task_current->next != NULL) SCH_task_current->next->Delay = SCH_task_current->next->Delay - DELAY;
            SCH_task_add->TaskID = SCH_task_current->next->TaskID;
            struct sTask *SCH_task_update = SCH_task_current->next;
            while(SCH_task_update != NULL){
                SCH_task_update->TaskID++;
                SCH_task_update = SCH_task_update->next;
            }
            SCH_task_add->next = SCH_task_current->next;
            SCH_task_current->next = SCH_task_add;

            SCH_count++;
            SCH_task_current = NULL;
            SCH_task_update = NULL;
            return SCH_task_add->TaskID;
        }

        delay_sum += SCH_task_current->Delay;
        SCH_task_current = SCH_task_current->next;
    }

    delay_sum += SCH_task_current->Delay;
    struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
    if(SCH_task_add == NULL){
        SCH_task_current = NULL;

        return 0;
    }
    SCH_task_add->(*pTask) = (*pFunc);
    SCH_task_add->Delay = delay_tick - delay_sum;           
    SCH_task_add->Period = PERIOD;          
    SCH_task_add->RunMe = 0;
    SCH_task_add->TaskID = SCH_task_current->TaskID + 1;
    SCH_task_add->next = NULL;
    SCH_task_current->next = SCH_task_add;

    SCH_count++;
    SCH_task_current = NULL;
    return SCH_task_add->TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID){
    if(SCH_task_head->TaskID == taskID){
        struct sTask *SCH_task_delete = SCH_task_head;
        struct sTask *SCH_task_update = SCH_task_head->next;
        while(SCH_task_update != NULL){
            SCH_task_update->TaskID--;
            SCH_task_update = SCH_task_update->next;
        }
        SCH_task_head = SCH_task_delete->next;

        free(SCH_task_delete);
        SCH_count--;
        return DELETE_SUCCESSFULLY;
    }

    struct sTask *SCH_task_current = SCH_task_head;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->next->TaskID == taskID){
            struct sTask *SCH_task_delete = SCH_task_current->next;
            SCH_task_delete->next->Delay = SCH_task_delete->next->Delay + SCH_task_delete->Delay;
            struct sTask *SCH_task_update = SCH_task_current->next->next;
            while(SCH_task_update != NULL){
                SCH_task_update->TaskID--;
                SCH_task_update = SCH_task_update->next;
            }
            SCH_task_current->next = SCH_task_current->next->next;

            free(SCH_task_delete);
            SCH_task_current = NULL;
            SCH_count--;
            return DELETE_SUCCESSFULLY;
        }

        SCH_task_current = SCH_task_current->next;
    }

    return NOT_FOUND_TASK_ID;
}

void SCH_Update(void){
    if (SCH_count == 0) return;

    SCH_count_tick++;
}          

void SCH_Dispatch_Tasks(void){
    while (SCH_count > 0 && SCH_count_tick > 0 && SCH_run > 0)
    {
        uint32_t key = SCH_Lock();
        SCH_count_tick--;
        SCH_Unlock(key);
        SCH_task_head->Delay--;
        if(SCH_task_head->Delay <= 0) SCH_task_head->RunMe = 1;
        else return;

        while(SCH_task_head != NULL && SCH_task_head->Delay <= 0){
            SCH_task_head->(*pTask)(void);
            if(SCH_task_head->Period > 0){
                SCH_Add_Task(SCH_task_head->(*pTask)(void), 
                             SCH_task_head->Period, 
                             SCH_task_head->Period > 0);
            }

            SCH_Delete_Task(SCH_task_head->TaskID);
        }
    }
}

void SCH_Enable(void){
    SCH_run = 1;
} 

void SCH_Disable(void){
    SCH_run = 0;
}

uint32_t SCH_Take_NumTask(void){
    return SCH_count;
}

uint8_t SCH_Check_Run(void){
    return SCH_run;
}

struct sTask* SCH_Take_Head(void){
    return SCH_Take_Head;
}