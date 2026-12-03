#include "lcd_i2c.h"
#include <stdio.h>

#define LCD_RS  0x01
#define LCD_EN  0x04
#define LCD_BL  0x08

#define LCD_QUEUE_SIZE 128

typedef struct
{
    uint8_t data;
    uint8_t is_data;

} LCD_Item;


/* Bien LCD */
static I2C_HandleTypeDef *lcd_i2c;

static uint8_t lcd_backlight = LCD_BL;

/* Mang hang doi LCD */
static LCD_Item lcd_queue[LCD_QUEUE_SIZE];

static uint8_t lcd_write_index = 0;
static uint8_t lcd_read_index = 0;

/* Trang thai khoi tao */
static uint8_t lcd_init_step = 0;
static uint8_t lcd_initialized = 0;

static uint32_t lcd_wait_time = 0;


/* Them mot lenh hoac ky tu vao hang doi */
static void LCD_Queue(uint8_t data, uint8_t is_data)
{
    uint8_t next_index =
        (lcd_write_index + 1) % LCD_QUEUE_SIZE;

    /* Hang doi day */
    if (next_index == lcd_read_index)
    {
        return;
    }

    lcd_queue[lcd_write_index].data = data;
    lcd_queue[lcd_write_index].is_data = is_data;

    lcd_write_index = next_index;
}


/* Gui du lieu den IC I2C LCD */
volatile HAL_StatusTypeDef lcd_i2c_status;

static void LCD_ExpanderWrite(uint8_t data)
{
    data |= lcd_backlight;

    lcd_i2c_status = HAL_I2C_Master_Transmit(
        lcd_i2c,
        LCD_ADDRESS,
        &data,
        1,
        100
    );
}


/* Tao xung Enable */
static void LCD_Enable(uint8_t data)
{
    LCD_ExpanderWrite(data | LCD_EN);

    LCD_ExpanderWrite(data & ~LCD_EN);
}


/* Gui 4 bit */
static void LCD_Write4Bits(uint8_t data)
{
    LCD_ExpanderWrite(data);
    LCD_Enable(data);
}


/* Gui lenh 8 bit */
static void LCD_SendCommand(uint8_t cmd)
{
    uint8_t high = cmd & 0xF0;
    uint8_t low  = (cmd << 4) & 0xF0;

    LCD_Write4Bits(high);
    LCD_Write4Bits(low);
}


/* Gui ky tu 8 bit */
static void LCD_SendData(uint8_t data)
{
    uint8_t high = (data & 0xF0) | LCD_RS;
    uint8_t low  = ((data << 4) & 0xF0) | LCD_RS;

    LCD_Write4Bits(high);
    LCD_Write4Bits(low);
}


/* Khoi tao LCD */
void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    lcd_i2c = hi2c;

    lcd_init_step = 0;
    lcd_initialized = 0;

    lcd_write_index = 0;
    lcd_read_index = 0;

    lcd_wait_time = HAL_GetTick() + 50;
}


/* Xu ly LCD khong dung HAL_Delay */
void LCD_Task(void)
{
    uint32_t now = HAL_GetTick();

    /* Kiem tra thoi gian cho */
    if ((int32_t)(now - lcd_wait_time) < 0)
    {
        return;
    }

    /* Khoi tao LCD */
    if (lcd_initialized == 0)
    {
        switch (lcd_init_step)
        {
            case 0:
                LCD_Write4Bits(0x30);
                lcd_wait_time = now + 5;
                lcd_init_step++;
                break;

            case 1:
                LCD_Write4Bits(0x30);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 2:
                LCD_Write4Bits(0x30);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 3:
                LCD_Write4Bits(0x20);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 4:
                LCD_SendCommand(0x28);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 5:
                LCD_SendCommand(0x0C);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 6:
                LCD_SendCommand(0x06);
                lcd_wait_time = now + 1;
                lcd_init_step++;
                break;

            case 7:
                LCD_SendCommand(0x01);
                lcd_wait_time = now + 2;
                lcd_init_step++;
                break;

            default:
                lcd_initialized = 1;
                break;
        }

        return;
    }

    /* Neu hang doi rong thi khong lam gi */
    if (lcd_read_index == lcd_write_index)
    {
        return;
    }

    /* Lay mot phan tu trong hang doi */
    LCD_Item item = lcd_queue[lcd_read_index];

    lcd_read_index =
        (lcd_read_index + 1) % LCD_QUEUE_SIZE;

    /* Gui lenh hoac ky tu */
    if (item.is_data == 1)
    {
        LCD_SendData(item.data);
    }
    else
    {
        LCD_SendCommand(item.data);
    }

    /* Lenh Clear can thoi gian lau hon */
    if (item.data == 0x01 || item.data == 0x02)
    {
        lcd_wait_time = now + 2;
    }
    else
    {
        lcd_wait_time = now + 1;
    }
}


/* Tra ve 1 khi LCD da khoi tao xong va hang doi rong (them moi:
   display.c chi day du lieu moi vao khi LCD ranh, tranh tran hang doi) */
uint8_t LCD_IsIdle(void)
{
    return (lcd_initialized == 1 && lcd_read_index == lcd_write_index) ? 1 : 0;
}


/* Xoa LCD */
void LCD_Clear(void)
{
    LCD_Queue(0x01, 0);
}


/* Di chuyen con tro */
void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    switch (row)
    {
        case 0:
            address = 0x00 + col;
            break;

        case 1:
            address = 0x40 + col;
            break;

        case 2:
            address = 0x14 + col;
            break;

        case 3:
            address = 0x54 + col;
            break;

        default:
            return;
    }

    LCD_Queue(0x80 | address, 0);
}


/* In chuoi */
void LCD_SendString(char *str)
{
    if (str == NULL)
    {
        return;
    }

    while (*str)
    {
        LCD_Queue((uint8_t)*str, 1);
        str++;
    }
}


/* In so nguyen */
void LCD_SendNumber(int32_t number)
{
    char buffer[16];

    snprintf(
        buffer,
        sizeof(buffer),
        "%ld",
        (long)number
    );

    LCD_SendString(buffer);
}

/* Bat tat den nen */
void LCD_Backlight(uint8_t state)
{
    if (state == 1)
    {
        lcd_backlight = LCD_BL;
    }
    else
    {
        lcd_backlight = 0;
    }

    LCD_ExpanderWrite(0);
}
