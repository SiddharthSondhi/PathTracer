#include "Metal.h"
#include "Random.h"

Metal::Metal(const glm::vec3& albedo, float fuzz) : 
	albedo{ albedo },
	fuzz{ 0.0f <= fuzz && fuzz < 1.0f ? fuzz : 1.0f } 
{}

bool Metal::scatter(const Ray& rayIn, const HitRecord& rec, glm::vec3& attenuation, Ray& rayScattered) const {
	glm::vec3 reflected{ glm::reflect(rayIn.getDirection(), rec.normal) + (fuzz * Random::getUnitVec3()) };
	rayScattered = Ray{ rec.point, reflected };
	attenuation = albedo;
	return true;
}