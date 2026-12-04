#pragma once

#include "Material.h"

class Lambertian : public Material {
public:
	Lambertian(const glm::vec3& albedo);
	bool scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const override;

private:
	glm::vec3 albedo;

};