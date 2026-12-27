#ifndef DESCRIPTOR_POOL_H
#define DESCRIPTOR_POOL_H

#include <vector>
#include <unordered_map>
#include <ranges>

#include <volk.h>

#include "../Shader/GraphicsShader.h"
#include "../Shader/ComputeShader.h"
#include "../Helper/HelperMethods.h"

class DescriptorPool {
public:
    VkDescriptorPool descriptorPool;

    void createDescriptorPool(const VkDevice &device, const std::unordered_map<GraphicsShader*, std::vector<GameObject*>> &shaderMap,
        const std::vector<ComputeShader*> &computeShaders);

    void cleanUp(const VkDevice &device);
};


#endif