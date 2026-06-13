#include "VRY_Graphics3d_Macos.h"
#include "Vry_Log_Errors.hpp"

#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

// هيكل نقل البيانات الموحد الممرر إلى الـ Shaders
struct Uniforms {
    Vry::Mat4 mvp;
    Vry::Vec4 color;
};

// مصفوفة الـ 36 نقطة الكاملة لبناء أوجه المكعب الستة في الفضاء ثلاثي الأبعاد
static const float cubeVertices[] = {
    -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
     0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f, -0.5f,  0.5f,
    -0.5f, -0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,
     0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
    -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,
     0.5f,  0.5f,  0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f,
     0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
    -0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,
     0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f,
    -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,
     0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f
};

namespace Vry {

    void VRY_Graphics3d_Macos::initialize(void* native_window) {
        if (!native_window) {
            VRY_CORE_FATAL("GRAPHICS", "NSWindow handle is null!");
            return;
        }

        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        m_device = (__bridge_retained void*)device;
        m_command_queue = (__bridge_retained void*)[device newCommandQueue];

        NSWindow* window = (__bridge NSWindow*)native_window;
        CAMetalLayer* layer = [CAMetalLayer layer];
        layer.device = device;
        layer.pixelFormat = MTLPixelFormatBGRA8Unorm;
        window.contentView.layer = layer;
        window.contentView.wantsLayer = YES;
        m_metal_layer = (__bridge_retained void*)layer;

        // حجز ذاكرة نقاط المكعب على كرت الشاشة لـ Apple Silicon
        id<MTLBuffer> vertexBuffer = [device newBufferWithBytes:cubeVertices
                                                         length:sizeof(cubeVertices)
                                                        options:MTLResourceStorageModeShared];
        m_vertex_buffer = (__bridge_retained void*)vertexBuffer;

        // كود الـ Metal Shading Language (MSL) المحدث للحسابات ثلاثية الأبعاد
        NSString* shaderSource = @""
            "#include <metal_stdlib>\n"
            "using namespace metal;\n"
            "struct VertexOut {\n"
            "    float4 position [[position]];\n"
            "    float4 color;\n"
            "};\n"
            "struct Uniforms {\n"
            "    float4x4 mvp;\n"
            "    float4 color;\n"
            "};\n"
            "vertex VertexOut vertexMain(uint vid [[vertex_id]], constant float3* pos [[buffer(0)]], constant Uniforms& uniforms [[buffer(1)]]) {\n"
            "    VertexOut out;\n"
            "    out.position = uniforms.mvp * float4(pos[vid], 1.0);\n"
            "    out.color = uniforms.color;\n"
            "    return out;\n"
            "}\n"
            "fragment float4 fragmentMain(VertexOut in [[stage_in]]) {\n"
            "    return in.color;\n"
            "}\n";

        NSError* error = nil;
        id<MTLLibrary> library = [device newLibraryWithSource:shaderSource options:nil error:&error];
        id<MTLFunction> vertFunc = [library newFunctionWithName:@"vertexMain"];
        id<MTLFunction> fragFunc = [library newFunctionWithName:@"fragmentMain"];

        MTLRenderPipelineDescriptor* desc = [[MTLRenderPipelineDescriptor alloc] init];
        desc.vertexFunction = vertFunc;
        desc.fragmentFunction = fragFunc;
        desc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;

        id<MTLRenderPipelineState> pipeline = [device newRenderPipelineStateWithDescriptor:desc error:&error];
        m_render_pipeline = (__bridge_retained void*)pipeline;
    }

