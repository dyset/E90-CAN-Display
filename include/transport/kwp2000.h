#pragma once

#include <Arduino.h>
#include <stdint.h>

// KWP2000/ISO 14230 request building and response parsing.
namespace kwp {
	constexpr uint8_t svc_start_session     = 0x10;
	constexpr uint8_t svc_clear_dtcs        = 0x14;
	constexpr uint8_t svc_read_dtc_by_status = 0x18;
	constexpr uint8_t svc_read_local_id     = 0x21;
	constexpr uint8_t svc_read_measurement  = 0x2C;
	constexpr uint8_t svc_tester_present    = 0x3E;

	constexpr uint8_t positive_offset = 0x40;  // reply service = request + this
	constexpr uint8_t negative_marker = 0x7F;

	constexpr uint8_t nrc_response_pending = 0x78;

	constexpr uint8_t dme_address    = 0x12;
	constexpr uint8_t tester_address = 0xF1;
}

enum class KwpStatus : uint8_t {
	Positive,    // data/len point at the payload
	Negative,    // read nrc
	Pending,     // extend timeout, do not retry
	Malformed    // request is too short
};

struct KwpResponse {
	KwpStatus      status;
	uint8_t        service;   // echoed service with 0x40 already removed
	uint8_t        nrc;       // reason code, only meaningful when Negative
	const uint8_t* data;      // points into the caller's buffer
	uint8_t        len;
};

struct Dtc {
	uint16_t code;    // raw 2-byte fault number
	uint8_t  status;  // status mask: present, stored, pending
};

// --- Request builders ---
// Writes into out and return the number of bytes written. 
// - out must have room for at least 8 bytes.
// - Transmission of requests is handled in transport/bmw_fast.h

// 0x10 0x81 - default diagnostic session NOT WRITE
uint8_t kwp_build_start_session(uint8_t* out);

// 0x3E 0x01 - keepalive. 
// - Must run within 2s of no new traffic else DME disconnects
uint8_t kwp_build_tester_present(uint8_t* out);

// 0x21 <lid> - read by one-byte local identifier.
// 0x2C 0x10 <hi> <lo> - read by two-byte measurement identifier.
// - Which one of these an MSD80 answers is unconfirmed, but
//  possibly irrelevant if using Service 2ch dynamicallyDefineLocalIdentifiers
uint8_t kwp_build_read_local_id(uint8_t lid, uint8_t* out);
uint8_t kwp_build_read_measurement(uint16_t identifier, uint8_t* out);

// 0x18 <status_mask> 0xFF 0xFF - read stored faults.  
// - The reply is longer than 8 bytes, so needs ISO-TP reassembly.
uint8_t kwp_build_read_dtcs(uint8_t status_mask, uint8_t* out);

// 0x14 - erase stored faults.  Supposedly also erases emissions readiness monitors 
// according to randos on the internet, needs confirmation
uint8_t kwp_build_clear_dtcs(uint8_t* out);

// --- Response parsing ---
// Classifies a reassembled KWP payload.  
// - buf must point at the service byte, i.e. after the transport has stripped the address and length bytes.
// - expected_service is the service sent, allowing guarding against stale replies from a previous
//  request being  decoded as the wrong signal by classifying as Malformed
KwpResponse kwp_parse_response(const uint8_t* buf, uint16_t len,
                               uint8_t expected_service);

// Extracts fault records from a positive 0x58 reply.  
// - Returns how many were written to out, never more than max.
uint8_t kwp_parse_dtcs(const uint8_t* buf, uint16_t len, Dtc* out, uint8_t max);

// Human-readable rejection reason for the diagnostics screen.
// Returns a static string
const char* kwp_nrc_string(uint8_t nrc);
