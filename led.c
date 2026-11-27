#include "led.h"

/* LED don LD2 */
#define LED_GPIO_Port GPIOA
#define LED_Pin       GPIO_PIN_5

static uint8_t ledState = 0;


/* Khoi tao LED don */
void LED_Init(void)
{
    LED_Off();
}


/* Bat LED don */
void LED_On(void)
{
    HAL_GPIO_WritePin(
        LED_GPIO_Port,
        LED_Pin,
        GPIO_PIN_SET
    );

    ledState = 1;
}


/* Tat LED don */
void LED_Off(void)
{
    HAL_GPIO_WritePin(
        LED_GPIO_Port,
        LED_Pin,
        GPIO_PIN_RESET
    );

    ledState = 0;
}


/* Dao trang thai LED don */
void LED_Toggle(void)
{
    if (ledState == 1)
    {
        LED_Off();
    }
    else
    {
        LED_On();
    }
}


/* Kiem tra LED don */
uint8_t LED_IsOn(void)
{
    return ledState;
}


/* Dieu khien module den 2 chan */
void LED_ModuleSetState(
    GPIO_TypeDef *portA,
    uint16_t pinA,
    GPIO_TypeDef *portB,
    uint16_t pinB,
    LED_State state
)
{
    GPIO_PinState signalA = GPIO_PIN_RESET;
    GPIO_PinState signalB = GPIO_PIN_RESET;

    switch (state)
    {
        case LED_STATE_OFF:
            signalA = GPIO_PIN_RESET;
            signalB = GPIO_PIN_RESET;
            break;

        case LED_STATE_YELLOW:
            signalA = GPIO_PIN_RESET;
            signalB = GPIO_PIN_SET;
            break;

        case LED_STATE_GREEN:
            signalA = GPIO_PIN_SET;
            signalB = GPIO_PIN_RESET;
            break;

        case LED_STATE_RED:
            signalA = GPIO_PIN_SET;
            signalB = GPIO_PIN_SET;
            break;

        default:
            signalA = GPIO_PIN_RESET;
            signalB = GPIO_PIN_RESET;
            break;
    }

    HAL_GPIO_WritePin(portA, pinA, signalA);
    HAL_GPIO_WritePin(portB, pinB, signalB);
}


/* Module den TL1
   A = PB3
   B = PB5
*/
void LED_TL1_SetState(LED_State state)
{
    LED_ModuleSetState(
        GPIOB, GPIO_PIN_3,
        GPIOB, GPIO_PIN_5,
        state
    );
}


/* Module den TL2
   A = PB4
   B = PB10
*/
void LED_TL2_SetState(LED_State state)
{
    LED_ModuleSetState(
        GPIOB, GPIO_PIN_4,
        GPIOB, GPIO_PIN_10,
        state
    );
}