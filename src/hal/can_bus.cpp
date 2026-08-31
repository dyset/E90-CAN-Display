#include "hal/can_bus.h"

#include "cstdint"
#include <FlexCAN_T4.h>

FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> can; 

//Simple wrapper functions to make building CAN messages easier and shorter

void rxtx_wrapper_init() {
	can.begin();
	can.setBaudRate(500000);

}

//TODO msg acceptance filter

bool  can_send(uint32_t id, const uint8_t* data, uint8_t len) {
	CAN_message_t msg;
	msg.id = id;
	msg.len = len;
	for ( uint8_t i = 0; i < 8; i++ ) msg.buf[i] = data[i];
	return can.write(msg);
}

bool can_read(uint32_t* id, uint8_t* data, uint8_t* len) {
	CAN_message_t msg;
	if (!can.read(msg)) return false;
	*id = msg.id;
	*len = msg.len;
	for ( uint8_t i = 0; i < 8; i++ ) data[i] = msg.buf[i];
	return true;
}