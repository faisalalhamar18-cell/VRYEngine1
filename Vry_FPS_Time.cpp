#include "Vry_FPS_Time.hpp"

namespace Vry {

    Vry_FPS_Time::Vry_FPS_Time() 
        : m_delta_time(0.0), m_time_scale(1.0), m_frame_count(0), m_fps(0), m_fps_timer(0.0) {
        
        m_start_time = Clock::now();
        m_last_frame_time = m_start_time;
    }

    void Vry_FPS_Time::update() {
        TimePoint current_time = Clock::now();
        
        // حساب الفارق الزمني بين الإطار الحالي والسابق بالنانوثانية لضمان دقة AAA
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(current_time - m_last_frame_time);
        m_last_frame_time = current_time;

        // تحويل الوقت إلى ثوانٍ (مثلاً: 0.01666 لـ 60 إطار في الثانية)
        m_delta_time = duration.count() * 1e-9;

        // حماية ضد القفزات المفاجئة في الوقت (Spikes) الناتجة عن تعليق اللعبة أو الـ Loading
        if (m_delta_time > 0.1) {
            m_delta_time = 0.1;
        }

        // حساب عدد الإطارات والـ FPS في كل ثانية تنقضي
        m_frame_count++;
        m_fps_timer += m_delta_time;
        
        if (m_fps_timer >= 1.0) {
            m_fps = m_frame_count;
            m_frame_count = 0;
            m_fps_timer -= 1.0;
        }
    }

    double Vry_FPS_Time::get_total_time() const {
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - m_start_time);
        return duration.count() * 1e-9;
    }
}