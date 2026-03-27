#pragma once
#include <stdint.h>
#include <stdbool.h>

void actuador_init(void);

void actuador_on(void);
void actuador_off(void);

void actuador_pulse(uint32_t duration_ms);

bool actuator_is_active(void);