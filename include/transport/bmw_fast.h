#pragma once

#include <Arduino.h>
#include <stdint.h>

enum class FastResult : uint8_t {
	None,       // still waiting, nothing to collect yet
	Complete,   // a full payload is available
	Timeout     // no reply within the deadline
};

// Longest a module may take before the request is written off.
constexpr uint32_t fast_timeout_ms = 250;
constexpr uint16_t fast_rx_buffer_size = 256;

void fast_init();

// Sends payload to target (0x12 for the DME) and starts the response timer.
// Returns false if a request is already outstanding.
bool fast_send_request(uint8_t target, const uint8_t* payload, uint8_t len);

// Call every main-loop pass, before the scheduler.  Drains can_read() in a
// loop, classifies each frame, and reassembles multi-frame replies.
void fast_poll(uint32_t now_ms);

// Collects a finished reply.  
// - On Complete, out receives the payload with the address and PCI bytes already stripped
// 	so it begins at the KWP service byte and can be handed straight to kwp_parse_response.
//
// - out must have room for fast_rx_buffer_size bytes.  Calling this clears the
// 	outstanding request either way, so Timeout is reported exactly once.
FastResult fast_take_response(uint8_t* out, uint16_t* out_len);

// Restarts the response timer without clearing the outstanding request.
//
// - This exists in case we receive a negative reply carrying reason 0x78
// 	(ResponsePending) 
// - The transport cannot recognise that on its own, so the scheduler parses the reply,
// 	sees Pending, and calls this to buy another timeout window.
void fast_extend_timeout(uint32_t now_ms);

// # of requests that have timed out back to back
// - Reset by any successful reply.  
// - The poll scheduler watches this to decide the link is dead and show
// 	a "no connection" screen instead of silently retrying forever.
uint16_t fast_consecutive_timeouts();

// True while a request is outstanding.  The scheduler checks this before issuing the next one.
bool fast_is_busy();
