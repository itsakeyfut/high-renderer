#ifndef COMMON_HLSLI
#define COMMON_HLSLI

// 三角形の頂点シェーダーからピクセルシェーダーへ渡す値
struct TriangleVaryings
{
    float4 position : SV_Position;
    [[vk::location(0)]] float3 color : COLOR0;
};

#endif // COMMON_HLSLI
