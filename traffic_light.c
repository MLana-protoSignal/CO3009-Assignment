#include "traffic_light.h"
#include "led.h"

/* Thin adapter: the colour -> {A,B} table lives in led.c
 * (RED = 11, YELLOW = 01, GREEN = 10, OFF = 00).                       */
void traffic_set(road_t road, light_color_t color){
    LED_State s;
    switch (color){
        case LIGHT_RED:   s = LED_STATE_RED;    break;
        case LIGHT_GREEN: s = LED_STATE_GREEN;  break;
        case LIGHT_AMBER: s = LED_STATE_YELLOW; break;
        default:          s = LED_STATE_OFF;    break;
    }
    if (road == ROAD_1) LED_TL1_SetState(s);
    else                LED_TL2_SetState(s);
}

void traffic_light_init(void){
    LED_Init();
    traffic_set(ROAD_1, LIGHT_OFF);
    traffic_set(ROAD_2, LIGHT_OFF);
}
