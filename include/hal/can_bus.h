#pragma once

#include <Arduino.h>
#include <stdint.h>

// Hardware abstraction for the CAN controller.  Pairs with src/hal/can_bus.cpp.

// Brings up CAN1 and activate filtering
// - Pass 0 to accept every ID, useful for bench testing but should be disabled in finished code
void can_bus_init(uint32_t accept_id);

// Queues one frame for transmission.  
// - len must be 0..8; 
// - Any bytes past len are sent as zero
// - Returns false when every TX mailbox is busy
bool can_send(uint32_t id, const uint8_t* data, uint8_t len);

// Takes one frame off the receive FIFO.  
// - Returns false when the FIFO is empty.
// - data must point to at least 8 bytes.
bool can_read(uint32_t* id, uint8_t* data, uint8_t* len);