#pragma once

#include "Hittable.h"
#include <memory>


class Sphere : public Hittable {
public:
	Sphere(const glm::vec3 center, float radius, const std::shared_ptr<Material>& mat);
	bool hit(const Ray& r, Interval interval, HitRecord& rec) const override;

private:
	glm::vec3 center;
	float radius;
	std::shared_ptr<Material> mat;
};