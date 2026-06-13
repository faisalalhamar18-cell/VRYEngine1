#pragma once
#include "../../VRY_Kernel/Vry_AAA_Math.hpp"

namespace Vry {
    class Camera {
    private:
        Vry::Mat4 m_view_matrix;
        Vry::Mat4 m_projection_matrix;
        
        Vry::Vec3 m_position;
        Vry::Vec3 m_forward;
        Vry::Vec3 m_up;
        Vry::Vec3 m_right;

        float m_yaw;
        float m_pitch;
        float m_speed;
        float m_sensitivity;

    public:
        Camera();
        ~Camera() = default;

        void set_perspective(float fov_degrees, float aspect_ratio, float near_plane, float far_plane);
        void process_input(float delta_time);
        void update_view_matrix();

        // الدوال المطلوبة لحل أخطاء الـ Game Loop المتبقية
        Vry::Mat4 get_view_matrix() const { return m_view_matrix; }
        Vry::Mat4 get_projection_matrix() const { return m_projection_matrix; }
    };
}