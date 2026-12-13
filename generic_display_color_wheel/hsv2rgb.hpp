float mapfloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return ((x - in_min) / (in_max - in_min)) * (out_max - out_min) + out_min;
}

uint16_t hsv2rgb(float h, float s, float v) {
	float r, g, b;
	
	float c = v * s;
	float x = c * (1 - abs(fmod(h / 60, 2) - 1));
	float m = v - c;

	switch((int) h / 60) {
		case 0:
			r = c + m; g = x + m; b = 0 + m;
			break;
		case 1:
			r = x + m; g = c + m; b = 0 + m;
			break;
		case 2:
			r = 0 + m; g = c + m; b = x + m;
			break;
		case 3:
			r = 0 + m; g = x + m; b = c + m;
			break;
		case 4:
			r = x + m; g = 0 + m; b = c + m;
			break;
		case 5:
			r = c + m; g = 0 + m; b = x + m;
			break;
	}
	// r | g | b : number of bits per color : 5 | 6 | 4
	return (uint16_t) (r * 0x1F) | (uint16_t) (g * 0x3F) << 5 | (uint16_t) (b * 0x0F) << 12; 
}