#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "signals/signal_table.h"

// User configuration that survives a power cycle.

enum class RenderMode : uint8_t { Numeric, Dial, Bar };

struct Settings {
	// Identifies a valid, current-format block.  'CANW' as ASCII.  Fresh flash
	// reads back as 0xFF everywhere, so without a magic number the first boot
	// would load garbage and look like a bug in the UI.
	uint32_t magic;

	// Bumped whenever the fields below change shape.  A mismatch means the
	// stored block was written by older firmware and must be discarded rather
	// than reinterpreted as the new layout.
	uint8_t version;

	// Which metric occupies each gauge slot, as SignalId values, with SIG_NONE
	// for an unused slot.  This array is the reason the signal table has to be
	// indexable: what gets written to flash is a number, and on the next boot
	// only a table can turn that number back into a metric.
	uint8_t visible[6];
	uint8_t visible_count;   // 1..6

	uint8_t render_mode;     // RenderMode

	bool     shift_light_enabled;
	uint16_t shift_rpm;

	uint8_t brightness;      // 0..100 percent

	bool use_fahrenheit;
	bool use_bar;            // false = psi

	// Sum over every preceding byte.  Catches a write interrupted by the
	// ignition being switched off mid-save, which magic and version alone
	// would not detect.
	uint8_t checksum;
};

extern Settings settings;

// Reads flash and validates magic, version, and checksum.  On any mismatch it
// silently loads defaults instead of failing, so a corrupt or never-written
// EEPROM still produces a device that boots and works.
// Returns false when defaults were used, which is worth logging over serial.
bool settings_load();

// Writes the current settings and recomputes the checksum.
//
// Call this on menu exit only.  Calling it per encoder click would issue a
// flash write for every detent of a knob, and the emulated EEPROM has a finite
// erase budget per cell.
void settings_save();

// Overwrites the in-memory settings with a sane starting configuration.  Does
// not write flash.
void settings_reset_defaults();
