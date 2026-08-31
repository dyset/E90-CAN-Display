#pragma once

#include <Arduino.h>
#include <stdint.h>

// Where the user is in the interface right now.
// - Deliberately NOT persisted so that after a power cycle the device
//  will play intro anim and go to gauge screen

enum class Screen : uint8_t {
	Splash,
	Gauges,
	Menu,
	DtcList,
	Diagnostics   // link state, timeout counts, last rejection reason
};

// What a rotation of the encoder currently means.  
// - Prevents menu movement when adjusting values like brightness
enum class InputMode : uint8_t {
	Navigate,
	Adjust      
};

struct UiState {
	Screen    screen = Screen::Splash;
	InputMode mode   = InputMode::Navigate;

	uint8_t menu_cursor = 0;
	uint8_t dtc_scroll  = 0;

	// Set by anything that changes what should be on screen
	// - Cleared by the renderer once it has repainted.
	bool dirty = true;

	// Forces one full repaint instead of a partial update
	// - Used after a screen change or a gauge-set change, 
	//  where the cached backgrounds are invalid.
	bool full_redraw = true;

	// millis() of the last encoder turn or press in case i want to add dimming
	uint32_t last_interaction_ms = 0;
};
