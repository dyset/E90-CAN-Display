#pragma once

#include <Arduino.h>
#include <cstdint>

struct Rect {int16_t x, y, w, h;}; 

constexpr uint16_t s_w = 320;
constexpr uint16_t s_h = 480;
constexpr int16_t half_w = s_w / 2;
constexpr int16_t half_h = s_h / 2;
constexpr int16_t third_w = s_w / 3;
constexpr int16_t third_h = s_h / 3;

// Fills out[] with positions and sizes of info cells, and returns the number of cells written
//
// count is clamped between 0 and 6. Passing 0 returns 0 and writes nothing, passing >6 returns 6 and writes 6. 
//
// Arrangement per count:
//   1  1x1 (full screen)
//   2  1x2 (split hotdog style)
//   3  3x1
//   4  2x2
//   5  two on top, three below
//   6  3x2

// rendering order goes left to right, top to bottom
// ex for 2x2 rendering order is TL, TR, BL, BR
uint8_t layout_compute(uint8_t count, Rect out[6]);



// could add parameters for screen height and width if using multiple screen sizes (unlikely)
