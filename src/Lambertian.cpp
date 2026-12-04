#include "Lambertian.h"
#include "Random.h"
#include "MathUtils.h"

Lambertian::Lambertian(const glm::vec3& albedo) 
	: albedo {albedo}
{}

bool Lambertian::scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const {
	glm::vec3 scatterDir{ Random::getUnitVec3() + (rec.isFrontFacing ? rec.normal : -rec.normal) };

	// if the random vector is opposite or nearly opposite of normal, then the scatter direction can be near zero,
	// if this is the case, just use the normal as the direction
	if (MathUtils::nearZero(scatterDir)) {
		scatterDir = rec.isFrontFacing ? rec.normal : -rec.normal;
	}

	rayScattered = Ray{ rec.point, scatterDir };
	attenuation = albedo;
	return true;
}

