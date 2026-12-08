#include "VulkanRenderer/VulkanRenderer.h"

#include "Camera/TestCameraController.cpp"
#include "Scene/TestScene.cpp"

int main() {
    std::cout << "Starting application" << std::endl;

    auto camera = std::make_unique<TestCameraController>(glm::vec3(0.0f, 0.0f, -6.0f));
    auto scene = std::make_unique<TestScene>(*camera);

    VulkanRenderer vulkanRenderer(scene.get());

    return 0;
}