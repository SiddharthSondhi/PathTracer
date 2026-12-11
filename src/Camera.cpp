#include "Camera.h"
#include "Color.h"
#include "Random.h"
#include "Material.h"
#include <iostream>

Camera::Camera(float aspectRatio, int imageWidth) :
	aspectRatio { aspectRatio },
	imageWidth { imageWidth },
	outputFile { "image.ppm", std::ios::binary }
{}

void Camera::initialize() {
	// For now outputting image using PPM Format: https://en.wikipedia.org/wiki/Netpbm

	// use aspect ratio to calculate imageHeight, since it represent # of pixels, it must be an integer >= 1.
	imageHeight = static_cast<int>(imageWidth / aspectRatio);
	imageHeight = imageHeight < 1 ? 1 : imageHeight;

	// use fov and focal length to figure out viewport hieght
	float theta{ glm::radians(vFOV) };
	float h{ glm::tan(theta / 2.0f) * focusDistance };
	viewportHeight = 2 * h;

	// use the actual image width and height rather than ideal aspect ratio
	viewportWidth = viewportHeight * static_cast<float>(imageWidth) / imageHeight;

	//calculate orthonormal basis vectors
	w = glm::normalize(position - lookAt);
	u = glm::normalize(glm::cross(vUp, w));
	v = glm::cross(w, u);

	//vectors across the horizontal and down the vertical viewport edges
	glm::vec3 viewportU{ viewportWidth * u };
	glm::vec3 viewportV{ viewportHeight * -v };

	//horizontal and vertical distance between pixels
	pixelDeltaU = viewportU * (1.0f / imageWidth);
	pixelDeltaV = viewportV * (1.0f / imageHeight);

	glm::vec3 viewportTopLeftCorner{ position - (focusDistance * w) - (viewportU * 0.5f) - (viewportV * 0.5f) };

	// pixel on top left
	topLeftPixelLoc = viewportTopLeftCorner + 0.5f * (pixelDeltaU + pixelDeltaV);

	//calculate camera defocus disk basis vectors
	float defocusRadius{ focusDistance * glm::tan(glm::radians(defocusAngle / 2)) };
	defocusDiskU = u * defocusRadius;
	defocusDiskV = v * defocusRadius;
}


void Camera::render(const Hittable& world) {
	initialize();

	outputFile << "P6\n" << imageWidth << " " << imageHeight << "\n255\n";

	// traverse through each pixel
	for (int j{ 0 }; j < imageHeight; j++) {
		std::cout << "\rScanlines remaining: " << imageHeight - j << "                 ";
		for (int i{ 0 }; i < imageWidth; i++) {
			
			// add pixel color for each sample
			glm::vec3 pixelColor{ 0.0f };
			for (int sample{ 0 }; sample < samplesPerPixel; sample++) {
				pixelColor +=  traceRay(getRaySample(i, j), world, maxDepth);
			}

			//average to get final pixel color
			pixelColor /= samplesPerPixel;
			writeColor(outputFile, pixelColor);
		}
	}

	std::cout << "\rDone.                          \n";
}

glm::vec3 Camera::traceRay(const Ray& ray, const Hittable& world, int depth) const {
	// if reached max depth
	if (depth <= 0)
		return glm::vec3{ 0.0f };

	HitRecord rec;

	// if the ray intersects with something in the world (hittable list)
	if (world.hit(ray, Interval{ 0.001f, std::numeric_limits<float>::infinity() }, rec)) {
		Ray scattered;
		glm::vec3 attenuation;

		// materials can either scatter (reflect the ray) or not (absorb the ray), so use an if to check.
		// For now however, both Lambertian and Metal always return true
		if (rec.mat->scatter(ray, rec, attenuation, scattered))

			// if a new ray is scattered, which is decided by the material of the current hit record
			// then calculate the color by sending another ray based on how the material scatters (picks direction for new ray)
			// attenuation scales the light so attenuation of (1, 1, 1) would mean the light passes unchanged and (0, 0, 0) means its fully absorbed, etc.
			return attenuation * traceRay(scattered, world, depth - 1);

		// if the material doesn't scatter another ray (if it absorbs the ray),then that means that the light ray that
		// we were tracing, didn't reach any light soruce, so we just return 0
		return glm::vec3{ 0.0f };
	}

	// if no hit, then color background by interpolating between 2 colors
	// range for a is [0.0 , 1.0] since r.direction is normalized
	float a{ 0.5f * (ray.getDirection().y + 1.0f) };

	// lerp between white and blue using a
	return (1.0f - a) * glm::vec3{ 1.0f } + a * glm::vec3{ 0.557f, 0.824f, 0.871f };
}


Ray Camera::getRaySample(int i, int j) const {
	// get a ray randomly originating from the surface of the defocus disk (depth of field)
	// to a randomley sampled square around pixel location i, j (multisampling / anti aliasing)

	glm::vec3 rayOrigin{ defocusAngle <= 0 ? position : sampleDefocusDisk() };
	glm::vec3 randomSquareSample{ sampleSquare() };
	glm::vec3 pixelSample{ topLeftPixelLoc + ((i + randomSquareSample.x) * pixelDeltaU) + ((j + randomSquareSample.y) * pixelDeltaV) };

	return Ray{ rayOrigin, pixelSample - rayOrigin };
}

glm::vec3 Camera::sampleSquare() {
	return glm::vec3{ Random::getFloat() - 0.5f, Random::getFloat() - 0.5f, 0.0f };
}

glm::vec3 Camera::sampleDefocusDisk() const {
	glm::vec3 p{ Random::getVec3InUnitDisk() };
	return position + p.x * defocusDiskU + p.y * defocusDiskV;
}
