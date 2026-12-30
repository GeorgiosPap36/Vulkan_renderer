[[vk::binding(0, 0)]]
[format("rgba8")]
RWTexture2D<float4> swapImage;

[shader("compute")]
[numthreads(16, 16, 1)]
void computeMain(uint3 dispatchThreadID : SV_DispatchThreadID) {
    uint width, height;
    swapImage.GetDimensions(width, height);

    if (dispatchThreadID.x >= width || dispatchThreadID.y >= height) {
        return;
    }

    float4 color = swapImage[dispatchThreadID.xy];
    float3 invertedRGB = 1.0 - color.rgb;

    swapImage[dispatchThreadID.xy] = float4(invertedRGB, color.a);
}