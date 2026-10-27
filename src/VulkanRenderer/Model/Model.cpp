#define TINYOBJLOADER_IMPLEMENTATION
#include "Model.h"

#include <complex>

Model::Model() {

}

Model::Model(VmaAllocator &allocator, const char *objPath) {
    loadObj(allocator, objPath);
}

Model::Model(VkDevice &device, VmaAllocator &allocator, VkQueue &queue, VkCommandPool &commandPool, VkDescriptorSetLayout &descriptorSetLayoutTex,
    const char* objPath, std::vector<const char*> &texturesToLoad) {

    loadObj(allocator, objPath);
    for (const auto& path : texturesToLoad) {
        loadTextures(device, queue, allocator, commandPool, path);
    }

    createTextureDescriptors(device, descriptorSetLayoutTex);
}

Model::Model(VkDevice &device, VmaAllocator &allocator, VkQueue &queue, VkCommandPool &commandPool,
    VkDescriptorSetLayout &descriptorSetLayoutTex, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, glm::vec3 normal,
    std::vector<const char*> &texturesToLoad) {

    createTriangle(allocator, v1, v2, v3, normal);
    for (const auto& path : texturesToLoad) {
        loadTextures(device, queue, allocator, commandPool, path);
    }

    createTextureDescriptors(device, descriptorSetLayoutTex);
}

Model::Model(VkDevice &device, VmaAllocator &allocator, VkQueue &queue, VkCommandPool &commandPool,
    VkDescriptorSetLayout &descriptorSetLayoutTex, glm::vec3 v1, glm::vec3 v2, std::vector<const char*> &texturesToLoad) {

    createCube(allocator, v1, v2);
    for (const auto& path : texturesToLoad) {
        loadTextures(device, queue, allocator, commandPool, path);
    }

    createTextureDescriptors(device, descriptorSetLayoutTex);
}


void Model::loadObj(VmaAllocator allocator, const char* objPath) {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    HelperMethods::chk(tinyobj::LoadObj(&attrib, &shapes, &materials, nullptr, nullptr, objPath));

    for (auto& index : shapes[0].mesh.indices) {
        Vertex v {
            .pos = { attrib.vertices[index.vertex_index * 3], -attrib.vertices[index.vertex_index * 3 + 1], attrib.vertices[index.vertex_index * 3 + 2] },
            .normal = { attrib.normals[index.normal_index * 3], -attrib.normals[index.normal_index * 3 + 1], attrib.normals[index.normal_index * 3 + 2] },
            .uv = { attrib.texcoords[index.texcoord_index * 2], 1.0 - attrib.texcoords[index.texcoord_index * 2 + 1] }
        };
        vertices.push_back(v);
        indices.push_back(indices.size());
    }

    std::cout << "Loaded model from path: " << objPath << "\n Vertices: " << vertices.size() << ", Indices: " << indices.size() << std::endl;

    allocateMemory(allocator);
}

void Model::createTriangle(VmaAllocator allocator, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, glm::vec3 normal) {
    auto addVertex = [&](glm::vec3 pos, glm::vec2 uv) {
        Vertex v {
            .pos = pos,
            .normal = normal,
            .uv = uv
        };
        vertices.push_back(v);
        indices.push_back(indices.size());
    };

    addVertex(v1, glm::vec2(0.0f, 0.0f));
    addVertex(v2, glm::vec2(1.0f, 0.0f));
    addVertex(v3, glm::vec2(0.0f, 1.0f));

    std::cout << "Created triangle with vertices: " << glm::to_string(v1) << ", " << glm::to_string(v2) << ", " << glm::to_string(v3) << std::endl;

    allocateMemory(allocator);
}