    void VRY_Graphics3d_Macos::begin_frame() {
        CAMetalLayer* layer = (__bridge CAMetalLayer*)m_metal_layer;
        id<CAMetalDrawable> drawable = [layer nextDrawable];
        if (!drawable) return;
        m_current_drawable = (__bridge_retained void*)drawable;

        id<MTLCommandQueue> queue = (__bridge id<MTLCommandQueue>)m_command_queue;
        id<MTLCommandBuffer> cmdBuffer = [queue commandBuffer];
        m_current_command_buffer = (__bridge_retained void*)cmdBuffer;

        MTLRenderPassDescriptor* passDesc = [MTLRenderPassDescriptor renderPassDescriptor];
        passDesc.colorAttachments[0].texture = drawable.texture;
        passDesc.colorAttachments[0].loadAction = MTLLoadActionClear;
        passDesc.colorAttachments[0].clearColor = MTLClearColorMake(0.1f, 0.15f, 0.25f, 1.0f); // اللون الداكن
        passDesc.colorAttachments[0].storeAction = MTLStoreActionStore;

        id<MTLRenderCommandEncoder> encoder = [cmdBuffer renderCommandEncoderWithDescriptor:passDesc];
        [encoder setRenderPipelineState:(__bridge id<MTLRenderPipelineState>)m_render_pipeline];
        [encoder setVertexBuffer:(__bridge id<MTLBuffer>)m_vertex_buffer offset:0 atIndex:0];
        m_current_encoder = (__bridge_retained void*)encoder;
    }

    void VRY_Graphics3d_Macos::draw_cube(const Vry::Transform& transform, const Vec4& color) {
        if (!m_current_encoder) return;
        id<MTLRenderCommandEncoder> encoder = (__bridge id<MTLRenderCommandEncoder>)m_current_encoder;
        id<MTLDevice> device = (__bridge id<MTLDevice>)m_device;

        // ضرب مصفوفات العرض والمنظور في مصفوفة المجسم الحالية لإنشاء الـ MVP
Mat4 mvp = m_projection_matrix * m_view_matrix * transform.get_world_matrix();
        Uniforms uniforms;
        uniforms.mvp = mvp;
        uniforms.color = color;

        id<MTLBuffer> constantBuffer = [device newBufferWithBytes:&uniforms
                                                           length:sizeof(Uniforms)
                                                          options:MTLResourceStorageModeShared];

        [encoder setVertexBuffer:constantBuffer offset:0 atIndex:1];
        
        // إلغاء الـ Culling لرؤية المكعب بجميع أوجهه بوضوح
        [encoder setCullMode:MTLCullModeNone];
        
        // رندرة الـ 36 نقطة لبناء الأوجه الستة للمكعب ثلاثي الأبعاد
        [encoder drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:36];
    }

    void VRY_Graphics3d_Macos::end_frame() {
        if (!m_current_encoder) return;
        id<MTLRenderCommandEncoder> encoder = (__bridge_transfer id<MTLRenderCommandEncoder>)m_current_encoder;
        [encoder endEncoding];
        m_current_encoder = nullptr;

        id<MTLCommandBuffer> cmdBuffer = (__bridge_transfer id<MTLCommandBuffer>)m_current_command_buffer;
        id<CAMetalDrawable> drawable = (__bridge_transfer id<CAMetalDrawable>)m_current_drawable;

        [cmdBuffer presentDrawable:drawable];
        [cmdBuffer commit];
        
        m_current_command_buffer = nullptr;
        m_current_drawable = nullptr;
    }

    void VRY_Graphics3d_Macos::render_frame() {
        // فارغة لاعتمادنا على أسلوب begin -> draw -> end الديناميكي
    }

    void VRY_Graphics3d_Macos::shutdown() {
        // تفريغ وإطلاق سراح الكائنات المحجوزة من الـ Core Foundation للماك
        if (m_render_pipeline) { CFRelease(m_render_pipeline); m_render_pipeline = nullptr; }
        if (m_vertex_buffer) { CFRelease(m_vertex_buffer); m_vertex_buffer = nullptr; }
        if (m_metal_layer) { CFRelease(m_metal_layer); m_metal_layer = nullptr; }
        if (m_command_queue) { CFRelease(m_command_queue); m_command_queue = nullptr; }
        if (m_device) { CFRelease(m_device); m_device = nullptr; }
    }
}