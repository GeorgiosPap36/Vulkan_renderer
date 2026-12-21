#ifndef COMPUTE_SHADER_H
#define COMPUTE_SHADER_H

#include "shader.h"
#include "../Pipeline/ComputePipeline.h"

class ComputeShader : public Shader {

public:
    ComputePipeline computePipeline;

    ComputeShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator) override;
};


#endif
