#include "Camera.h"
#include "HittableList.h"
#include "Sphere.h"
#include "Metal.h"
#include "Lambertian.h"
#include "TransparentDielectric.h"
#include "Random.h"


int main() {
	HittableList world;
	Camera camera{ 16.0f / 9.0f , 1920 };

	// scene 1
	//auto matGround{ std::make_shared<Lambertian>( glm::vec3{0.8f, 0.8f, 0.0f} ) };
	//auto matCenter{ std::make_shared<Lambertian>(glm::vec3{0.1f, 0.2f, 0.5f}) };
	//auto matLeft{ std::make_shared<Metal>(glm::vec3{0.8f, 0.8f, 0.8f} , 0.015f) };
	//auto matRight{ std::make_shared<TransparentDielectric>(1.75f)};

	//world.add(std::make_shared<Sphere>(glm::vec3{  0.0f, -100.5f, -1.0f }, 100.0f, matGround));
	//world.add(std::make_shared<Sphere>(glm::vec3{  0.0f, 0.0f, -1.2f },    0.5, matCenter));
	//world.add(std::make_shared<Sphere>(glm::vec3{ -1.0f, 0.0f, -1.2f },    0.5, matLeft));
	//world.add(std::make_shared<Sphere>(glm::vec3{  1.0f, 0.0f, -1.2f },   0.5, matRight));

	//camera.position = glm::vec3{ -2, 2, 1 };
	//camera.defocusAngle = 4;
	//camera.focusDistance = 3.4;

	// scene 2
	auto matGround{ std::make_shared<Lambertian>(glm::vec3{ 0.5, 0.5, 0.5 }) };
	world.add(std::make_shared<Sphere>(glm::vec3{ 0, -1000, 0 }, 1000, matGround));

	for (int x{ -10 }; x < 10; x++) {
		for (int y{ -10 }; y < 10; y++) {
			glm::vec3 spherePos{ x + Random::getFloat(0, 0.9), 0.2, y + Random::getFloat(0, 0.9) };
			float chooseMat{ Random::getFloat() };

			if ((spherePos - glm::vec3(4, 0.2, 0)).length() > 0.9) {
				std::shared_ptr<Material> sphereMat;

				if (chooseMat < 0.6) {
					// diffuse
					glm::vec3 albedo{ Random::getFloat(), Random::getFloat(), Random::getFloat() };
					sphereMat = std::make_shared<Lambertian>(albedo);
					world.add(std::make_shared<Sphere>(spherePos, 0.2, sphereMat));
				}
				else if (chooseMat < 0.85) {
					// metal
					glm::vec3 albedo{ Random::getFloat(), Random::getFloat(), Random::getFloat() };
					float fuzz{Random::getFloat(0, 0.5) };
					sphereMat = std::make_shared<Metal>(albedo, fuzz);
					world.add(std::make_shared<Sphere>(spherePos, 0.2, sphereMat));
				}
				else {
					// glass
					float refractionIndex{ Random::getFloat(0.8, 1.5) };
					sphereMat = std::make_shared<TransparentDielectric>(refractionIndex);
					world.add(std::make_shared<Sphere>(spherePos, 0.2, sphereMat));
				}
			}
		}
	}
	
	auto mat1{ std::make_shared<TransparentDielectric>(1.5) };
	world.add(make_shared<Sphere>(glm::vec3{ 0, 1, 0 }, 1.0, mat1));

	auto mat2 = std::make_shared<Lambertian>(glm::vec3{ 0.4, 0.2, 0.1 });
	world.add(std::make_shared<Sphere>(glm::vec3{ -4, 1, 0 }, 1.0, mat2));

	auto mat3 = std::make_shared<Metal>(glm::vec3{ 0.7, 0.6, 0.5 }, 0.0);
	world.add(std::make_shared<Sphere>(glm::vec3{ 4, 1, 0 }, 1.0, mat3));

	camera.position = glm::vec3{ 11, 2, 5 };
	camera.lookAt = glm::vec3{ 0 };
	camera.defocusAngle = 0.6f;
	camera.focusDistance = 10.0f;
	camera.vFOV = 40;
	camera.samplesPerPixel = 128;


	camera.render(world);
}

