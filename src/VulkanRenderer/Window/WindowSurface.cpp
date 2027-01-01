#include "WindowSurface.h"

#include <iostream>

#include "../SwapChain/SwapChain.h"
#include "../Helper/HelperMethods.h"

WindowSurface::WindowSurface() : surface(nullptr) {
}

void WindowSurface::createWindowAndSurface(const VkInstance &instance) {
    // Don't create graphics API for the window (e.g. OpenGL), since the window will be used with a Vulkan surface.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(WIDTH, HEIGHT, WINDOW_TITLE, nullptr, nullptr);

    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        exit(-1);
    }

    glfwSetWindowSizeCallback(window, windowResizeCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, mouseCallback);

    HelperMethods::chk(glfwCreateWindowSurface(instance, window, nullptr, &surface));
}

void WindowSurface::windowResizeCallback(GLFWwindow *window, int width, int height) {
    SwapChain::updateSwapChain = true;
}

void WindowSurface::keyCallback(GLFWwindow* window, const int key, int scancode, const int action, int mods) {
    if (action == GLFW_PRESS) {
        // std::cout << "Key '" << glfwGetKeyName(key, scancode) << "' has been pressed!" << std::endl;
        keyboard[key] = true;
    } else if (action == GLFW_RELEASE) {
        // std::cout << "Key '" << glfwGetKeyName(key, scancode) << "' has been released!" << std::endl;
        keyboard[key] = false;
    }

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

void WindowSurface::mouseCallback(GLFWwindow* window, const double xPosIn, const double yPosIn) {
    const auto xPos = static_cast<float>(xPosIn);
    const auto yPos = static_cast<float>(yPosIn);

    if (firstMouse) {
        lastMousePos.x = xPos;
        lastMousePos.y = yPos;
        firstMouse = false;
    }

    const float xOffset = xPos - lastMousePos.x;
    const float yOffset = lastMousePos.y - yPos; // reversed since y-coordinates go from bottom to top

    lastMousePos = glm::vec2(xPos, yPos);

    mouseMovement = glm::vec2(xOffset, yOffset);
}
