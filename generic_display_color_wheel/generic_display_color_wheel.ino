#include "TFT.h"
#include "SPI.h"
#include "math.h"
#include "hsv2rgb.hpp"

#define cs 10 // CS pin
#define rs 9 	// RS pin
#define rst 8 // RST pin

TFT screen = TFT(cs, rs, rst);

void setup() {
  screen.begin();
	screen.setRotation(2);
	screen.background(255, 255, 255);
}

float v = 1.0;
bool up = false;
void loop() {
	uint16_t clr;
	float h, s;
	for(int i = 0; i < 160; i++) {
		for(int j = 0; j < 128; j++) {
			int x = j - 64, y = i - 80;
			float d = hypot(x, y);
			if(d <= 64) {
				if(x == 0) {
					if(y < 0) h = 0.0;
					else h = 180.0;
				} else {
					h = mapfloat(atan((float) y / x), (-1.0 * M_PI)/2.0, M_PI/2.0, 0.0, 180.0);
					if(x < 0 ) h += 180.0;
				} 
				s = mapfloat(d, 0.0, 64.0, 0.0, 1.0);
				clr = hsv2rgb(h, s, v);
				screen.drawPixel(j, i, clr);
			}
		}
	}
	if(up) {
		v += 0.1;
		if(v > 1.0) { v = 1.00; up = false; }
	} else {
		v -= 0.1;
		if(v < 0.1) { v = 0.05; up = true; }
	}
	delay(2000);
}
