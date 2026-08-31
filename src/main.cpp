#include <Arduino.h>
#include <cstdint>
#include "core_pins.h"
#include "lvgl.h"

#define HOR_RES 320
#define VER_RES 480
#define BUF_SIZE (HOR_RES * 40 * 2)

static uint8_t lv_buffer[BUF_SIZE];

static uint32_t my_tick() {
  return millis();
}

void setup() {

}

void loop() {
  // put your main code here, to run repeatedly:
}
