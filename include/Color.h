#pragma once

#include "Interval.h"
#include <glm/glm.hpp>
#include <fstream>

inline float linearToGammaSpace(float linearVal){
	if (linearVal > 0)
		return glm::pow(linearVal, 1.0f / 2.2f);

	return 0;
}

inline void writeColor(std::ofstream& out, const glm::vec3& pixelColor) {
	// convert to gamma space
	float r{ linearToGammaSpace(pixelColor.r) };
	float g{ linearToGammaSpace(pixelColor.g) };
	float b{ linearToGammaSpace(pixelColor.b) };

	// used to clamp color values
	static const Interval colorInterval{ 0.0f, 1.0f };
	r = colorInterval.clamp(r);
	g = colorInterval.clamp(g);
	b = colorInterval.clamp(b);

	// for outputting to image convert to int range 0 - 255,
	// first go from range floats[0.0, 1.0] to ints[0, 256], then truncate to [0, 255]
	int rByte{ std::min(255, static_cast<int>(256 * r)) };
	int gByte{ std::min(255, static_cast<int>(256 * g)) };
	int bByte{ std::min(255, static_cast<int>(256 * b)) };

	out.put(static_cast<char>(rByte));
	out.put(static_cast<char>(gByte));
	out.put(static_cast<char>(bByte));
}