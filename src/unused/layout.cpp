// #include "ui/layout.h"
// #include <cstdint>



// uint8_t layout_compute(uint8_t count, Rect out[6]) {
// 	if (count == 0) {
// 		//Serial.printf("Invalid rect count of %d passed to layout_compute\n", count);
// 		return 0;
// 	}

// 	if (count == 1) {
// 		out[0] = {0, 0, s_w, s_h};
// 		return 1;
// 	} else if (count == 2) {
// 		out[0] = {0, 0, s_w, half_h};
// 		out[1] = {0, half_h, s_w, half_h};
// 		return 2;
// 	} else if (count == 3) {
// 		out[0] = {0, 0, third_w, s_h};
// 		out[1] = {third_w, 0, third_w, s_h};
// 		out[2] = {third_w * 2, 0, third_w, s_h};
// 		return 3;
// 	} else if (count == 4) {
// 		out[0] = {0, 0, half_w, half_h};
// 		out[1] = {half_w, 0, half_w, half_h};
// 		out[2] = {0, half_h, half_w, half_h};
// 		out[3] = {half_w, half_h, half_w, half_h};
// 		return 4;
// 	} else if (count == 5) {
// 		out[0] = {0, 0, half_w, half_h};
// 		out[1] = {half_w, 0, half_w, half_h};
// 		out[2] = {0, half_h, third_w, half_h};
// 		out[3] = {third_w, half_h, third_w, half_h};
// 		out[4] = {third_w * 2, half_h, third_w, half_h};
// 		return 5;
// 	} else if (count >= 6) {
// 		out[0] = {0, 0, third_w, half_h};
// 		out[1] = {third_w, 0, third_w, half_h};
// 		out[2] = {third_w * 2, half_h, third_w, half_h};
// 		out[3] = {0, half_h, third_w, half_h};
// 		out[4] = {third_w, half_h, third_w, half_h};
// 		out[5] = {third_w * 2, half_h, third_w, half_h};
// 		Serial.printf("layout_compute has too many rectangles (%d) fix ya code");
// 		return 6;
// 	}
// }