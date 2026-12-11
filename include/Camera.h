#pragma once

#include "Hittable.h"
#include <glm/glm.hpp>
#include <fstream>


class Camera {
public:
	Camera(float aspectRatio, int imageWidth);
	void render(const Hittable& world);

	float aspectRatio{ 16.0f / 9.0f };
	int imageWidth{ 1920 };

	// vertical FOV in degrees
	float vFOV{ 90 };

	// maximum number of recursive ray bounces
	int maxDepth{ 16 };
	int samplesPerPixel{ 1 };

	glm::vec3 position{ 0, 0, 0 };
	glm::vec3 lookAt{ 0, 0, -1 };

	// used to calculate the orthonormal basis vectors of the camera
	glm::vec3 vUp{ 0.0f, 1.0f, 0.0f };

	// distance from camera position at which objects are in focus
	float focusDistance{ 2.0f };

	// angle of apex of the cone formed by the defocus disk and the focus plane (0 means no blur) 
	float defocusAngle{ 0.0f };

private:
	int imageHeight; 
	
	// Viewport represents screen in 3D space, this will be divided up into pixels and rays will be sent 
	// through to find color of each pixel
	float viewportHeight;
	float viewportWidth;

	glm::vec3 defocusDiskU;       
	glm::vec3 defocusDiskV;       

	// camera's orthonormal basis vectors
	glm::vec3 u;
	glm::vec3 v;
	glm::vec3 w;

	glm::vec3 pixelDeltaU;
	glm::vec3 pixelDeltaV;
	glm::vec3 topLeftPixelLoc;

	std::ofstream outputFile;

	void initialize();

	glm::vec3 traceRay(const Ray& ray, const Hittable& world, int depth) const;

	// returns a ray originating from position to a randomly sampled point in unit square around 
	// pixel location i, j
	Ray getRaySample(int i, int j) const;

	// returns a random vector in [-.5,-.5] to (+.5,+.5) unit square.
	static glm::vec3 sampleSquare();

	// returns a random vector on the defocus disk
	glm::vec3 sampleDefocusDisk() const;
};