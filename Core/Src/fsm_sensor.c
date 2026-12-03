#include "fsm_sensor.h"
#include "sensor.h"

typedef enum { SENSOR_IDLE = 0, SENSOR_READ, SENSOR_UPDATE } sensor_state_t;

#define SENSOR_TIMEOUT_MS 300       /* give up if no valid data this long after start */

static sensor_state_t st;
static uint8_t  step;               /* inside SENSOR_READ: 0 = start, 1 = wait + read */
static uint8_t  sensor_ready;       /* DHT20 calibration checked */
static int16_t  t_x10;
static uint16_t h_x10;

void fsm_sensor_init(void){
    st = SENSOR_IDLE;
    step = 0;
    sensor_ready = 0;
    set_timer(TIMER_SENSOR, SENSOR_RETRY_MS);     /* first reading 0.5 s after boot
                                                     (DHT20 needs >= 100 ms power-up) */
}

static void sensor_fail(void){                    /* READ -> IDLE (error / CRC, err_cnt++) */
    sensor_err_cnt++;
    if (sensor_err_consec < 255) sensor_err_consec++;
    if (sensor_err_consec >= SENSOR_FAIL_MAX) sensor_valid = 0;
    set_timer(TIMER_SENSOR, SENSOR_RETRY_MS);
    st = SENSOR_IDLE;
}

void fsm_sensor_run(void){
    switch (st){
    case SENSOR_IDLE:
        if (timer_isExpired(TIMER_SENSOR)){       /* flag[2]==1 (2 s) */
            step = 0;
            st = SENSOR_READ;
        }
        break;

    case SENSOR_READ:
        if (step == 0){
            if (!sensor_ready) sensor_ready = sensor_init();
            if (!sensor_start()){ sensor_fail(); break; }
            set_timer(TIMER_DHT, SENSOR_TIMEOUT_MS);
            step = 1;
        } else {
            sensor_res_t r = sensor_poll(&t_x10, &h_x10);
            if (r == SENSOR_RES_OK)         st = SENSOR_UPDATE;          /* read OK */
            else if (r == SENSOR_RES_ERROR) sensor_fail();
            else if (timer_isExpired(TIMER_DHT)) sensor_fail();          /* never finished */
        }
        break;

    case SENSOR_UPDATE:
        sensor_temp_x10 = t_x10;                  /* save T, H */
        sensor_humi_x10 = h_x10;
        sensor_valid = 1;
        sensor_err_consec = 0;
        set_timer(TIMER_SENSOR, SENSOR_PERIOD_MS);/* setTimer(2 s) */
        st = SENSOR_IDLE;
        break;
    }
}
