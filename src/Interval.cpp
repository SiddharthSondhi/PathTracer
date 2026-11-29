#include "Interval.h"
#include <limits>

const Interval Interval::empty{ 
	 std::numeric_limits<float>::infinity(), 
	-std::numeric_limits<float>::infinity() 
};

const Interval Interval::universe{ 
	-std::numeric_limits<float>::infinity(),
	 std::numeric_limits<float>::infinity() 
};


Interval::Interval() 
	: min { std::numeric_limits<float>::infinity() },
	  max { -std::numeric_limits<float>::infinity() }
{}

Interval::Interval(float min, float max) :
	min{ min },
	max{ max }
{}

float Interval::size() const{
	return max - min;
}

bool Interval::contains(float x) const {
	return min <= x && x <= max;
}

bool Interval::surrounds(float x) const {
	return min < x && x < max;
}

float Interval::clamp(float x) const {
	if (x < min) return min;
	if (x > max) return max;
	return x;
}

