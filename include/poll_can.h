#pragma once

#include <Arduino.h>

#include "../include/shared_state.h"
#include <stdint.h>

void poll_can_init();
void can_poll(uint32_t now_ms, VehicleState* state);