#pragma once

#include <Arduino.h>
#include <cstdint>
#include <stdint.h>

struct VehicleState {
	bool valid = false;
	uint32_t last_update_ms = 0;
	uint8_t boost = 0;
	uint8_t oil_temp = 0;
	uint8_t coolant_temp = 0;
	uint8_t eng_temp;
	uint8_t intake_temp;
	uint8_t exhaust_temp;
	uint8_t raw_rpm;
};

struct UiState {
	bool show_boost = false;
	bool show_otemp = false;
	bool show_ctemp = false;
	uint32_t last_update_ms = 0;
	bool browse_mode = true;
};

struct SharedState {
	VehicleState v_state;
	UiState ui_state;
};

extern SharedState glo_state;