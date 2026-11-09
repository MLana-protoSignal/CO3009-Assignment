#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "main.h"

#define ADD_SUCCESSFULLY 0
#define ADD_FAILED 1
#define DELETE_SUCCESSFULLY 0
#define NOT_FOUND_TASK_ID 1

typedef struct {
    void   (*pTask)(void);   
    uint32_t Delay;           
    uint32_t Period;          
    uint8_t  RunMe;           
    uint32_t TaskID;
    struct sTask *next;
} sTask;

struct sTask *SCH_task_head;
uint32_t* task_ID_Arr;
int task_ID_num;
int SCH_count;
int countTick;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);          
void     SCH_Dispatch_Tasks(void);  


#endif