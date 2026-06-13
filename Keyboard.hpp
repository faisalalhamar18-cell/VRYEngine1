#pragma once

namespace Vry {
    class Keyboard {
    private:
        // مصفوفة لتخزين حالة كل أزرار الكيبورد (ضغطة زر = true، ترك الزر = false)
        static inline bool m_keys[256] = { false };

    public:
        // الدالة التي تستخدمها النافذة لتسجيل الضغطات
        static void set_key_state(int key_code, bool state) {
            if (key_code >= 0 && key_code < 256) {
                m_keys[key_code] = state;
            }
        }

        // الدالة التي تحتاجها الكاميرا لقراءة حالة الزر (تمت إضافتها هنا لحل خطأ الكومبايلر)
        static bool get_key_state(int key_code) {
            if (key_code >= 0 && key_code < 256) {
                return m_keys[key_code];
            }
            return false;
        }
    };
}