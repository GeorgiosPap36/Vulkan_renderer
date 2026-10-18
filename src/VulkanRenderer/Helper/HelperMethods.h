#ifndef HELPER_METHODS_H
#define HELPER_METHODS_H

#include <iostream>

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

class HelperMethods {

public:
    static void chk(VkResult result);
    static void chk(uint32_t i);

};


#endif