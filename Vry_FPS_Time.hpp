#pragma once
#include <chrono>
#include <cstdint>

namespace Vry {
    class Vry_FPS_Time {
    private:
        using Clock = std::chrono::high_resolution_clock;
        using TimePoint = std::chrono::time_point<Clock>;

        TimePoint m_start_time;       // وقت تشغيل المحرك
        TimePoint m_last_frame_time;  // وقت الإطار السابق

        double m_delta_time;          // الوقت المستغرق لمعالجة الإطار الحالي (بالثواني)
        double m_time_scale;          // مقياس الوقت (1.0 طبيعي، 0.5 بطيء، 0.0 توقف تام)
        
        uint32_t m_frame_count;       // عداد الإطارات الإجمالي
        uint32_t m_fps;               // عدد الإطارات الحالي في الثانية
        double m_fps_timer;           // مؤشر لحساب مرور ثانية واحدة

    public:
        Vry_FPS_Time();
        ~Vry_FPS_Time() = default;

        // تحديث الوقت في بداية كل إطار (Frame)
        void update();

        // جلب الـ Delta Time المعدل بالمقياس (يُستخدم لحركة الكائنات والفيزياء)
        float get_delta_time() const { return static_cast<float>(m_delta_time * m_time_scale); }

        // جلب الـ Delta Time الحقيقي (بدون تعديل، يُستخدم لواجهات المستخدم UI والقوائم)
        float get_unscaled_delta_time() const { return static_cast<float>(m_delta_time); }

        // التحكم في سرعة الوقت
        void set_time_scale(double scale) { m_time_scale = scale; }
        double get_time_scale() const { return m_time_scale; }

        // جلب الـ FPS الحالي وإجمالي الوقت المنقضي
        uint32_t get_fps() const { return m_fps; }
        double get_total_time() const;
    };
}