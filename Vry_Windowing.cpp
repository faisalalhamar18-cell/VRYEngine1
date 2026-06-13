#include "Vry_Windowing.hpp"

// تضمين الملفات الخاصة بالمنصات بذكاء
#if defined(__APPLE__)
    #include "Vry_Windowing_Macos/Vry_Windowing_Macos.h"
#elif defined(_WIN32)
    #include "Vry_Windowing_Windows/Vry_Windowing_Windows.hpp"
#else
    #include "Vry_Windowing_Linux/Vry_Windowing_Linux.hpp"
#endif

namespace Vry {

    Vry_Windowing::Vry_Windowing() {
        // المصنع الذكي (Factory Pattern): يحدد الكائن بناءً على البيئة الحالية
        #if defined(__APPLE__)
            m_platform_window = std::make_unique<Vry_Windowing_Macos>();
        #elif defined(_WIN32)
            m_platform_window = std::make_unique<Vry_Windowing_Windows>();
        #else
            m_platform_window = std::make_unique<Vry_Windowing_Linux>();
        #endif
    }

    bool Vry_Windowing::create_window(int width, int height, std::string_view title) {
        return m_platform_window->initialize(width, height, title);
    }

    void Vry_Windowing::update() {
        m_platform_window->poll_events();
    }

    bool Vry_Windowing::is_running() const {
        return !m_platform_window->should_close();
    }

    void Vry_Windowing::destroy() {
        m_platform_window->shutdown();
    }
}