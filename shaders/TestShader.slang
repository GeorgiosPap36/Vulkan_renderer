struct VSInput {
    float3 Pos;
    float3 Normal;
    float2 UV;
};

struct MVP {
    float4x4 view;
    float4x4 projection;
}

struct ShaderData {
    float4x4 model[3];
    float4 lightPos;
    uint32_t selected;
    uint32_t padding[3];
};

struct VSOutput {
    float4 Pos : SV_POSITION;
    float3 Normal;
    float2 UV;
    float3 Factor;
    float3 LightVec;
    float3 ViewVec;
    uint32_t InstanceIndex;
};

[[vk::binding(0, 0)]]
Sampler2D textures[3];

[[vk::binding(1, 0)]]
StructuredBuffer<ShaderData> shaderData;

[[vk::push_constant]]
MVP mvpMatrices;

[shader("vertex")]
VSOutput vertexMain(VSInput input, uint instanceIndex : SV_VulkanInstanceID) {
    VSOutput output;
    float4x4 modelMat = shaderData[0].model[instanceIndex];
    output.Normal = mul((float3x3)mul(mvpMatrices.view, modelMat), input.Normal);
    output.UV = input.UV;
    output.Pos = mul(mvpMatrices.projection, mul(mvpMatrices.view, mul(modelMat, float4(input.Pos.xyz, 1.0))));
    output.Factor = (shaderData[0].selected == instanceIndex ? 3.0f : 1.0f);
    output.InstanceIndex = instanceIndex;
    // Calculate view vectors required for lighting
    float4 fragPos = mul(mul(mvpMatrices.view, modelMat), float4(input.Pos.xyz, 1.0));
    output.LightVec = shaderData[0].lightPos.xyz - fragPos.xyz;
    output.ViewVec = -fragPos.xyz;
    return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) {
    // Phong lighting
    float3 N = normalize(input.Normal);
    float3 L = normalize(input.LightVec);
    float3 V = normalize(input.ViewVec);
    float3 R = reflect(-L, N);
    float3 diffuse = max(dot(N, L), 0.0025);
    float3 specular = pow(max(dot(R, V), 0.0), 16.0) * 0.75;
    // Sample from texture
    float3 color = textures[NonUniformResourceIndex(input.InstanceIndex)].Sample(input.UV).rgb * input.Factor;
    return float4(diffuse * color.rgb + specular, 1.0);
}