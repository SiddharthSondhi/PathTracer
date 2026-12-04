#pragma once

#include "Ray.h"
#include "Interval.h"
#include <glm/glm.hpp>
#include <memory>

class Material;

struct HitRecord {
	glm::vec3 point; // point at which the intersection occured
	glm::vec3 normal; 
	std::shared_ptr<Material> mat;
	float t; // distance along ray which the intersection occured
	bool isFrontFacing; // is the intersection from the incoming ray on the front of the surface (same side as the normal) or the back
};


// An interface that represents anything "hittable" by a ray, could be a singular object or some
// data structure of objects
class Hittable {
public:
	virtual ~Hittable() = default;
	virtual bool hit(const Ray& r, Interval interval, HitRecord& rec) const = 0;

};