#pragma once

#include <cstdint>
float calc_coolant_temp(uint8_t raw);
float calc_boost_pres(uint8_t low, uint8_t high);
float calc_rpm(uint8_t low, uint8_t high);
uint8_t calc_oil_temp(uint8_t raw);
uint8_t calc_eng_temp(uint8_t raw);
uint8_t calc_intake_temp(uint8_t raw);
uint8_t calc_exhaust_t(uint8_t raw);
