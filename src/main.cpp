#include "Camera.h"
#include "HittableList.h"
#include "Sphere.h"
#include "Metal.h"
#include "Lambertian.h"
#include "TransparentDielectric.h"


int main() {
	HittableList world;

	auto matGround{ std::make_shared<Lambertian>( glm::vec3{0.8f, 0.8f, 0.0f} ) };
	auto matCenter{ std::make_shared<Lambertian>(glm::vec3{0.1f, 0.2f, 0.5f}) };
	auto matLeft{ std::make_shared<Metal>(glm::vec3{0.8f, 0.8f, 0.8f} , 0.015f) };
	auto matRight{ std::make_shared<TransparentDielectric>(1.75f)};

	world.add(std::make_shared<Sphere>(glm::vec3{  0.0f, -100.5f, -1.0f }, 100.0f, matGround));
	world.add(std::make_shared<Sphere>(glm::vec3{  0.0f, 0.0f, -1.2f },    0.5, matCenter));
	world.add(std::make_shared<Sphere>(glm::vec3{ -1.0f, 0.0f, -1.2f },    0.5, matLeft));
	world.add(std::make_shared<Sphere>(glm::vec3{  1.0f, 0.0f, -1.2f },   0.5, matRight));

	Camera camera{ 16.0f / 9.0f , 2560 };
	camera.render(world);
}

