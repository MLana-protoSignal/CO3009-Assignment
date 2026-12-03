#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "global.h"

/* Builds the two 16-char LCD lines from the state of the 3 FSMs and sends the
 * changed characters to the LCD queue. Scheduler task, period 20 ms.
 * LCD_Task() (team driver) drains the queue from the main loop. */
void display_init(void);
void display_task(void);

#endif
