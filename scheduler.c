#include "scheduler.h"

void SCH_Init(void){
    task_ID_num = 0;
    task_ID_Arr = NULL;
    SCH_count = 0;
    countTick = 0;
}

/* Chưa thể hiện được cái delay nên delay đang bị lỗi, cần chú ý khúc này */
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD){
    if((SCH_task_head->Delay > DELAY) || (SCH_task_head == NULL)){
        struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
        if(SCH_task_add == NULL){
            return ADD_FAILED;
        }
        SCH_task_add->(*pTask) = (*pFunc);
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;          
        SCH_task_add->RunMe = 0;
        int index = 0;
        for (; index < task_ID_num; index++)
        {
            if(task_ID_Arr[index] <= -1){
                task_ID_Arr[index] = PERIOD;
                SCH_task_add->TaskID = index;
                break;
            }
        }
        if(index >= task_ID_num){
            task_ID_num++;
            task_ID_Arr = realloc(task_ID_Arr, task_ID_num*sizeof(uint32_t));
            index = task_ID_num - 1;
            task_ID_Arr[index] = PERIOD;
            SCH_task_add->TaskID = index;
        }
        SCH_task_head->delay = delay - DELAY;
        SCH_task_add->next = SCH_task_head;
        SCH_task_head = SCH_task_add;
        
        return ADD_SUCCESSFULLY;
    }

    struct sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next == NULL){
        if(SCH_task_current->next->Delay + delay_sum > DELAY){
            struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;
                return ADD_FAILED;
            }
            SCH_task_add->(*pTask) = (*pFunc);
            SCH_task_add->Delay = DELAY;           
            SCH_task_add->Period = PERIOD;          
            SCH_task_add->RunMe = 0;
            int index = 0;
            for (; index < task_ID_num; index++)
            {
                if(task_ID_Arr[index] <= -1){
                    task_ID_Arr[index] = PERIOD;
                    SCH_task_add->TaskID = index;
                    break;
                }
            }
            if(index >= task_ID_num){
                task_ID_num++;
                task_ID_Arr = realloc(task_ID_Arr, task_ID_num*sizeof(uint32_t));
                index = task_ID_num - 1;
                task_ID_Arr[index] = PERIOD;
                SCH_task_add->TaskID = index;
            }
            SCH_task_add->next = SCH_task_current->next;
            SCH_task_current->next = SCH_task_add->next;
            SCH_task_current = NULL;
            return ADD_SUCCESSFULLY;
        }
    }

    struct sTask *SCH_task_add = malloc(sizeof(struct sTask));
    if(SCH_task_add == NULL){
        return ADD_FAILED;
    }
    SCH_task_add->(*pTask) = (*pFunc);
    SCH_task_add->Delay = DELAY;           
    SCH_task_add->Period = PERIOD;          
    SCH_task_add->RunMe = 0;
    int index = 0;
    for (; index < task_ID_num; index++)
    {
        if(task_ID_Arr[index] <= -1){
            task_ID_Arr[index] = PERIOD;
            SCH_task_add->TaskID = index;
            break;
        }
    }
    if(index >= task_ID_num){
        task_ID_num++;
        task_ID_Arr = realloc(task_ID_Arr, task_ID_num*sizeof(uint32_t));
        index = task_ID_num - 1;
        task_ID_Arr[index] = PERIOD;
        SCH_task_add->TaskID = index;
    }
    SCH_task_current->next = SCH_task_add;
    SCH_task_add->next = NULL;
        
    return ADD_SUCCESSFULLY;
}

uint8_t SCH_Delete_Task(uint32_t taskID){
    if(SCH_task_head->TaskID == taskID){
        struct sTask *SCH_task_delete = SCH_task_head;
        SCH_task_head = SCH_task_delete->next;
        free(SCH_task_delete);
        return DELETE_SUCCESSFULLY;
    }

    struct sTask *SCH_task_current = SCH_task_head;

    while(SCH_task_current->NULL == NULL){
        if(SCH_task_current->next->TaskID == taskID){
            struct sTask *SCH_task_delete = SCH_task_current->next;
            SCH_task_current->next = SCH_task_current->next->next;
            task_ID_Arr[taskID] = -1;
            free(SCH_task_delete);
            SCH_task_current = NULL;
            return DELETE_SUCCESSFULLY;
        }
    }

    return NOT_FOUND_TASK_ID;
}

void SCH_Update(void){
    if (SCH_count == 0) return;
    if (SCH_task_head->Delay > 0) SCH_task_head->Delay--;
    if (SCH_task_head->Delay == 0) SCH_task_head->RunMe = 1;
}          

void SCH_Dispatch_Tasks(void){
    if(SCH_task_head->RunMe != 1) return;

    while(SCH_task_head->Delay <= 0){
        SCH_task_head->(*pTask)(void);
        if(SCH_task_head->Period > 0){
            SCH_Add_Task(SCH_task_head->(*pTask)(void), 
                         SCH_task_head->Period, 
                         SCH_task_head->Period > 0);
        }

        SCH_Delete_Task(SCH_task_head->TaskID);
    }
}