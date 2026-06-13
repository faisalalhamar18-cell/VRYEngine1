#pragma once

// تضمين كافة ملفات النواة هنا لكي لا يحتاج المحرك لتضمينها فراداً
#include "Vry_Linear_Memory.hpp"
#include "Vry_Pool_Memory.hpp"
#include "Vry_FPS_Time.hpp"
#include "Vry_Log_Errors.hpp"
#include "Vry_AAA_Math.hpp"
#include "Vry_transform.hpp"

namespace Vry::Kernel {

    class KernelAPI {
    private:
        static Vry_Linear_Memory* s_GlobalArena;
        static Vry_FPS_Time* s_EngineClock;

    public:
        static void Initialize(size_t arena_size) {
            // تهيئة نظام الـ Log أولاً لتوثيق كل شيء
            VRY_CORE_INFO("KERNEL", "VRYENGINE Core Systems Bootstrapping...");

            if (!s_GlobalArena) {
                s_GlobalArena = new Vry_Linear_Memory(arena_size);
                VRY_CORE_INFO("KERNEL", "Global Memory Arena Initialized.");
            }
            if (!s_EngineClock) {
                s_EngineClock = new Vry_FPS_Time();
                VRY_CORE_INFO("KERNEL", "High-Resolution Engine Clock Online.");
            }
        }

        static void Shutdown() {
            VRY_CORE_WARN("KERNEL", "VRYENGINE Core Subsystems shutting down...");
            
            delete s_GlobalArena;
            s_GlobalArena = nullptr;

            delete s_EngineClock;
            s_EngineClock = nullptr;
        }

        // بوابات الوصول للأنظمة المستمرة
        static Vry_Linear_Memory* GetMemoryArena() { return s_GlobalArena; }
        static Vry_FPS_Time* GetEngineClock() { return s_EngineClock; }
    };

    // تعريف المتغيرات الساكنة
    inline Vry_Linear_Memory* KernelAPI::s_GlobalArena = nullptr;
    inline Vry_FPS_Time* KernelAPI::s_EngineClock = nullptr;
}