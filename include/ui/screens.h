#pragma once

#include <Arduino.h>
#include <stdint.h>
#include "input.h"

// Live gauges (screen_build.cpp)
void screen_gauges_enter();
void screen_gauges_draw(uint32_t now_ms);
void screen_gauges_handle_input(const InputEvent& ev, uint32_t now_ms);

// Settings menu (screen_menu.cpp)
void screen_menu_enter();
void screen_menu_draw(uint32_t now_ms);
void screen_menu_handle_input(const InputEvent& ev, uint32_t now_ms);

// --- Fault codes (dtc.cpp)
void screen_dtc_enter();
void screen_dtc_draw(uint32_t now_ms);
void screen_dtc_handle_input(const InputEvent& ev, uint32_t now_ms);
