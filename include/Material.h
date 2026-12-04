#pragma once

#include "Hittable.h"

class Material{
public:
	virtual ~Material() = default;

	virtual bool scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const;
};