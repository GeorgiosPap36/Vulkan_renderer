#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <volk.h>

#include "vk_mem_alloc.h"

#include "../Helper/HelperMethods.h"

class Allocator {

public:
    VmaAllocator allocator;

    Allocator();

    void createVmaAllocator(const VkInstance &instance, const VkDevice &device, const VkPhysicalDevice &physicalDevice);

};


#endif