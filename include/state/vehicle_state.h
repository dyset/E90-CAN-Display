#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "signals/signal_table.h"

// Everything the device currently believes about the car

struct SignalValue {
	float value = 0.0f;

	// Session extremes, for a peak-hold readout.  
	// - Set to the wrong side of the range so the first real sample always replaces both.
	float peak_min =  1e9f;
	float peak_max = -1e9f;

	// millis() at the last successful decode. 
	uint32_t last_update_ms = 0;

	// False until the first successful decode
	bool ever_valid = false;
};

struct VehicleState {
	SignalValue sig[SIG_COUNT];

	bool     link_up = false;
	uint16_t consecutive_timeouts = 0;
};

// True when the last update is older than four poll intervals for that signal,
// - Scales the threshold depenjding on signal type to avoid false alarms on slower requests
bool signal_is_stale(const VehicleState& vs, SignalId id, uint32_t now_ms);

// Writes a decoded value and updates the timestamp and peak hold
void signal_store(VehicleState& vs, SignalId id, float value, uint32_t now_ms);
