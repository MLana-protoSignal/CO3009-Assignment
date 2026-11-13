#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "main.h"

#define ADD_SUCCESSFULLY 
#define ADD_FAILED 1
#define DELETE_SUCCESSFULLY 0
#define NOT_FOUND_TASK_ID 1

typedef struct sTask_t {
    void   (*pTask)(void);   
    uint32_t Delay;           
    uint32_t Period;          
    uint8_t  RunMe;           
    uint32_t TaskID;
    struct sTask_t *next;
} sTask;

typedef struct sID_t {
    uint8_t Used;
    struct sID_t *next;
} sID;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);          
void     SCH_Dispatch_Tasks(void);  

void     SCH_Enable(void);  
void     SCH_Disable(void); 
void     SCH_Delete_All_Task(void);
uint32_t SCH_Take_NumTask(void);

#endif