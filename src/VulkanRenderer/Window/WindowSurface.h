#ifndef WINDOW_SURFACE_H
#define WINDOW_SURFACE_H

#include <iostream>
#include <map>

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include "../VulkanConfig.h"
#include "../SwapChain/SwapChain.h"
#include "../Helper/HelperMethods.h"

class WindowSurface {

public:
    GLFWwindow* window = nullptr;
    VkSurfaceKHR surface;

    inline static std::map<int, bool> keyboard;
    inline static glm::vec2 lastMousePos {WIDTH / 2.0f, HEIGHT / 2.0f};
    inline static glm::vec2 mouseMovement{};
    inline static bool firstMouse = true;

    WindowSurface();

    void createWindowAndSurface(const VkInstance &instance);

private:
    static void windowResizeCallback(GLFWwindow* window, int width, int height);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseCallback(GLFWwindow* window, double xPosIn, double yPosIn);

};


#endif