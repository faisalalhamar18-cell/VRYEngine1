#pragma once
#include <cmath>

namespace Vry {

    struct alignas(16) Vec3 {
        float x, y, z;
        Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    };

    struct alignas(16) Vec4 {
        float x, y, z, w;
        Vec4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
        Vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
    };

    struct Mat4 {
        float m[4][4];

        Mat4();

        static Mat4 CreateIdentity();
        static Mat4 CreateTranslation(const Vec3& t);
        static Mat4 CreateScale(const Vec3& s);
        static Mat4 CreateRotationY(float radians);
        
        Mat4 operator*(const Mat4& o) const;
    };
}