void Model::createCube(VmaAllocator allocator, glm::vec3 v1, glm::vec3 v2) {

    glm::vec3 min = glm::min(v1, v2);
    glm::vec3 max = glm::max(v1, v2);

    float x0 = min.x, x1 = max.x;
    float y0 = min.y, y1 = max.y;
    float z0 = min.z, z1 = max.z;

    auto addVertex = [&](glm::vec3 pos, glm::vec3 normal, glm::vec2 uv) {
        Vertex v {
            .pos = pos,
            .normal = normal,
            .uv = uv
        };
        vertices.push_back(v);
        indices.push_back(indices.size());
    };

    // Front Face
    addVertex({x0, y0, z1}, {0, 0, 1}, {0, 0});
    addVertex({x1, y0, z1}, {0, 0, 1}, {1, 0});
    addVertex({x1, y1, z1}, {0, 0, 1}, {1, 1});
    addVertex({x0, y0, z1}, {0, 0, 1}, {0, 0});
    addVertex({x1, y1, z1}, {0, 0, 1}, {1, 1});
    addVertex({x0, y1, z1}, {0, 0, 1}, {0, 1});

    // Back Face
    addVertex({x1, y0, z0}, {0, 0, -1}, {0, 0});
    addVertex({x0, y0, z0}, {0, 0, -1}, {1, 0});
    addVertex({x0, y1, z0}, {0, 0, -1}, {1, 1});
    addVertex({x1, y0, z0}, {0, 0, -1}, {0, 0});
    addVertex({x0, y1, z0}, {0, 0, -1}, {1, 1});
    addVertex({x1, y1, z0}, {0, 0, -1}, {0, 1});

    // Left Face
    addVertex({x0, y0, z0}, {-1, 0, 0}, {0, 0});
    addVertex({x0, y0, z1}, {-1, 0, 0}, {1, 0});
    addVertex({x0, y1, z1}, {-1, 0, 0}, {1, 1});
    addVertex({x0, y0, z0}, {-1, 0, 0}, {0, 0});
    addVertex({x0, y1, z1}, {-1, 0, 0}, {1, 1});
    addVertex({x0, y1, z0}, {-1, 0, 0}, {0, 1});

    // Right Face
    addVertex({x1, y0, z1}, {1, 0, 0}, {0, 0});
    addVertex({x1, y0, z0}, {1, 0, 0}, {1, 0});
    addVertex({x1, y1, z0}, {1, 0, 0}, {1, 1});
    addVertex({x1, y0, z1}, {1, 0, 0}, {0, 0});
    addVertex({x1, y1, z0}, {1, 0, 0}, {1, 1});
    addVertex({x1, y1, z1}, {1, 0, 0}, {0, 1});

    // Bottom Face
    addVertex({x0, y0, z0}, {0, -1, 0}, {0, 0});
    addVertex({x1, y0, z0}, {0, -1, 0}, {1, 0});
    addVertex({x1, y0, z1}, {0, -1, 0}, {1, 1});
    addVertex({x0, y0, z0}, {0, -1, 0}, {0, 0});
    addVertex({x1, y0, z1}, {0, -1, 0}, {1, 1});
    addVertex({x0, y0, z1}, {0, -1, 0}, {0, 1});

    // Top Face
    addVertex({x0, y1, z1}, {0, 1, 0}, {0, 0});
    addVertex({x1, y1, z1}, {0, 1, 0}, {1, 0});
    addVertex({x1, y1, z0}, {0, 1, 0}, {1, 1});
    addVertex({x0, y1, z1}, {0, 1, 0}, {0, 0});
    addVertex({x1, y1, z0}, {0, 1, 0}, {1, 1});
    addVertex({x0, y1, z0}, {0, 1, 0}, {0, 1});

    std::cout << "Created cube from vertices: " << glm::to_string(v1) << ", " << glm::to_string(v2) << std::endl;

    allocateMemory(allocator);
}

void Model::allocateMemory(VmaAllocator allocator) {
    vBufferSize = sizeof(Vertex) * vertices.size();
    iBufferSize = sizeof(uint16_t) * indices.size();
    VkBufferCreateInfo bufferCI {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = vBufferSize + iBufferSize,
        .usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT
    };

    VmaAllocationCreateInfo vBufferAllocCI {
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_ALLOW_TRANSFER_INSTEAD_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };

    VmaAllocationInfo vBufferAllocInfo {};
    HelperMethods::chk(vmaCreateBuffer(allocator, &bufferCI, &vBufferAllocCI, &vBuffer, &vBufferAllocation, &vBufferAllocInfo));

    memcpy(vBufferAllocInfo.pMappedData, vertices.data(), vBufferSize);
    memcpy(static_cast<char*>(vBufferAllocInfo.pMappedData) + vBufferSize, indices.data(), iBufferSize);
}

