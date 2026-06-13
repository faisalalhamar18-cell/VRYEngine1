#include <metal_stdlib>
using namespace metal;

struct VertexOut {
    float4 position [[position]];
    float4 color;
};

vertex VertexOut vertexMain(uint vertexID [[vertex_id]]) {
    // تعريف مصفوفة نقاط المثلث الملون مباشرة في الشيدر لأعلى أداء وبدون تعقيد بافرز حالياً
    float3 positions[3] = {
        float3( 0.0,  0.5, 0.0),
        float3(-0.5, -0.5, 0.0),
        float3( 0.5, -0.5, 0.0)
    };
    
    float4 colors[3] = {
        float4(1.0, 0.0, 0.0, 1.0), // أحمر
        float4(0.0, 1.0, 0.0, 1.0), // أخضر
        float4(0.0, 0.0, 1.0, 1.0)  // أزرق
    };

    VertexOut out;
    out.position = float4(positions[vertexID], 1.0);
    out.color = colors[vertexID];
    return out;
}

fragment float4 fragmentMain(VertexOut in [[stage_in]]) {
    return in.color; // إخراج اللون الممزوج للمثلث
}