#pragma once

#include <Arduino.h>
#include <stdint.h>

// The catalogue of everything we want to read from the DME. 

enum SignalId : uint8_t {
	SIG_RPM,
	SIG_BOOST,
	SIG_BOOST_TARGET,
	SIG_COOLANT_TEMP,
	SIG_OIL_TEMP,
	SIG_INTAKE_TEMP,
	SIG_EXHAUST_TEMP,
	SIG_LAMBDA,
	SIG_BATT_VOLTS,
	SIG_COUNT
};

// Stored in Settings::visible[] for an empty gauge slot.  Deliberately not a
// SignalId value so it can never be used as an index by accident.
constexpr uint8_t SIG_NONE = 0xFF;

struct SignalDef {
	const char* short_name;
	const char* unit;

	// The exact KWP payload to send, service byte first.
	uint8_t request[4];

	// Bytes of `request` that are real. 
	// - allows us to add more later
	uint8_t request_len;

	// Where this signal's value starts inside the positive reply payload, and
	// how many bytes it occupies.
	uint8_t data_offset;
	uint8_t data_bytes;

	// Raw bytes to engineering units.
	float (*decode)(const uint8_t* raw);

	// How often this signal is worth asking for to allow important metrics to be updated more frequently
	uint16_t poll_interval_ms;

	// Dial sweep endpoints and font scaling range
	float display_min;
	float display_max;

	// Tile turns a warning colour outside these
	float warn_above;
	float warn_below;
};

extern const SignalDef SIGNALS[SIG_COUNT];

// Bounds-checked accessor
const SignalDef& signal_def(SignalId id);

// False when request_len is 0
bool signal_is_known(SignalId id);
