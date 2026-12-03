#ifndef __FSM_SENSOR_H__
#define __FSM_SENSOR_H__

#include "global.h"

/* FSM 3 : SENSOR_IDLE -> SENSOR_READ -> SENSOR_UPDATE -> SENSOR_IDLE
 * Never blocks: the 80 ms conversion is waited with a software timer. */
void fsm_sensor_init(void);
void fsm_sensor_run(void);          /* scheduler task, 50 ms */

#endif
