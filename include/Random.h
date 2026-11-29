#pragma once

#include <chrono>
#include <random>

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

}
