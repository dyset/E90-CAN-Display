#pragma once

#include <Arduino.h>
#include <stdint.h>

// Hardware abstraction for the display panel

// 16-bit colour, 5 bits red / 6 green / 5 blue
using Color = uint16_t;

constexpr Color color_rgb(uint8_t r, uint8_t g, uint8_t b) {
	return (Color)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

// Initialises SPI and the panel, clears to black.  Call once from setup().
void tft_init();

int16_t tft_width();
int16_t tft_height();

void tft_fill_rect(int16_t x, int16_t y, int16_t w, int16_t h, Color c);
void tft_draw_rect(int16_t x, int16_t y, int16_t w, int16_t h, Color c);
void tft_draw_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, Color c);

// Draws s with its top-left corner at (x, y).
// - size is the GFX integer font multiplier
void tft_draw_text(int16_t x, int16_t y, uint8_t size, Color fg, const char* s);

// Pixel width s would occupy at the given size, without drawing anything.
// - Allows widgets to center varying values inside cells and determine what needs to be redrawn
int16_t tft_text_width(uint8_t size, const char* s);

// Arc from a0_deg to a1_deg, measured clockwise with 0 at 12 o'clock.
// - thickness is in pixels, drawn inward from radius r. 
void tft_draw_arc(int16_t cx, int16_t cy, int16_t r, int16_t thickness,
                  float a0_deg, float a1_deg, Color c);

// Backlight pct
void tft_set_brightness(uint8_t pct);
