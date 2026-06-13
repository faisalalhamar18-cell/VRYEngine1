#pragma once
#include "../VRY_Graphics3d.hpp"

namespace Vry {
    class VRY_Graphics3d_Macos : public VRY_Graphics3d {
    private:
        void* m_device = nullptr;
        void* m_command_queue = nullptr;
        void* m_metal_layer = nullptr;
        void* m_vertex_buffer = nullptr;
        void* m_render_pipeline = nullptr;
        
        void* m_current_drawable = nullptr;
        void* m_current_command_buffer = nullptr;
        void* m_current_encoder = nullptr;

    public:
        VRY_Graphics3d_Macos() = default;
        ~VRY_Graphics3d_Macos() override = default;

        void initialize(void* native_window) override;
        void begin_frame() override;
        void end_frame() override;
        void render_frame() override;
        
        // التعديل هنا: إزالة الأقواس ووضع فاصلة منقوطة فقط
        void shutdown() override; 

        void draw_cube(const Vry::Transform& transform, const Vry::Vec4& color) override;
    };
}