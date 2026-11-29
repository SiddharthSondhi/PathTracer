#pragma once

#include "Interval.h"
#include <glm/glm.hpp>
#include <fstream>


inline void writeColor(std::ofstream& out, const glm::vec3& pixelColor) {
	// used to clamp color values
	static const Interval colorInterval{ 0.0f, 1.0f };

	// for outputting to image convert to int range 0 - 255,
	// first go from range floats[0.0, 1.0] to ints[0, 256], then truncate to [0, 255]
	int r{ std::min(255, static_cast<int>(256 * colorInterval.clamp(pixelColor.x))) };
	int g{ std::min(255, static_cast<int>(256 * colorInterval.clamp(pixelColor.y))) };
	int b{ std::min(255, static_cast<int>(256 * colorInterval.clamp(pixelColor.z))) };

	out.put(static_cast<char>(r));
	out.put(static_cast<char>(g));
	out.put(static_cast<char>(b));
}