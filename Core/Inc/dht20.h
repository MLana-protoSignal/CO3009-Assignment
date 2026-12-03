#ifndef DHT20_H
#define DHT20_H

#include "main.h"
#include <stdint.h>

#define DHT20_ADDRESS       (0x38 << 1)
#define DHT20_READ_INTERVAL 2000

typedef struct
{
    float temperature;
    float humidity;
} DHT20_Data_t;

HAL_StatusTypeDef DHT20_Init(I2C_HandleTypeDef *hi2c);

/* Bat dau phep do, khong cho */
HAL_StatusTypeDef DHT20_Start(
    I2C_HandleTypeDef *hi2c
);

/* Goi lap lai de nhan du lieu khi cam bien do xong */
HAL_StatusTypeDef DHT20_Task(
    I2C_HandleTypeDef *hi2c,
    DHT20_Data_t *data
);

/* Tu dong bat dau phep do moi sau 2 giay */
HAL_StatusTypeDef DHT20_Poll(
    I2C_HandleTypeDef *hi2c,
    DHT20_Data_t *data
);

#endif