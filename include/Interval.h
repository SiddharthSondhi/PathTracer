#pragma once

class Interval {
public:
	float min;
	float max;

	Interval();
	Interval(float min, float max);

	float size() const;
	bool contains(float x) const;
	bool surrounds(float x) const;
	float clamp(float x) const;


	static const Interval empty;
	static const Interval universe;
};