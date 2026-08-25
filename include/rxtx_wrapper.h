#pragma once

#include <Arduino.h>
#include <stdint.h>

void rxtx_wrapper_init();
bool can_send(uint32_t id, const uint8_t* data, uint8_t len);
bool can_read(uint32_t* id, uint8_t* data, uint8_t* len);