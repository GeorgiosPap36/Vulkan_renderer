#include "HelperMethods.h"

#include <iostream>

void HelperMethods::chk(const VkResult result) {
    if (result != VK_SUCCESS) {
        std::cerr << "Vulkan call returned an error (" << result << ")" << std::endl;
        exit(result);
    }
}

void HelperMethods::chk(const uint32_t i) {
    if (i != GLFW_TRUE) {
        std::cerr << "GLFW call returned error" << std::endl;
        exit(i);
    }
}