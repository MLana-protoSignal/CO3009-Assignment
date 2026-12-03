#ifndef __TRAFFIC_LIGHT_H__
#define __TRAFFIC_LIGHT_H__

#include "global.h"

void traffic_light_init(void);
void traffic_set(road_t road, light_color_t color);

#endif
