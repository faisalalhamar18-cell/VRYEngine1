#include "Vry_Log_Errors.hpp"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace Vry {

    void Vry_Log_Errors::log_output(LogLevel level, std::string_view tags, std::string_view message, const char* file, int line) {
        // 1. جلب الوقت الحالي للنظام وتنسيقه [HH:MM:SS]
        auto now = std::chrono::system_clock::now();
        auto time_t_zone = std::chrono::system_clock::to_time_t(now);
        auto local_time = std::localtime(&time_t_zone);

        // 2. تحديد الألوان ومسميات مستويات الـ Log
        const char* level_str = "UNKNOWN";
        const char* color_code = "\033[0m"; // اللون الافتراضي (الأبيض/الرمادي)

        switch (level) {
            case LogLevel::Trace:
                level_str = "[TRACE]";
                color_code = "\033[36m"; // سماوي (Cyan)
                break;
            case LogLevel::Info:
                level_str = "[INFO] ";
                color_code = "\033[32m"; // أخضر (Green)
                break;
            case LogLevel::Warning:
                level_str = "[WARN] ";
                color_code = "\033[33m"; // أصفر (Yellow)
                break;
            case LogLevel::Error:
                level_str = "[ERROR]";
                color_code = "\033[31m"; // أحمر (Red)
                break;
            case LogLevel::Fatal:
                level_str = "[FATAL]";
                color_code = "\033[1;31m"; // أحمر غامق عريض (Bold Red)
                break;
        }

        // 3. طباعة اللوق المنسق بالكامل للترمينال بلمحة سريعة
        std::cout << color_code 
                  << std::put_time(local_time, "[%H:%M:%S]") 
                  << " " << level_str 
                  << " [" << tags << "]: " 
                  << message;

        // إذا كان التحذير خطأ أو قاتل، نطبع تفاصيل الملف والسطر للمطور فوراً
        if (level >= LogLevel::Warning) {
            std::cout << " (File: " << file << ", Line: " << line << ")";
        }

        // إعادة تصفير اللون وإغلاق السطر
        std::cout << "\033[0m\n";
    }
}