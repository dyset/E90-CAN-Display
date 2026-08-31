#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "hal/tft_driver.h"

// Shift light state machine that decides what color the screen should be given current rmp

enum class FlashPhase : uint8_t {
	Off,        // well below the threshold, gauges draw normally
	Approach,   // within the 400-600rpm approach band, flashing amber
	Shift       // at or above the threshold, solid
};

struct ShiftFlash {
	FlashPhase phase;
	bool active;
	Color color;
};
ShiftFlash shift_flash_update(float rpm, uint16_t shift_rpm, uint32_t now_ms);

// Forces the state machine back to Off in
void shift_flash_reset();
