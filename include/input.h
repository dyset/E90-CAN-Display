#pragma once

#include <Arduino.h>
#include <stdint.h>

void input_init();
bool input_update(uint32_t now_ms);
bool buttonPress();

