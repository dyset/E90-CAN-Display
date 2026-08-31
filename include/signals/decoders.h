#pragma once

#include <Arduino.h>
#include <stdint.h>

// Raw DME bytes to human-readable  units

// Crankshaft speed, rpm.  Two bytes, raw * 0.25.
float decode_rpm(const uint8_t* raw);

// Manifold pressure relative to ambient, psi.  Two bytes.
// - Float b/c negative under vacuum
float decode_boost(const uint8_t* raw);

// Commanded boost from the DME, psi. 
// - Optional but useful for noticing a boost leak
float decode_boost_target(const uint8_t* raw);

// Coolant temperature, degrees C.  One byte
float decode_coolant_temp(const uint8_t* raw);

// Oil temperature, degrees C.  One byte
float decode_oil_temp(const uint8_t* raw);

// Intake air temperature after the intercooler, degrees C.
float decode_intake_temp(const uint8_t* raw);

// Exhaust gas temperature, degrees C.
// - N54 has no  EGT sensor, but the funkctionsrahmen lists EGT as a value ¯\_(ツ)_/¯ 
float decode_exhaust_temp(const uint8_t* raw);

// Air/fuel equivalence ratio from the factory wideband, dimensionless.
// - Gas AFR is calculated at display layer to keep the raw value in VehicleState
float decode_lambda(const uint8_t* raw);

// Battery/system voltage, volts.
// - Optional but useful for diag
float decode_batt_volts(const uint8_t* raw);
