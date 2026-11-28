#pragma once

#include "Hittable.h"


class Sphere : public Hittable {
public:
	Sphere(const glm::vec3 center, float radius);
	bool hit(const Ray& r, Interval interval, HitRecord& rec) const override;

private:
	glm::vec3 center;
	float radius;
};