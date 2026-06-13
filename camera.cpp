#include "camera.hpp"
#include "../../VRY_AAA_System/VRY_Hardware/Keyboard.hpp"
#include "../../VRY_AAA_System/VRY_Hardware/Mouse.hpp"
#include <cmath>

namespace Vry {

    Camera::Camera() {
        m_position = Vry::Vec3(0.0f, 2.0f, 5.0f); 
        m_forward = Vry::Vec3(0.0f, 0.0f, -1.0f);
        m_up = Vry::Vec3(0.0f, 1.0f, 0.0f);
        m_right = Vry::Vec3(1.0f, 0.0f, 0.0f);

        m_yaw = -90.0f; 
        m_pitch = 0.0f;
        m_speed = 10.0f;       // سرعة الطيران في العالم
        m_sensitivity = 0.15f; // حساسية الالتفات بالماوس

        m_view_matrix = Vry::Mat4::CreateIdentity();
        m_projection_matrix = Vry::Mat4::CreateIdentity();
        update_view_matrix();
    }

    void Camera::set_perspective(float fov_degrees, float aspect_ratio, float near_plane, float far_plane) {
        float radians = fov_degrees * (3.14159265f / 180.0f);
        float scale = 1.0f / std::tan(radians * 0.5f);
        
        m_projection_matrix = Vry::Mat4::CreateIdentity();
        m_projection_matrix.m[0][0] = scale / aspect_ratio;
        m_projection_matrix.m[1][1] = scale;
        m_projection_matrix.m[2][2] = -far_plane / (far_plane - near_plane);
        m_projection_matrix.m[2][3] = -1.0f;
        m_projection_matrix.m[3][2] = -(far_plane * near_plane) / (far_plane - near_plane);
        m_projection_matrix.m[3][3] = 0.0f;
    }

    void Camera::process_input(float delta_time) {
        // 1. التفات الكاميرا بالماوس (Unreal Style Camera Look)
        m_yaw += Vry::Mouse::delta_x * m_sensitivity;
        m_pitch -= Vry::Mouse::delta_y * m_sensitivity;

        // قفل الزاوية الرأسية لمنع انقلاب الشاشة عند النظر بالكامل للأعلى أو الأسفل
        if (m_pitch > 89.0f) m_pitch = 89.0f;
        if (m_pitch < -89.0f) m_pitch = -89.0f;

        float yaw_rad = m_yaw * (3.14159265f / 180.0f);
        float pitch_rad = m_pitch * (3.14159265f / 180.0f);

        m_forward.x = std::cos(yaw_rad) * std::cos(pitch_rad);
        m_forward.y = std::sin(pitch_rad);
        m_forward.z = std::sin(yaw_rad) * std::cos(pitch_rad);

        // إعادة حساب فيكتور اليمين عن طريق الـ Cross Product
        // مصفوفة مبسطة لفيكتور اليمين
        m_right.x = std::cos(yaw_rad + 1.57079f);
        m_right.z = std::sin(yaw_rad + 1.57079f);
        m_right.y = 0.0f;

        // 2. حركة الطيران بالكيبورد (WASD)
        float move_step = m_speed * delta_time;

        if (Vry::Keyboard::get_key_state(13) || Vry::Keyboard::get_key_state(126)) { // W أو سهم فوق
            m_position.x += m_forward.x * move_step;
            m_position.y += m_forward.y * move_step;
            m_position.z += m_forward.z * move_step;
        }
        if (Vry::Keyboard::get_key_state(1) || Vry::Keyboard::get_key_state(125)) { // S أو سهم تحت
            m_position.x -= m_forward.x * move_step;
            m_position.y -= m_forward.y * move_step;
            m_position.z -= m_forward.z * move_step;
        }
        if (Vry::Keyboard::get_key_state(0) || Vry::Keyboard::get_key_state(123)) { // A أو سهم يسار
            m_position.x -= m_right.x * move_step;
            m_position.z -= m_right.z * move_step;
        }
        if (Vry::Keyboard::get_key_state(2) || Vry::Keyboard::get_key_state(124)) { // D أو سهم يمين
            m_position.x += m_right.x * move_step;
            m_position.z += m_right.z * move_step;
        }
    }

    void Camera::update_view_matrix() {
        // بناء مصفوفة رؤية مستقرة تعتمد على الموقع الحالي والاتجاه
        m_view_matrix = Vry::Mat4::CreateIdentity();
        
        // إزاحة الفضاء بناءً على موقع الكاميرا العكسي
        m_view_matrix.m[0][3] = -m_position.x;
        m_view_matrix.m[1][3] = -m_position.y;
        m_view_matrix.m[2][3] = -m_position.z;
    }
}