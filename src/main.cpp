#include "Camera.h"
#include "HittableList.h"
#include "Sphere.h"


int main() {
	HittableList world;

	world.add(std::make_shared<Sphere>(glm::vec3{ 0.0f, 0.0f, -1.0f }, 0.5f));
	world.add(std::make_shared<Sphere>(glm::vec3{ 0.0f, -100.5f, -1.0f }, 100.0f));

	Camera camera{ 16.0f / 9.0f , 1920 };
	camera.render(world);
}

