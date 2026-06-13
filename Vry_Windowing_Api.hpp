#pragma once
#include "Vry_Windowing.hpp"

namespace Vry::WindowSystem {

    class WindowAPI {
    private:
        static Vry_Windowing* s_GlobalWindow;

    public:
        static void Initialize() {
            if (!s_GlobalWindow) {
                s_GlobalWindow = new Vry_Windowing();
            }
        }

        static void Shutdown() {
            if (s_GlobalWindow) {
                s_GlobalWindow->destroy();
                delete s_GlobalWindow;
                s_GlobalWindow = nullptr;
            }
        }

        static Vry_Windowing* GetWindow() {
            return s_GlobalWindow;
        }
    };

    inline Vry_Windowing* WindowAPI::s_GlobalWindow = nullptr;
}