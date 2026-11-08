#include "software_timer.h"

void set_timer(void);

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim) {
    if (htim->Instance == TIM2) SCH_Update();
}
