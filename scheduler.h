#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "main.h"

#define ADD_SUCCESSFULLY 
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

typedef struct {
    uint8_t Used;
    struct sID *next;
} sID;

static volatile struct sTask *SCH_task_head;
static volatile struct sID *SCH_ID_head;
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

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);          
void     SCH_Dispatch_Tasks(void);  

static void SCH_Add_Old_Task(void (*pFunc)(void), uint32_t TASKID, uint32_t DELAY, uint32_t PERIOD);
void     SCH_Delete_All_Task(void);
void     SCH_Enable(void);  
void     SCH_Disable(void);  
uint32_t SCH_Take_NumTask(void);

#endif