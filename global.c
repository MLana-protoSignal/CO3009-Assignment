#include "global.h"

time_cfg_t cfg_active;
time_cfg_t cfg_pending;
time_cfg_t cfg_edit;
uint8_t    setmodes;

int16_t  sensor_temp_x10;
uint16_t sensor_humi_x10;
uint8_t  sensor_valid;
uint32_t sensor_err_cnt;
uint8_t  sensor_err_consec;

void global_init(void){
    uint8_t r;
    for (r = 0; r < NUM_ROADS; r++){
        cfg_active.green[r] = GREEN_DEFAULT_S;
        cfg_active.amber[r] = AMBER_DEFAULT_S;
    }
    cfg_pending = cfg_active;
    cfg_edit    = cfg_active;
    setmodes = 0;
    sensor_temp_x10 = 0;
    sensor_humi_x10 = 0;
    sensor_valid = 0;
    sensor_err_cnt = 0;
    sensor_err_consec = 0;
}

void cfg_apply_pending(void){
    cfg_active = cfg_pending;
}

/* Red time of `road` = green + amber of the OTHER road. */
uint16_t cfg_red_time(const time_cfg_t *cfg, uint8_t road){
    uint8_t other = road ^ 1;
    return (uint16_t)cfg->green[other] + cfg->amber[other];
}
