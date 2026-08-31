#include "signals/decoders.h"
#include <cstdint>
#include "round.h"


//Celsius
float calc_coolant_temp(uint8_t raw) {
	float temp = raw * 0.75;
	return temp - 48;
}

//Celsius
float calc_oil_temp(uint8_t raw) {
	return raw - 48;
}

//psi
float calc_boost_pres(uint8_t low, uint8_t high) {
	uint16_t raw = (high << 8) | low;
	float abs_pres = raw * 0.03125;

	float rel_pres = (abs_pres - 1013.25) * 0.0145038; //convert to psi
	return round2(rel_pres); 
}

float calc_rpm(uint8_t low, uint8_t high) {
	uint16_t raw = (high << 8) | low;
	return raw * 0.25;
}

uint8_t calc_eng_temp(uint8_t raw);
uint8_t calc_intake_temp(uint8_t raw);
uint8_t calc_exhaust_temp(uint8_t raw);