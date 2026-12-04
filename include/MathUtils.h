#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/epsilon.hpp>


namespace MathUtils {
	inline bool nearZero(const glm::vec3& v) {
		return glm::all(glm::epsilonEqual(v, glm::vec3{ 0.0f }, 1e-8f));
	}

}