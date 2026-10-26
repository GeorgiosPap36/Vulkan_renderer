#ifndef WINDOW_SURFACE_H
#define WINDOW_SURFACE_H

#include <iostream>

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

#include "../VulkanConfig.h"
#include "../SwapChain/SwapChain.h"
#include "../Helper/HelperMethods.h"

class WindowSurface {

public:
    GLFWwindow* window = nullptr;
    VkSurfaceKHR surface;

    WindowSurface();

    void createWindowAndSurface(const VkInstance &instance);

private:
    static void windowResizeCallback(GLFWwindow* window, int width, int height);
};


#endif