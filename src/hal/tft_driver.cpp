#include "hal/tft_driver.h"

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <cstdint>
#include "Adafruit_ST77xx.h"
#include "config.h"
#include "input.h"

//TODO make sure to have screen dim on inactivity and awaken on encoder input
//TODO custom init message/image - slur incoming


Adafruit_ST7789 tft = Adafruit_ST7789(pins::tft_cs, pins::tft_dc, pins::tft_rst);

void display_init() {
	Serial.begin(115200);
	Serial.println("display init");
	// pinMode(pins::tft_bl, OUTPUT);

	// analogWrite(pins::tft_bl, 100);
	tft.init(240, 320, SPI_MODE3);
	tft.setSPISpeed(8000000);
	//tft.enableDisplay(true); // Maybe unneccesary
	tft.setRotation(3);  
	tft.fillScreen(ST77XX_BLACK);
	tft.setTextSize(2);
	tft.setTextColor(ST77XX_BLUE);
	tft.print("test");
}

int curr_prof = 0;

void display_update(uint32_t now_ms) {
	// if (input_update(now_ms)) {
	// 	curr_prof = g_state.ui.profile_id;
	// 	tft.print(get_profile_by_id(curr_prof)->display_name);
	// }
}