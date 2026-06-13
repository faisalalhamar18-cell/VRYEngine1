#pragma once
#include "../VRY_Kernel/Vry_AAA_Math.hpp"
#include "../VRY_Kernel/Vry_transform.hpp" // السطر السحري الذي يحل المشكلة ويجعل الكومبايلر يرى كلاس Transform

namespace Vry {
    class VRY_Graphics3d {
    protected:
        Vry::Mat4 m_view_matrix;
        Vry::Mat4 m_projection_matrix;
    public:
        VRY_Graphics3d() = default;
        virtual ~VRY_Graphics3d() = default;

        virtual void initialize(void* native_window) = 0;
        virtual void begin_frame() = 0;
        virtual void end_frame() = 0;
        virtual void render_frame() = 0;
        virtual void shutdown() = 0;

        void set_vc_matrix(const Vry::Mat4& view, const Vry::Mat4& proj) {
            m_view_matrix = view;
            m_projection_matrix = proj;
        }

        // الآن سيتعرف الكومبايلر على Vry::Transform بنجاح كامل
        virtual void draw_cube(const Vry::Transform& transform, const Vry::Vec4& color) = 0;
    };
}