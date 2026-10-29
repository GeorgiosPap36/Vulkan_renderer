#ifndef DESCRIPTOR_POOL_H
#define DESCRIPTOR_POOL_H

#include <volk.h>

#include "../Helper/HelperMethods.h"

class DescriptorPool {
public:
    VkDescriptorPool descriptorPool;

    void createDescriptorPool(const VkDevice &device, uint32_t size);

    void cleanUp(const VkDevice &device);
};


#endif