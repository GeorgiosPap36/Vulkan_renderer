#ifndef SHADER_INSTANCE_H
#define SHADER_INSTANCE_H

#include <iostream>
#include <array>

#include "slang/slang.h"
#include "slang/slang-com-ptr.h"

#include "ShaderStructs.h"
#include "../VulkanConfig.h"
#include "../Allocator/Allocator.h"


class SlangContext {

public:
    Slang::ComPtr<slang::IGlobalSession> slangGlobalSession;
    Slang::ComPtr<slang::ISession> slangSession;
    std::array<ShaderDataBuffer, MAX_FRAMES_IN_FLIGHT> shaderDataBuffers {};

    void createSlangSession();

    void createShaderBuffers(const VkDevice &device, const VmaAllocator &allocator, const size_t &shaderDataSize);
};


#endif