void Model::loadTextures(VkDevice device, VkQueue queue, VmaAllocator allocator, VkCommandPool commandPool, const char* texturePath) {
    Texture texture;

    ktxTexture* ktxTexture{ nullptr };
    std::string filename = texturePath;
    ktxTexture_CreateFromNamedFile(filename.c_str(), KTX_TEXTURE_CREATE_LOAD_IMAGE_DATA_BIT, &ktxTexture);
    VkImageCreateInfo texImgCI{
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = ktxTexture_GetVkFormat(ktxTexture),
        .extent = {.width = ktxTexture->baseWidth, .height = ktxTexture->baseHeight, .depth = 1 },
        .mipLevels = ktxTexture->numLevels,
        .arrayLayers = 1,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };
    VmaAllocationCreateInfo texImageAllocCI{
        .usage = VMA_MEMORY_USAGE_AUTO
    };
    HelperMethods::chk(vmaCreateImage(allocator, &texImgCI, &texImageAllocCI, &texture.image, &texture.allocation, nullptr));
    VkImageViewCreateInfo texViewCI {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = texture.image,
        .viewType = VK_IMAGE_VIEW_TYPE_2D,
        .format = texImgCI.format,
        .subresourceRange = {.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = ktxTexture->numLevels, .layerCount = 1 }
    };
    HelperMethods::chk(vkCreateImageView(device, &texViewCI, nullptr, &texture.view));
    // Upload
    VkBuffer imgSrcBuffer{};
    VmaAllocation imgSrcAllocation{};
    VkBufferCreateInfo imgSrcBufferCI {
        .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
        .size = (uint32_t)ktxTexture->dataSize,
        .usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT
    };
    VmaAllocationCreateInfo imgSrcAllocCI{
        .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT,
        .usage = VMA_MEMORY_USAGE_AUTO
    };
    VmaAllocationInfo imgSrcAllocInfo{};
    HelperMethods::chk(vmaCreateBuffer(allocator, &imgSrcBufferCI, &imgSrcAllocCI, &imgSrcBuffer, &imgSrcAllocation, &imgSrcAllocInfo));
    memcpy(imgSrcAllocInfo.pMappedData, ktxTexture->pData, ktxTexture->dataSize);
    VkFenceCreateInfo fenceOneTimeCI{
        .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO
    };
    VkFence fenceOneTime{};
    HelperMethods::chk(vkCreateFence(device, &fenceOneTimeCI, nullptr, &fenceOneTime));
    VkCommandBuffer cbOneTime{};
    VkCommandBufferAllocateInfo cbOneTimeAI{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = commandPool,
        .commandBufferCount = 1
    };
    HelperMethods::chk(vkAllocateCommandBuffers(device, &cbOneTimeAI, &cbOneTime));
    VkCommandBufferBeginInfo cbOneTimeBI{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT
    };
    HelperMethods::chk(vkBeginCommandBuffer(cbOneTime, &cbOneTimeBI));
    VkImageMemoryBarrier2 barrierTexImage{
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_2_NONE,
        .srcAccessMask = VK_ACCESS_2_NONE,
        .dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .image = texture.image,
        .subresourceRange = { .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .levelCount = ktxTexture->numLevels, .layerCount = 1 }
    };
    VkDependencyInfo barrierTexInfo{ .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &barrierTexImage };
    vkCmdPipelineBarrier2(cbOneTime, &barrierTexInfo);
    std::vector<VkBufferImageCopy> copyRegions{};
    for (auto j = 0; j < ktxTexture->numLevels; j++) {
        ktx_size_t mipOffset{0};
        KTX_error_code ret = ktxTexture_GetImageOffset(ktxTexture, j, 0, 0, &mipOffset);
        copyRegions.push_back({
            .bufferOffset = mipOffset,
            .imageSubresource{.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT, .mipLevel = static_cast<uint32_t>(j), .layerCount = 1},
            .imageExtent{.width = ktxTexture->baseWidth >> j, .height = ktxTexture->baseHeight >> j, .depth = 1 },
        });
    }
    vkCmdCopyBufferToImage(cbOneTime, imgSrcBuffer, texture.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, static_cast<uint32_t>(copyRegions.size()), copyRegions.data());
    VkImageMemoryBarrier2 barrierTexRead{
        .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
        .srcStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT,
        .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
        .dstStageMask = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
        .dstAccessMask = VK_ACCESS_SHADER_READ_BIT,
        .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
        .newLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL,
        .image = texture.image,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .levelCount = ktxTexture->numLevels,
            .layerCount = 1
        }
    };
    barrierTexInfo.pImageMemoryBarriers = &barrierTexRead;
    vkCmdPipelineBarrier2(cbOneTime, &barrierTexInfo);
    HelperMethods::chk(vkEndCommandBuffer(cbOneTime));
    VkCommandBufferSubmitInfo cbOneTimeSubmitInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
        .commandBuffer = cbOneTime
    };
    VkSubmitInfo2 oneTimeSI{
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
        .commandBufferInfoCount = 1,
        .pCommandBufferInfos = &cbOneTimeSubmitInfo
    };
    HelperMethods::chk(vkQueueSubmit2(queue, 1, &oneTimeSI, fenceOneTime));
    HelperMethods::chk(vkWaitForFences(device, 1, &fenceOneTime, VK_TRUE, UINT64_MAX));
    vkDestroyFence(device, fenceOneTime, nullptr);
    vmaDestroyBuffer(allocator, imgSrcBuffer, imgSrcAllocation);
    // Sampler
    VkSamplerCreateInfo samplerCI{
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
        .anisotropyEnable = VK_TRUE,
        .maxAnisotropy = 8.0f,
        .maxLod = static_cast<float>(ktxTexture->numLevels),
    };
    HelperMethods::chk(vkCreateSampler(device, &samplerCI, nullptr, &texture.sampler));
    ktxTexture_Destroy(ktxTexture);
    textureDescriptors.push_back({
        .sampler = texture.sampler, .imageView = texture.view,
        .imageLayout = VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL
    });

    textures.push_back(texture);
}

