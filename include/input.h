#pragma once

#include <Arduino.h>
#include <stdint.h>

struct InputEvent {
	int8_t rotation;
	bool short_press;
	bool long_press;
};

constexpr uint32_t long_press_ms = 500;
void input_init();

InputEvent input_update(uint32_t now_ms);
