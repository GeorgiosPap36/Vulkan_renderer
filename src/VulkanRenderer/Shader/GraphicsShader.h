#ifndef GRAPHICS_SHADER_H
#define GRAPHICS_SHADER_H

#include "Shader.h"

class GraphicsShader : public Shader {

public:
    GraphicsPipeline graphicsPipeline;

    GraphicsShader(const VkDevice &device, const Slang::ComPtr<slang::ISession> &slangSession, const char* shaderPath);

    void cleanUp(const VkDevice &device, const VmaAllocator &allocator) override;
};


#endif
