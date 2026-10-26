#include "WindowSurface.h"

WindowSurface::WindowSurface() : surface(nullptr) {
}

void WindowSurface::createWindowAndSurface(const VkInstance &instance) {
    // Don't create graphics API for the window (e.g. OpenGL), since the window will be used with a Vulkan surface.
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    window = glfwCreateWindow(WIDTH, HEIGHT, WINDOW_TITLE, nullptr, nullptr);

    glfwSetWindowSizeCallback(window, windowResizeCallback);

    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        exit(-1);
    }

    HelperMethods::chk(glfwCreateWindowSurface(instance, window, nullptr, &surface));
}

void WindowSurface::windowResizeCallback(GLFWwindow *window, int width, int height) {
    SwapChain::updateSwapChain = true;
}
