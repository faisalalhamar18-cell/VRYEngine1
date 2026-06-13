#pragma once
#include "Vry_AAA_Math.hpp"

namespace Vry {
    class Transform {
    public:
        Vry::Vec3 position;
        Vry::Vec3 rotation;
        Vry::Vec3 scale;
        Vry::Mat4 m_world_matrix; // مصفوفة العالم التي كان يشتكي الكومبايلر من عدم وجودها

        Transform();
        ~Transform() = default;

        void update_matrices();
        Vry::Mat4 get_world_matrix() const { return m_world_matrix; }
    };
}