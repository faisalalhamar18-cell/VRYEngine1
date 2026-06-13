#pragma once
#include "Vry_Windowing_Api.hpp"
#include <string_view>

namespace Vry {
    class Vry_Windowing_Macos : public Vry_Windowing_RHI {
    private:
        bool m_should_close = false;
        void* m_native_window_handle = nullptr; // يحتفظ بمؤشر النافذة الفعلي للماك
    public:
        Vry_Windowing_Macos();
        ~Vry_Windowing_Macos();

        // التوقيع الثلاثي المتوافق مع الـ RHI المشترك للمحرك
        bool initialize(int width, int height, std::string_view title) override; 
        void poll_events() override;
        bool should_close() const override { return m_should_close; }
        void shutdown() override;
        
        // دالة جلب النافذة لتمريرها إلى سياق Metal
        void* get_native_window() const { return m_native_window_handle; }
    };
}