#include "common.hlsli"

// 超転職を補間したものをそのまま出力する
float4 main(TriangleVaryings input) : SV_Target0
{
    return float4(input.color, 1.0);
}
