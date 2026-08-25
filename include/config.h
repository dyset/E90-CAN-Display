#pragma once
#include <cstdint>


namespace kwp {
	constexpr uint32_t dme_request_id = 0x612; 
	constexpr uint32_t dme_response_id = 0x6F1; 
	constexpr uint32_t dme_pos_resp = 0x61;
	constexpr uint32_t dme_neg_resp = 0x7F;
	constexpr uint32_t poll_interval_ms = 50;
	constexpr uint32_t stale_timeout_ms = 500;
  }

  namespace pins {
	//SN65HVD230 CAN tranceiver
	constexpr uint8_t can_rx = 23;
	constexpr uint8_t can_tx = 22;

	//ST7789 SPI display
	constexpr uint8_t tft_cs = 10;  //chip select
	constexpr uint8_t tft_dc = 9;  //data and command
	constexpr uint8_t tft_rst = 8; //reset
	//constexpr uint8_t tft_bl = 5; if i get a screen with a backlight option
	//3.3v -> VCC
	//gnd -> gnd
	//11 -> SDA
	//13 -> SCL/CLK

	//EC11 Encoder 
	constexpr uint8_t enc_a = 2;
	constexpr uint8_t enc_b = 3;
	constexpr uint8_t enc_sw = 4;
  }