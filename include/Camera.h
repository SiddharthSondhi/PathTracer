#pragma once

#include "Hittable.h"
#include <glm/glm.hpp>
#include <fstream>


class Camera {
public:
	Camera(float aspectRatio, int imageWidth);
	void render(const Hittable& world);

private:
	float aspectRatio{ 16.0f / 9.0f };
	int imageWidth{ 1920 };
	int imageHeight; 

	// vertical FOV in degrees
	float vFOV{ 90 };

	// maximum number of recursive ray bounces
	int maxDepth{ 16 };
	
	// Viewport represents screen in 3D space, this will be divided up into pixels and rays will be sent 
	// through to find color of each pixel
	float viewportHeight;
	float viewportWidth;

	glm::vec3 cameraPosition{ -2, 2, 1 };
	glm::vec3 lookAt{ 0.0f, 0.0f, -1.0f };

	// used to calculate the orthonormal basis vectors of the camera
	glm::vec3 vUp{ 0.0f, 1.0f, 0.0f }; 

	// camera's orthonormal basis vectors
	glm::vec3 u;
	glm::vec3 v;
	glm::vec3 w;

	glm::vec3 pixelDeltaU;
	glm::vec3 pixelDeltaV;
	glm::vec3 topLeftPixelLoc;

	std::ofstream outputFile;

	int samplesPerPixel{ 128 };

	glm::vec3 rayColor(const Ray& ray, const Hittable& world, int depth) const;

	// returns a ray originating from cameraPosition to a randomly sampled point in unit square around 
	// pixel location i, j
	Ray getRaySample(int i, int j) const;

	// returns a random vector in [-.5,-.5] to (+.5,+.5) unit square.
	static glm::vec3 sampleSquare();

};