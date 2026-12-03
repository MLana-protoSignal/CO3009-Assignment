#include "sensor.h"
#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

static DHT20_Data_t raw;

uint8_t sensor_init(void){
    return (DHT20_Init(&hi2c1) == HAL_OK);
}

uint8_t sensor_start(void){
    return (DHT20_Start(&hi2c1) == HAL_OK);
}

sensor_res_t sensor_poll(int16_t *temp_x10, uint16_t *humi_x10){
    HAL_StatusTypeDef r = DHT20_Task(&hi2c1, &raw);
    if (r == HAL_BUSY)  return SENSOR_RES_WAIT;       /* still converting */
    if (r != HAL_OK)    return SENSOR_RES_ERROR;      /* I2C error / CRC error */

    float t = raw.temperature * 10.0f;
    float h = raw.humidity * 10.0f;
    *temp_x10 = (int16_t)(t + (t >= 0 ? 0.5f : -0.5f));
    *humi_x10 = (uint16_t)(h + 0.5f);
    return SENSOR_RES_OK;
}
