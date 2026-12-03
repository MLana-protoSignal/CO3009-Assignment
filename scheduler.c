#include "scheduler.h"

static sTask *SCH_task_head;
static sID *SCH_ID_head;
static sID *SCH_ID_tail;
static volatile uint32_t SCH_count;
static volatile uint32_t SCH_count_tick;
static volatile uint8_t SCH_run;
static volatile uint8_t SCH_free;
static void (*pFn)(void);

static inline uint32_t SCH_Lock(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}
static inline void SCH_Unlock(uint32_t primask) {
    __set_PRIMASK(primask);
}

void SCH_Init(void){
    SCH_task_head = NULL;
    SCH_ID_head = NULL;
    SCH_ID_tail = NULL;
    SCH_count = 0;
    SCH_count_tick = 0;
    SCH_run = 0;
    SCH_free = 1;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD){
    /* [fix] The old "while (SCH_free != 1);" hung forever when a task called
       SCH_Add_Task while SCH_Dispatch_Tasks was running (SCH_free is 0 there).
       The list is only touched from the main context, so no wait is needed. */

    /* [fix] A task runs on tick max(DELAY, 1). A DELAY of 0 used to "use up"
       one tick, so every task queued behind it ran one tick late. */
    if (DELAY == 0) DELAY = 1;
    SCH_free = 0;
    if(SCH_task_head == NULL){
        sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
        if(SCH_task_add == NULL){
            SCH_free = 1;

            return 0;
        }
            
        if (SCH_ID_head == NULL){                /* very first task: create the ID list */
            SCH_ID_head = (sID*)malloc(sizeof(sID));
            if (SCH_ID_head == NULL){
                free(SCH_task_add);
                SCH_free = 1;
                return 0;
            }
            SCH_ID_head->next = NULL;
            SCH_ID_tail = SCH_ID_head;
        }
        /* [fix] the list was empty, so ID 0 is free: reuse it instead of
           allocating a new ID list and leaking the old one */
        SCH_ID_head->Used = 1;
        SCH_task_add->TaskID = 0;
        SCH_task_add->pTask = pFunc;
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;
        SCH_task_add->next = NULL;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        SCH_free = 1;
        return SCH_task_add->TaskID;
    }

    if(SCH_task_head->Delay > DELAY){
        sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
        if(SCH_task_add == NULL){
            SCH_free = 1;

            return 0;
        }
        
        uint32_t i = 0;
        sID *SCH_ID_current = SCH_ID_head;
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
            SCH_ID_tail->next = (sID*)malloc(sizeof(sID));
            if (SCH_ID_tail->next == NULL)
            {
                free(SCH_task_add);
                SCH_ID_current = NULL;
                SCH_free = 1;

                return 0;
            }
            
            SCH_ID_tail->next->Used = 1;
            SCH_ID_tail->next->next = NULL;
            SCH_ID_tail = SCH_ID_tail->next;
            SCH_task_add->TaskID = i;
        }
        SCH_task_add->pTask = pFunc;
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;    
        SCH_task_head->Delay -= DELAY;
        SCH_task_add->next = SCH_task_head;
        SCH_task_head = SCH_task_add;

        SCH_count++;
        SCH_ID_current = NULL;
        SCH_free = 1;
        return SCH_task_add->TaskID;
    }

    sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->Delay + SCH_task_current->next->Delay + delay_sum > DELAY){
            sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;
                SCH_free = 1;

                return 0;
            }

            uint32_t i = 0;
            sID *SCH_ID_current = SCH_ID_head;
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
                SCH_ID_tail->next = (sID*)malloc(sizeof(sID));
                if (SCH_ID_tail->next == NULL)
                {
                    free(SCH_task_add);
                    SCH_task_current = NULL;
                    SCH_ID_current = NULL;
                    SCH_free = 1;

                    return 0;
                }
            
                SCH_ID_tail->next->Used = 1;
                SCH_ID_tail->next->next = NULL;
                SCH_ID_tail = SCH_ID_tail->next;
                SCH_task_add->TaskID = i;
            }
            SCH_task_add->pTask = pFunc;
            SCH_task_add->Delay = DELAY - delay_sum - SCH_task_current->Delay;           
            SCH_task_add->Period = PERIOD;          
            SCH_task_current->next->Delay -= SCH_task_add->Delay;
            SCH_task_add->next = SCH_task_current->next;
            SCH_task_current->next = SCH_task_add;

            SCH_count++;
            SCH_task_current = NULL;
            SCH_ID_current = NULL;
            SCH_free = 1;
            return SCH_task_add->TaskID;
        }

        delay_sum += SCH_task_current->Delay;
        SCH_task_current = SCH_task_current->next;
    }

    sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
    if(SCH_task_add == NULL){
        SCH_task_current = NULL;
        SCH_free = 1;

        return 0;
    }
    
    uint32_t i = 0;
    sID *SCH_ID_current = SCH_ID_head;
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
        SCH_ID_tail->next = (sID*)malloc(sizeof(sID));
        if (SCH_ID_tail->next == NULL)
        {
            free(SCH_task_add);
            SCH_task_current = NULL;
            SCH_ID_current = NULL;
            SCH_free = 1;

            return 0;
        }
            
        SCH_ID_tail->next->Used = 1;
        SCH_ID_tail->next->next = NULL;
        SCH_ID_tail = SCH_ID_tail->next;
        SCH_task_add->TaskID = i;
    }
    SCH_task_add->pTask = pFunc;
    SCH_task_add->Delay = DELAY - delay_sum - SCH_task_current->Delay;           
    SCH_task_add->Period = PERIOD;       
    SCH_task_add->next = NULL;
    SCH_task_current->next = SCH_task_add;

    SCH_count++;
    SCH_task_current = NULL;
    SCH_ID_current = NULL;
    SCH_free = 1;
    return SCH_task_add->TaskID;
}

