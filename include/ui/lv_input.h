#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "input.h"
#include "lvgl.h"

void lv_input_init();

void lv_input_set_group(lv_group_t* group);

lv_indev_t* lv_input_indev();

InputEvent lv_input_unhandled(uint32_t now_ms);
