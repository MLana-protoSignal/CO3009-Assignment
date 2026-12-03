#ifndef __SENSOR_H__
#define __SENSOR_H__

#include "global.h"

/* Adapter between the team's DHT20 driver (float, needs the I2C handle) and
 * FSM 3 (integer 0.1 units, no hardware handle). */
typedef enum { SENSOR_RES_OK = 0, SENSOR_RES_WAIT, SENSOR_RES_ERROR } sensor_res_t;

uint8_t      sensor_init(void);                 /* 1 = ok */
uint8_t      sensor_start(void);                /* start a measurement, 1 = ok */
sensor_res_t sensor_poll(int16_t *temp_x10, uint16_t *humi_x10);

#endif
