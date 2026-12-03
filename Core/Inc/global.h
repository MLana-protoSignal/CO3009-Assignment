#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include "main.h"

/* ------------------------------------------------------------------ */
/* Limits and defaults of the light times (seconds)                    */
/* Only GREEN and AMBER are user settings. RED is always derived:      */
/*   RED(road 1) = GREEN(road 2) + AMBER(road 2)                       */
/*   RED(road 2) = GREEN(road 1) + AMBER(road 1)                       */
/* -> the two roads can never get out of sync, whatever is set.        */
/* ------------------------------------------------------------------ */
#define GREEN_MIN_S      5
#define GREEN_MAX_S      99
#define AMBER_MIN_S      2
#define AMBER_MAX_S      9
#define GREEN_DEFAULT_S  30
#define AMBER_DEFAULT_S  3

/* ------------------------------------------------------------------ */
/* Software timer IDs (= flag[x] in the FSM diagrams)                  */
/* ------------------------------------------------------------------ */
#define TIMER_PHASE      0     /* flag[0] : traffic phase timeout            */
#define TIMER_NOTICE     1     /* flag[1] : "saved / canceled" message on LCD */
#define TIMER_SENSOR     2     /* flag[2] : sensor period (2 s)              */
#define TIMER_VIEW       3     /* flag[3] : return to light screen (5 s)     */
#define TIMER_DHT        4     /* DHT20 conversion wait (internal to FSM 3)  */

#define VIEW_TIMEOUT_MS  5000
#define NOTICE_TIME_MS   1500
#define SENSOR_PERIOD_MS 2000
#define SENSOR_RETRY_MS  500
#define DHT20_CONVERT_MS 100
#define SENSOR_FAIL_MAX  3     /* consecutive errors before data is "invalid" */

typedef enum { ROAD_1 = 0, ROAD_2 = 1, NUM_ROADS } road_t;
typedef enum { LIGHT_RED = 0, LIGHT_GREEN, LIGHT_AMBER, LIGHT_OFF } light_color_t;

typedef struct {
    uint8_t green[NUM_ROADS];
    uint8_t amber[NUM_ROADS];
} time_cfg_t;

/* cfg_active : values the traffic FSM is using right now
 * cfg_pending: values saved by the user, loaded at the start of the next cycle
 * cfg_edit   : working copy while the user is in SET mode (discarded on cancel) */
extern time_cfg_t cfg_active;
extern time_cfg_t cfg_pending;
extern time_cfg_t cfg_edit;

/* 0 = VIEW screens, 1..4 = SET item (G1, A1, G2, A2) */
extern uint8_t setmodes;

/* Sensor data (written by FSM 3, read by the display) */
extern int16_t  sensor_temp_x10;     /* 0.1 degC */
extern uint16_t sensor_humi_x10;     /* 0.1 %RH  */
extern uint8_t  sensor_valid;
extern uint32_t sensor_err_cnt;      /* total errors since boot */
extern uint8_t  sensor_err_consec;   /* consecutive errors      */

void     global_init(void);
void     cfg_apply_pending(void);
uint16_t cfg_red_time(const time_cfg_t *cfg, uint8_t road);

#endif
