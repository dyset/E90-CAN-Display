#pragma once

#include <Arduino.h>
#include <stdint.h>

void display_init();
void display_show_run_screen();
void display_update(uint32_t now_ms);