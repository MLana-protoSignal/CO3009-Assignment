#ifndef __SCHEDULER__
#define __SCHEDULER__

#include "main.h"

#define CLOCK_PERIOD_MS 10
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

static volatile struct sTask *SCH_task_head;
static volatile uint32_t SCH_count;
static volatile uint32_t SCH_count_tick;
static volatile uint8_t SCH_run;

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
void     SCH_Enable(void);  
void     SCH_Disable(void);  
uint32_t SCH_Take_NumTask(void);
uint8_t  SCH_Check_Run(void);
struct sTask* SCH_Take_Head(void);

#endif