static void SCH_Add_Old_Task(void (*pFunc)(void), uint32_t TASKID, uint32_t DELAY, uint32_t PERIOD){
    if(SCH_task_head == NULL){
        sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
        if(SCH_task_add == NULL){
            return;
        }
        
        SCH_task_add->pTask = pFunc;
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;      
        uint32_t i = 0;
        sID *SCH_ID_current = SCH_ID_head;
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

    if(SCH_task_head->Delay > DELAY){
        sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
        if(SCH_task_add == NULL){
            return;
        }
        
        SCH_task_add->pTask = pFunc;
        SCH_task_add->Delay = DELAY;           
        SCH_task_add->Period = PERIOD;     
        SCH_task_head->Delay -= DELAY;
        uint32_t i = 0;
        sID *SCH_ID_current = SCH_ID_head;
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

    sTask *SCH_task_current = SCH_task_head;
    uint32_t delay_sum = 0;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->Delay + SCH_task_current->next->Delay + delay_sum > DELAY){
            sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
            if(SCH_task_add == NULL){
                SCH_task_current = NULL;

                return;
            }

            SCH_task_add->pTask = pFunc;
            SCH_task_add->Delay = DELAY - delay_sum - SCH_task_current->Delay;           
            SCH_task_add->Period = PERIOD;  
            SCH_task_current->next->Delay -= SCH_task_add->Delay;
            uint32_t i = 0;
            sID *SCH_ID_current = SCH_ID_head;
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

    sTask *SCH_task_add = (sTask*)malloc(sizeof(sTask));
    if(SCH_task_add == NULL){
        SCH_task_current = NULL;

        return;
    }
    SCH_task_add->pTask = pFunc;
    SCH_task_add->Delay = DELAY - delay_sum - SCH_task_current->Delay;           
    SCH_task_add->Period = PERIOD;  
    uint32_t i = 0;
    sID *SCH_ID_current = SCH_ID_head;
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

uint8_t SCH_Delete_Task(uint32_t taskID){
    if(SCH_task_head == NULL) return NOT_FOUND_TASK_ID;     /* [fix] empty list: was a NULL dereference */

    if(SCH_task_head->TaskID == taskID){
        sTask *SCH_task_delete = SCH_task_head;
        /* [fix] the next Delay is relative to the deleted task: add it back,
           otherwise every task behind it runs too early */
        if (SCH_task_delete->next != NULL) SCH_task_delete->next->Delay += SCH_task_delete->Delay;
        uint32_t i = 0;
        sID *SCH_ID_current = SCH_ID_head;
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
        SCH_ID_current = NULL;
        SCH_count--;
        return DELETE_SUCCESSFULLY;
    }

    sTask *SCH_task_current = SCH_task_head;
    while(SCH_task_current->next != NULL){
        if(SCH_task_current->next->TaskID == taskID){
            sTask *SCH_task_delete = SCH_task_current->next;
            if (SCH_task_delete->next != NULL) SCH_task_delete->next->Delay += SCH_task_delete->Delay;
            uint32_t i = 0;
            sID *SCH_ID_current = SCH_ID_head;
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
            SCH_ID_current = NULL;
            SCH_count--;
            return DELETE_SUCCESSFULLY;
        }

        SCH_task_current = SCH_task_current->next;
    }

    SCH_task_current = NULL;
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
        if(SCH_task_head->Delay > 0) SCH_task_head->Delay--;

        while(SCH_task_head != NULL && SCH_task_head->Delay <= 0){
            SCH_task_head->pTask();
            if(SCH_task_head->Period > 0){
                pFn = SCH_task_head->pTask;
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

void SCH_Enable(void){
    SCH_run = 1;
} 

void SCH_Disable(void){
    SCH_run = 0;
}

void SCH_Delete_All_Task(void){
    SCH_Disable();

    /* [fix] free the tasks first, then the ID list. The old code freed ID nodes
       while SCH_Delete_Task() still walked the list from SCH_ID_head
       (heap-use-after-free). */
    while (SCH_task_head != NULL){
        sTask *SCH_task_delete = SCH_task_head;
        SCH_task_head = SCH_task_delete->next;
        free(SCH_task_delete);
    }

    sID *SCH_ID_current = SCH_ID_head;
    while (SCH_ID_current != NULL)
    {
        sID *SCH_ID_delete = SCH_ID_current;
        SCH_ID_current = SCH_ID_current->next;
        free(SCH_ID_delete);
    }
    SCH_count = 0;
    SCH_ID_head = NULL;
    SCH_ID_tail = NULL;
    SCH_task_head = NULL;
    SCH_Enable();
}

uint32_t SCH_Num_Task(void){
    return SCH_count;
}
