#pragma once

#include <stdint.h>

#include "hal/tft_driver.h"

namespace theme {
	// Base palette
	constexpr Color background   = color_rgb(  0,   0,   0);
	constexpr Color foreground   = color_rgb(235, 235, 235);
	constexpr Color muted        = color_rgb(110, 110, 110);  // labels, units
	constexpr Color accent       = color_rgb(  0, 150, 255);  // selection, cursor
	constexpr Color divider      = color_rgb( 45,  45,  45);  // cell gutters

	// Value states. 
	constexpr Color normal       = foreground;
	constexpr Color warning      = color_rgb(255, 170,   0);
	constexpr Color critical     = color_rgb(255,  40,  40);
	constexpr Color stale        = color_rgb( 70,  70,  70);

	// Shift light floods
	constexpr Color shift_approach = color_rgb(255, 170,   0);
	constexpr Color shift_now      = color_rgb(255,   0,   0);

	constexpr uint8_t font_label = 1;   //  6x8   - tile labels and units
	constexpr uint8_t font_small = 2;   // 12x16  - menu items, DTC list
	constexpr uint8_t font_med   = 4;   // 24x32  - value in a 6-up layout
	constexpr uint8_t font_large = 6;   // 36x48  - value in a 2-up layout
	constexpr uint8_t font_huge  = 9;   // 54x72  - value in a 1-up layout

	constexpr int16_t gutter = 4;

	constexpr uint8_t  dim_brightness_pct = 20;
	constexpr uint32_t dim_after_ms       = 30000;
}
