#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "signals/signal_table.h"

// Decides what to ask the DME for next based on time since each prev request
// - reads SIGNALS to know what to request, passes bytes to transport/, and writes
//  decoded values into VehicleState.


enum class LinkState : uint8_t {
	Disconnected,     
	SessionStarting,  // start-session sent and waiting for reply
	Running,          // signals are being answered
	Lost              // several requests timed out in a row
};

void poll_scheduler_init();

// Call every main-loop pass.  
// - One request at a time due to KWP not having rquest IDs possibly leading to ambiguous replies
// - Can: collect a finished reply, issue the next due request, or send a keepalive.
// - Signal choice is combination of priority tree + overdue tracking
void poll_scheduler_update(uint32_t now_ms);

LinkState poll_scheduler_link_state();

// Queues a fault-code read
// - Handled outside of the scheduler since fault codes are read upon user request and/or catastrophic error 
void poll_scheduler_request_dtcs();

// True once the DTC read has finished
bool poll_scheduler_dtcs_ready();

// TODO setting for consistent DTC polling
