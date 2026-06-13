#include "Vry_transform.hpp"

namespace Vry {

    Transform::Transform() {
        position = Vec3(0.0f, 0.0f, 0.0f);
        rotation = Vec3(0.0f, 0.0f, 0.0f);
        scale = Vec3(1.0f, 1.0f, 1.0f);
        m_world_matrix = Mat4::CreateIdentity();
    }

    void Transform::update_matrices() {
        Mat4 mat_translate = Mat4::CreateTranslation(position);
        Mat4 mat_scale = Mat4::CreateScale(scale);
        Mat4 mat_rot_y = Mat4::CreateRotationY(rotation.y * 0.0174533f); // تحويل الزوايا لراديان

        // حساب مصفوفة التحول العالمية النهائية للمجسم ثلاثي الأبعاد
        m_world_matrix = mat_translate * mat_rot_y * mat_scale;
    }
}