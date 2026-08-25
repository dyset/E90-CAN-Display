#include "input.h"
#include "Encoder.h"
#include "config.h"
#include "core_pins.h"
#include <cstdint>
#include <sys/_intsup.h>
#include <shared_state.h>

int encA = pins::enc_a;
int encB = pins::enc_b;
int sw = pins::enc_sw;

Encoder enc = Encoder(encA, encB);
long oldPos;


void input_init() {
	Serial.begin(9600);
	Serial.println("Input init");

	pinMode(encA, INPUT);
	pinMode(encB, INPUT); 
	pinMode(sw, INPUT);	
}

bool button_press() {
	if (!digitalRead(sw)) {
		delay(5);
		if (!digitalRead(sw)) {
			return true;
		}
	}
	return false;
}

bool input_update(uint32_t now_ms) {
	long newPos = enc.read();
	if (newPos == oldPos || !glo_state.ui_state.browse_mode) return false;



	return true;
}