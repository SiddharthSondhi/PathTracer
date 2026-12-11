#pragma once

#include <chrono>
#include <random>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/norm.hpp>

namespace Random{
	inline std::mt19937 generate(){
		std::random_device rd{};

		// Create seed_seq with clock and 7 random numbers from std::random_device
		std::seed_seq ss{
			static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()),
				rd(), rd(), rd(), rd(), rd(), rd(), rd() };

		return std::mt19937{ ss };
	}

	inline std::mt19937 mt{ generate() };

	//random int between [min, max] 
	inline int getInt(int min, int max){
		return std::uniform_int_distribution{ min, max }(mt);
	}

	//random float between [min, max)
	inline float getFloat(float min = 0.0f, float max = 1.0f) {
		return std::uniform_real_distribution<float>{ min, max }(mt);
	}


	// random vector of unit length (lies on the surface of the unit sphere).
	inline glm::vec3 getUnitVec3() {

		// to get a uniform distribution, keep generating vectors randomly until one lies inside or on the sphere, then normalize and 
		// return that, if instead I just normalize and return any random vector in unit cube, then there will be a bias near the corners, and the random
		// vectors will not have a uniform distribution
		while (true) {
			// generates a random vector in unit cube [-1, -1, -1] to [1, 1, 1]
			glm::vec3 v{ getFloat(-1.0f, 1.0f), getFloat(-1.0f, 1.0f) , getFloat(-1.0f, 1.0f) };
			float lenSqrd{ glm::length2(v) };

			// first check required to make sure extremely small numbers don't cause issues w/ floating point precision
			if (lenSqrd >= std::numeric_limits<float>::min() && lenSqrd <= 1.0f)
				return v / glm::sqrt(lenSqrd);
		}
	}

	// random vector of unit length on surface of hemisphere in direciton of the normal
	inline glm::vec3 getUnitVec3OnHemisphere(const glm::vec3& normal) {
		glm::vec3 unitVec3{ getUnitVec3() };
		return (glm::dot(unitVec3, normal) >= 0.0f) ? unitVec3 : -unitVec3;
	}

	// returns a random vector in unit circle on xy plane.
	inline glm::vec3 getVec3InUnitDisk(){
		while (true) {
			glm::vec3 v{ getFloat(-1.0f, 1.0f), getFloat(-1.0f, 1.0f), 0 };
			if (glm::length2(v) <= 1.0f)
				return v;
		}
	}

}
