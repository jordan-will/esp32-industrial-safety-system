#pragma once
#include <stdbool.h>

void sensor_init(void);

bool sensor_door_closed(void);
bool sensor_piece_present();
