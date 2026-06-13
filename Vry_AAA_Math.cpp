#include "Vry_AAA_Math.hpp"
#include <cmath>
#include <cstring>

namespace Vry {

    Mat4::Mat4() {
        std::memset(m, 0, sizeof(m));
    }

    Mat4 Mat4::CreateIdentity() {
        Mat4 identity;
        identity.m[0][0] = 1.0f;
        identity.m[1][1] = 1.0f;
        identity.m[2][2] = 1.0f;
        identity.m[3][3] = 1.0f;
        return identity;
    }

    // التعديل: وضع الإزاحة في العمود الرابع لتناسب Metal (Column-Major)
    Mat4 Mat4::CreateTranslation(const Vec3& t) {
        Mat4 result = CreateIdentity();
        result.m[0][3] = t.x;
        result.m[1][3] = t.y;
        result.m[2][3] = t.z;
        return result;
    }

    Mat4 Mat4::CreateScale(const Vec3& s) {
        Mat4 result = CreateIdentity();
        result.m[0][0] = s.x;
        result.m[1][1] = s.y;
        result.m[2][2] = s.z;
        return result;
    }

    Mat4 Mat4::CreateRotationY(float radians) {
        Mat4 result = CreateIdentity();
        float c = std::cos(radians);
        float s = std::sin(radians);
        
        result.m[0][0] = c;
        result.m[0][2] = s;  // تعديل الإشارة للـ Column-Major
        result.m[2][0] = -s;
        result.m[2][2] = c;
        return result;
    }

    // التعديل الحاسم: دالة ضرب مصفوفات رياضية صحيحة ومتوافقة بنسبة 100%
    Mat4 Mat4::operator*(const Mat4& o) const {
        Mat4 result;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                result.m[i][j] = m[i][0] * o.m[0][j] +
                                 m[i][1] * o.m[1][j] +
                                 m[i][2] * o.m[2][j] +
                                 m[i][3] * o.m[3][j];
            }
        }
        return result;
    }
}