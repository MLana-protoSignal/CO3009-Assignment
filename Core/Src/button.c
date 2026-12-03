#include "button.h"

typedef struct Button_t
{
    GPIO_TypeDef *port;
    uint16_t pin;

    uint8_t last_raw;
    uint8_t stable_state;
    uint8_t debounce_count;

    uint8_t pressed_event;
    uint8_t held_event;

    uint32_t press_start_time;
    uint32_t last_scan_time;

} Button_Manage;


/* Mang quan ly 4 nut nhan */
static Button_Manage buttons[BUTTON_COUNT] =
{
    {GPIOA, GPIO_PIN_8, 1, 0, 0, 0, 0, 0, 0},
    {GPIOA, GPIO_PIN_9, 1, 0, 0, 0, 0, 0, 0},
    {GPIOC, GPIO_PIN_7, 1, 0, 0, 0, 0, 0, 0},
    {GPIOB, GPIO_PIN_6, 1, 0, 0, 0, 0, 0, 0}
};


void Button_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;

    GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_7;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_6;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        buttons[i].last_raw = 0;
        buttons[i].stable_state = 0;
        buttons[i].debounce_count = 0;

        buttons[i].pressed_event = 0;
        buttons[i].held_event = 0;

        buttons[i].press_start_time = 0;
        buttons[i].last_scan_time = HAL_GetTick();
    }
}


/* Quet mot nut nhan */
void Button_ScanOne(uint8_t button)
{
    if (button >= BUTTON_COUNT)
    {
        return;
    }

    uint32_t now = HAL_GetTick();

    /* Chi quet khi da den chu ky 10 ms */
    if (now - buttons[button].last_scan_time < 10)
    {
        return;
    }

    buttons[button].last_scan_time = now;

    uint8_t raw;

    /* Nut nhan active low */
    if (HAL_GPIO_ReadPin(
            buttons[button].port,
            buttons[button].pin) == GPIO_PIN_RESET)
    {
        raw = 1;
    }
    else
    {
        raw = 0;
    }

    /* Xu ly debounce */
    if (raw == buttons[button].last_raw)
    {
        if (buttons[button].debounce_count <
            BUTTON_DEBOUNCE_COUNT)
        {
            buttons[button].debounce_count++;
        }
    }
    else
    {
        buttons[button].last_raw = raw;
        buttons[button].debounce_count = 1;
    }

    /* Xac nhan trang thai on dinh */
    if (buttons[button].debounce_count >=
        BUTTON_DEBOUNCE_COUNT)
    {
        if (buttons[button].stable_state != raw)
        {
            buttons[button].stable_state = raw;

            if (raw == 1)
            {
                /* Vua nhan nut */
                buttons[button].pressed_event = 1;

                buttons[button].press_start_time = now;
                buttons[button].held_event = 0;
            }
            else
            {
                /* Da tha nut */
                buttons[button].held_event = 0;
            }
        }
    }

    /* Kiem tra nhan giu */
    if (buttons[button].stable_state == 1)
    {
        if (now - buttons[button].press_start_time >=
            BUTTON_HOLD_TIME_MS)
        {
            buttons[button].held_event = 1;
        }
    }
}


/* Quet tat ca cac nut */
void Button_ScanAll(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        Button_ScanOne(i);
    }
}


/* Lay su kien nhan moi */
uint8_t isButtonPressed(uint8_t button)
{
    if (button >= BUTTON_COUNT)
    {
        return 0;
    }

    if (buttons[button].pressed_event == 1)
    {
        buttons[button].pressed_event = 0;
        return 1;
    }

    return 0;
}


/* Kiem tra nhan giu */
uint8_t isButtonHeld(uint8_t button)
{
    if (button >= BUTTON_COUNT)
    {
        return 0;
    }

    return buttons[button].held_event;
}


/* Kiem tra nut dang duoc nhan */
uint8_t isButtonDown(uint8_t button)
{
    if (button >= BUTTON_COUNT)
    {
        return 0;
    }

    return buttons[button].stable_state;
}