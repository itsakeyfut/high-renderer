#include "common.hlsli"

// 頂点バッファを使わず、SV_VertexID から三角形の頂点を作る

// クリップ空間の座標。Vulkan は Y が下向きなので、-0.5 が上の頂点になる
static const float2 POSITIONS[3] = {
    float2(0.0, -0.5),
    float2(-0.5, 0.5),
    float2(-0.5, 0.5),
};

static const float3 COLORS[3] = {
    float3(1.0, 0.0, 0.0),
    float3(0.0, 1.0, 0.0),
    float3(0.0, 0.0, 1.0),
};

TriangleVaryings main(uint vertexId: SV_VertexID)
{
    TriangleVaryings output;
    output.position = float4(POSITIONS[vertexId], 0.0, 1.0);
    output.color = COLORS[vertexId];
    return output;
}
