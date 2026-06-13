#pragma once
#include <string_view>

namespace Vry {

    enum class LogLevel {
        Trace,
        Info,
        Warning,
        Error,
        Fatal
    };

    class Vry_Log_Errors {
    public:
        // الدالة الرئيسية لطباعة اللوق
        static void log_output(LogLevel level, std::string_view tags, std::string_view message, const char* file, int line);
    };
}

// تعريف Macros مريحة ومباشرة للاستخدام في المحرك بالكامل
#define VRY_CORE_TRACE(tags, msg)   Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Trace, tags, msg, __FILE__, __LINE__)
#define VRY_CORE_INFO(tags, msg)    Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Info, tags, msg, __FILE__, __LINE__)
#define VRY_CORE_WARN(tags, msg)    Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Warning, tags, msg, __FILE__, __LINE__)
#define VRY_CORE_ERROR(tags, msg)   Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Error, tags, msg, __FILE__, __LINE__)
#define VRY_CORE_FATAL(tags, msg)   Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Fatal, tags, msg, __FILE__, __LINE__)

// نظام الـ Assertion لـ AAA (يتم تفعيله في الـ Debug فقط لضمان الأداء الأقصى في الـ Release)
#ifdef NDEBUG
    #define VRY_ASSERT(condition, msg) (void)(condition)
#else
    #include <cassert>
    #include <iostream>
    #define VRY_ASSERT(condition, msg) \
        if (!(condition)) { \
            Vry::Vry_Log_Errors::log_output(Vry::LogLevel::Fatal, "ASSERTION FAILED", msg, __FILE__, __LINE__); \
            std::abort(); \
        }
#endif