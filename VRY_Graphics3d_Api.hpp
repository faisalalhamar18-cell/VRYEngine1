#pragma once
#include "VRY_Graphics3d.hpp"
#include "VRY_Graphics3d_Macos/VRY_Graphics3d_Macos.h" // تضمين كلاس الماك الفعلي

namespace Vry {
    namespace GraphicsSystem {
        class GraphicsAPI {
        private:
            inline static VRY_Graphics3d* s_GlobalGraphics = nullptr;
        public:
            static void Initialize(void* native_window) {
                if (!s_GlobalGraphics) {
                    // التعديل الجوهري: تخصيص كلاس الماك الفعلي الذي يمتلك التطبيق الكامل للدوال
                    s_GlobalGraphics = new VRY_Graphics3d_Macos();
                    s_GlobalGraphics->initialize(native_window);
                }
            }

            static VRY_Graphics3d* GetRenderer() {
                return s_GlobalGraphics;
            }

            static void Shutdown() {
                if (s_GlobalGraphics) {
                    s_GlobalGraphics->shutdown();
                    delete s_GlobalGraphics;
                    s_GlobalGraphics = nullptr;
                }
            }
        };
    }
}