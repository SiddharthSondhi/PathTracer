#include "TransparentDielectric.h"
#include "Random.h"

TransparentDielectric::TransparentDielectric(float refractionIndex)
	: refractionIndex{ refractionIndex }
{}

 
bool TransparentDielectric::scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const {
	// no attenuation is needed for collorless, clear material
	attenuation = glm::vec3{ 1.0f };

	// refraction index of material of incoming ray / refraction index of material of outgoing ray
	// assuming outside material is air with refraction index of 1
	float refractionRatio{ rec.isFrontFacing ? 1.0f / refractionIndex : refractionIndex };

	// select normal direction based on what side of the surface the incoming ray is from
	glm::vec3 normal{ rec.isFrontFacing ? rec.normal : -rec.normal };

	// clamp to 1 bc taking square root later, technically this value shouldn't ever be more than 1 but just to be safe w/
	// floating point precision
	float cosTheta{ glm::min(glm::dot(-rayIn.getDirection(), normal), 1.0f)};
	float sinTheta{ glm::sqrt(1.0f - cosTheta * cosTheta) };
	
	glm::vec3 scatteredDir;
	// first term represents the case of total internal reflection. If this inequality is true, no real angle exists that can satisfy Snell's law, 
	// and the ray cannot be refracted and must be reflected. The second term gets the reflectance or percentage of rays that should be reflected. 
	// Instead of generating both a reflected and refract ray which would be O(2^n), randomly generate only one ray based on percentage. 
	// Over many samples this estimates the same result.
	if (refractionRatio * sinTheta > 1.0f || getReflectance(cosTheta, refractionRatio) > Random::getFloat())
		scatteredDir = glm::reflect(rayIn.getDirection(), normal);
	else
		scatteredDir = glm::refract(rayIn.getDirection(), normal, refractionRatio);

	rayScattered = Ray(rec.point, scatteredDir);
	return true;
}

// tells us for a certain angle between the incoming ray and the normal, what percentage of the rays should be reflected. The remaining should be 
// refracted. Uses the Fresnel-Shlick approximation (an approximation of the actual fresnel equations). Always produces a value between 0 and 1.
// Eg. a value of .25 means 25 percent of light should be reflected and 75 transmitted through the material
float TransparentDielectric::getReflectance(float cosTheta, float refractionRatio) {
	float r0{ (1 - refractionRatio) / (1 + refractionRatio) };
	r0 = r0 * r0;
	return r0 + (1 - r0) * glm::pow((1 - cosTheta), 5.0f);
}
