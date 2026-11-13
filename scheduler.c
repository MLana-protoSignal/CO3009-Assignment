#include "scheduler.h"

void SCH_Init(void){
    SCH_task_head = NULL;
    SCH_ID_head = NULL;
    SCH_count = 0;
    SCH_count_tick = 0;
    SCH_run = 0;
    SCH_free = 1;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD){
    while (SCH_free != 1);
    if(SCH_task_head == NULL){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return 0;
        }
            
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;
        SCH_ID_head = malloc(sizeof(struct sID));
        SCH_ID_head->Used = 1;
        SCH_ID_head->next = NULL;
        SCH_task_add->TaskID = 0; 
        SCH_ID_tail = SCH_ID_head;
        SCH_task_add->next = NULL;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        return SCH_task_add->TaskID;
    }

    if(SCH_task_head->Delay > DELAY){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return 0;
        }
        
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;          
        SCH_task_add->RunMe = 0;
        SCH_task_head->Delay = SCH_task_head->Delay - DELAY;
        uint32_t i = 0;
        struct sID *SCH_ID_current = SCH_ID_head;
        while (SCH_ID_current != NULL)
        {
            if (SCH_ID_current->Used == 0){
                SCH_ID_current->Used = 1;
                SCH_task_add->TaskID = i;
                break;
            }
            SCH_ID_current = SCH_ID_current->next;
            i++;
        }
        if (SCH_ID_current == NULL){
            SCH_ID_tail->next = malloc(sizeof(struct sID));
            if (SCH_ID_tail->next == NULL)
            {
                free(SCH_task_add);
                SCH_ID_current = NULL;

                return 0;
            }
            
            SCH_ID_tail->next->Used = 1;
            SCH_ID_tail->next->next = NULL;
            SCH_ID_tail = SCH_ID_tail->next;
            SCH_task_add->TaskID = i;
        }
        SCH_task_add->next = SCH_task_head;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        SCH_ID_current = NULL;
        return SCH_task_add->TaskID;
    }

    struct sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->next->Delay + delay_sum > DELAY){
            struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;

                return 0;
            }

            SCH_task_add->(*pTask) = (*pFunc);
            SCH_task_add->Delay = DELAY - delay_sum;           
            SCH_task_add->Period = PERIOD;          
            SCH_task_add->RunMe = 0;
            if(SCH_task_current->next != NULL) SCH_task_current->next->Delay = SCH_task_current->next->Delay - DELAY;
            uint32_t i = 0;
            struct sID *SCH_ID_current = SCH_ID_head;
            while (SCH_ID_current != NULL)
            {
                if (SCH_ID_current->Used == 0){
                    SCH_ID_current->Used = 1;
                    SCH_task_add->TaskID = i;
                    break;
                }
                SCH_ID_current = SCH_ID_current->next;
                i++;
            }
            if (SCH_ID_current == NULL){
                SCH_ID_tail->next = malloc(sizeof(struct sID));
                if (SCH_ID_tail->next == NULL)
                {
                    free(SCH_task_add);
                    SCH_ID_current = NULL;

                    return 0;
                }
            
                SCH_ID_tail->next->Used = 1;
                SCH_ID_tail->next->next = NULL;
                SCH_ID_tail = SCH_ID_tail->next;
                SCH_task_add->TaskID = i;
            }
            SCH_task_add->next = SCH_task_current->next;
            SCH_task_current->next = SCH_task_add;

            SCH_count++;
            SCH_task_current = NULL;
            SCH_ID_current = NULL;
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
    SCH_task_add->Delay = DELAY - delay_sum;           
    SCH_task_add->Period = PERIOD;          
    SCH_task_add->RunMe = 0;
    uint32_t i = 0;
    struct sID *SCH_ID_current = SCH_ID_head;
    while (SCH_ID_current != NULL)
    {
        if (SCH_ID_current->Used == 0){
            SCH_ID_current->Used = 1;
            SCH_task_add->TaskID = i;
            break;
        }
        SCH_ID_current = SCH_ID_current->next;
        i++;
    }
    if (SCH_ID_current == NULL){
        SCH_ID_tail->next = malloc(sizeof(struct sID));
        if (SCH_ID_tail->next == NULL)
        {
            free(SCH_task_add);
            SCH_ID_current = NULL;

            return 0;
        }
            
        SCH_ID_tail->next->Used = 1;
        SCH_ID_tail->next->next = NULL;
        SCH_ID_tail = SCH_ID_tail->next;
        SCH_task_add->TaskID = i;
    }
    SCH_task_add->next = NULL;
    SCH_task_current->next = SCH_task_add;

    SCH_count++;
    SCH_task_current = NULL;
    SCH_ID_current = NULL;
    return SCH_task_add->TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID){
    if(SCH_task_head->TaskID == taskID){
        struct sTask *SCH_task_delete = SCH_task_head;
        uint32_t i = 0;
        struct sID *SCH_ID_current = SCH_ID_head;
        while (SCH_ID_current != NULL)
        {
            if (i == taskID){
                SCH_ID_current->Used = 0;
                break;
            }
            SCH_ID_current = SCH_ID_current->next;
            i++;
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
            uint32_t i = 0;
            struct sID *SCH_ID_current = SCH_ID_head;
            while (SCH_ID_current != NULL)
            {
                if (i == taskID){
                    SCH_ID_current->Used = 0;
                    break;
                }
                SCH_ID_current = SCH_ID_current->next;
                i++;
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
    if (SCH_count == 0){
        SCH_count_tick = 0;
        return;
    }

    SCH_count_tick++;
}          

void SCH_Dispatch_Tasks(void){
    SCH_free = 1;
    while (SCH_count > 0 && SCH_count_tick > 0 && SCH_run > 0)
    {
        SCH_free = 0;
        uint32_t key = SCH_Lock();
        SCH_count_tick--;
        SCH_Unlock(key);
        SCH_task_head->Delay--;
        if(SCH_task_head->Delay <= 0) SCH_task_head->RunMe = 1;
        else return;

        while(SCH_task_head != NULL && SCH_task_head->Delay <= 0){
            SCH_task_head->(*pTask)(void);
            if(SCH_task_head->Period > 0){
                pFn = SCH_task_head->(*pTask)(void);
                uint32_t ID_head = SCH_task_head->TaskID;
                uint32_t delay_head = SCH_task_head->Period;           
                uint32_t period_head = SCH_task_head->Period;
                SCH_Delete_Task(SCH_task_head->TaskID);
                SCH_Add_Old_Task(pFn, ID_head, delay_head, period_head);
            }
            else SCH_Delete_Task(SCH_task_head->TaskID);
        }
    }
}

static void SCH_Add_Old_Task(void (*pFunc)(void), uint32_t TASKID, uint32_t DELAY, uint32_t PERIOD){
    if(SCH_task_head->Delay > DELAY){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return;
        }
        
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;          
        SCH_task_add->RunMe = 0;
        SCH_task_head->Delay = SCH_task_head->Delay - DELAY;
        uint32_t i = 0;
        struct sID *SCH_ID_current = SCH_ID_head;
        while (SCH_ID_current != NULL)
        {
            if (i == TASKID){
                SCH_ID_current->Used = 1;
                SCH_task_add->TaskID = i;
                break;
            }
            SCH_ID_current = SCH_ID_current->next;
            i++;
        }
        SCH_task_add->next = SCH_task_head;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        SCH_ID_current = NULL;
        return;
    }

    struct sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->next->Delay + delay_sum > DELAY){
            struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;

                return;
            }

            SCH_task_add->(*pTask) = (*pFunc);
            SCH_task_add->Delay = DELAY - delay_sum;           
            SCH_task_add->Period = PERIOD;          
            SCH_task_add->RunMe = 0;
            if(SCH_task_current->next != NULL) SCH_task_current->next->Delay = SCH_task_current->next->Delay - DELAY;
            uint32_t i = 0;
            struct sID *SCH_ID_current = SCH_ID_head;
            while (SCH_ID_current != NULL)
            {
                if (i == TASKID){
                    SCH_ID_current->Used = 1;
                    SCH_task_add->TaskID = i;
                    break;
                }
                SCH_ID_current = SCH_ID_current->next;
                i++;
            }
            SCH_task_add->next = SCH_task_current->next;
            SCH_task_current->next = SCH_task_add;

            SCH_count++;
            SCH_task_current = NULL;
            SCH_ID_current = NULL;
            return;
        }

        delay_sum += SCH_task_current->Delay;
        SCH_task_current = SCH_task_current->next;
    }

    delay_sum += SCH_task_current->Delay;
    struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
    if(SCH_task_add == NULL){
        SCH_task_current = NULL;

        return;
    }
    SCH_task_add->(*pTask) = (*pFunc);
    SCH_task_add->Delay = DELAY - delay_sum;           
    SCH_task_add->Period = PERIOD;          
    SCH_task_add->RunMe = 0;
    uint32_t i = 0;
    struct sID *SCH_ID_current = SCH_ID_head;
    while (SCH_ID_current != NULL)
    {
        if (i == TASKID){
            SCH_ID_current->Used = 1;
            SCH_task_add->TaskID = i;
            break;
        }
        SCH_ID_current = SCH_ID_current->next;
        i++;
    }
    SCH_task_add->next = NULL;
    SCH_task_current->next = SCH_task_add;

    SCH_count++;
    SCH_task_current = NULL;
    SCH_ID_current = NULL;
    return;
}

void SCH_Delete_All_Task(void){
    SCH_Disable;
    struct sID *SCH_ID_current = SCH_ID_head;
    while (SCH_ID_current != NULL)
    {
        SCH_Delete_Task(i);
        struct sID *SCH_ID_delete = SCH_ID_current;
        SCH_ID_current = SCH_ID_current->next;
        i++;
        free(SCH_ID_delete)
    }
    SCH_ID_head = NULL;
    SCH_Ensable();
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