#pragma once

#include "Material.h"

class TransparentDielectric : public Material {
public:
	TransparentDielectric(float refractionIndex);
	bool scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const override;

	static float getReflectance(float cosTheta, float refractionRatio);

private:
	float refractionIndex;
};