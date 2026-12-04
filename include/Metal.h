#pragma once

#include "Material.h"

class Metal : public Material {
public:
	Metal(const glm::vec3& albedo, float fuzz);
	bool scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const override;
	
private:
	glm::vec3 albedo;
	float fuzz;
};