void Model::createTextureDescriptors(const VkDevice &device, const VkDescriptorSetLayout &descriptorSetLayoutTex) {

    VkDescriptorPoolSize poolSize{
        .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = static_cast<uint32_t>(textures.size())
    };
    VkDescriptorPoolCreateInfo descPoolCI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .maxSets = 1,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize
    };
    HelperMethods::chk(vkCreateDescriptorPool(device, &descPoolCI, nullptr, &descriptorPool));
    uint32_t variableDescCount{ static_cast<uint32_t>(textures.size()) };
    VkDescriptorSetVariableDescriptorCountAllocateInfo variableDescCountAI{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_VARIABLE_DESCRIPTOR_COUNT_ALLOCATE_INFO_EXT,
        .descriptorSetCount = 1,
        .pDescriptorCounts = &variableDescCount
    };
    VkDescriptorSetAllocateInfo texDescSetAlloc{
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, .pNext = &variableDescCountAI,
        .descriptorPool = descriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &descriptorSetLayoutTex
    };
    HelperMethods::chk(vkAllocateDescriptorSets(device, &texDescSetAlloc, &descriptorSetTex));
    VkWriteDescriptorSet writeDescSet{
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = descriptorSetTex,
        .dstBinding = 0,
        .descriptorCount = static_cast<uint32_t>(textureDescriptors.size()),
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = textureDescriptors.data()
    };
    vkUpdateDescriptorSets(device, 1, &writeDescSet, 0, nullptr);
}

void Model::cleanUp(const VkDevice &device, const VmaAllocator& allocator) {

    for (const auto& texture : textures) {
        vmaDestroyImage(allocator, texture.image, texture.allocation);
        vkDestroyImageView(device, texture.view, nullptr);
        vkDestroySampler(device, texture.sampler, nullptr);
    }

    vmaDestroyBuffer(allocator, vBuffer, vBufferAllocation);
    vkDestroyDescriptorPool(device, descriptorPool, nullptr);
}
