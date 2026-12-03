#include "dht20.h"

/* Trang thai do */
static uint8_t dht20_busy = 0;

static uint32_t dht20_start_time = 0;
static uint32_t dht20_last_read_time = 0;


/* Kiem tra va khoi tao calibration */
HAL_StatusTypeDef DHT20_Init(
    I2C_HandleTypeDef *hi2c
)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t cmd = 0x71;
    uint8_t status = 0;

    if (HAL_I2C_Master_Transmit(
            hi2c,
            DHT20_ADDRESS,
            &cmd,
            1,
            100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (HAL_I2C_Master_Receive(
            hi2c,
            DHT20_ADDRESS,
            &status,
            1,
            100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    /* Bit 3 = calibration enabled */
    if ((status & 0x08) == 0)
    {
        uint8_t init_cmd[3] =
        {
            0xBE, 0x08, 0x00
        };

        if (HAL_I2C_Master_Transmit(
                hi2c,
                DHT20_ADDRESS,
                init_cmd,
                3,
                100) != HAL_OK)
        {
            return HAL_ERROR;
        }
    }

    dht20_busy = 0;
    dht20_last_read_time = HAL_GetTick();

    return HAL_OK;
}


/* Bat dau phep do */
HAL_StatusTypeDef DHT20_Start(
    I2C_HandleTypeDef *hi2c
)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    if (dht20_busy == 1)
    {
        return HAL_BUSY;
    }

    uint8_t cmd[3] =
    {
        0xAC, 0x33, 0x00
    };

    if (HAL_I2C_Master_Transmit(
            hi2c,
            DHT20_ADDRESS,
            cmd,
            3,
            100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    dht20_busy = 1;
    dht20_start_time = HAL_GetTick();

    return HAL_OK;
}


/* Kiem tra cam bien da do xong chua */
HAL_StatusTypeDef DHT20_Task(
    I2C_HandleTypeDef *hi2c,
    DHT20_Data_t *data
)
{
    if (hi2c == NULL || data == NULL)
    {
        return HAL_ERROR;
    }

    if (dht20_busy == 0)
    {
        return HAL_ERROR;
    }

    /* Cho du 80 ms bang HAL_GetTick */
    if (HAL_GetTick() - dht20_start_time < 80)
    {
        return HAL_BUSY;
    }

    uint8_t buffer[7] = {0};

    /* Doc 7 byte: status, data va CRC */
    if (HAL_I2C_Master_Receive(
            hi2c,
            DHT20_ADDRESS,
            buffer,
            7,
            100) != HAL_OK)
    {
        dht20_busy = 0;
        return HAL_ERROR;
    }

    /* Bit 7 = 1: cam bien dang ban */
    if (buffer[0] & 0x80)
    {
        dht20_busy = 0;
        return HAL_BUSY;
    }

    /* Du lieu do am */
    uint32_t raw_humidity =
        ((uint32_t)buffer[1] << 12) |
        ((uint32_t)buffer[2] << 4) |
        ((uint32_t)buffer[3] >> 4);

    /* Du lieu nhiet do */
    uint32_t raw_temperature =
        (((uint32_t)buffer[3] & 0x0F) << 16) |
        ((uint32_t)buffer[4] << 8) |
        ((uint32_t)buffer[5]);

    /* Chuyen doi theo datasheet */
    data->humidity =
        ((float)raw_humidity * 100.0f) / 1048576.0f;

    data->temperature =
        ((float)raw_temperature * 200.0f) /
        1048576.0f - 50.0f;

    dht20_busy = 0;
    dht20_last_read_time = HAL_GetTick();

    return HAL_OK;
}


/* Tu dong do moi 2 giay */
HAL_StatusTypeDef DHT20_Poll(
    I2C_HandleTypeDef *hi2c,
    DHT20_Data_t *data
)
{
    if (dht20_busy == 0)
    {
        if (HAL_GetTick() - dht20_last_read_time >=
            DHT20_READ_INTERVAL)
        {
            return DHT20_Start(hi2c);
        }

        return HAL_BUSY;
    }

    return DHT20_Task(hi2c, data);
}