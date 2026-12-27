struct ComputeData {
    int numbers[7];
    int arrayLength;
};

struct PushConstants {
    int multipliedBy;
};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pushConstants;

[[vk::binding(1, 0)]]
RWStructuredBuffer<ComputeData> computeBuffer;

[shader("compute")]
[numthreads(64, 1, 1)]
void computeMain(uint3 dispatchThreadID : SV_DispatchThreadID) {
    uint idx = dispatchThreadID.x;
    if (idx >= uint(computeBuffer[0].arrayLength) || idx >= 7u)
    {
        return;
    }

    computeBuffer[0].numbers[idx] *= pushConstants.multipliedBy;
}