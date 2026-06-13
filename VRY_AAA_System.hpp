#pragma once
#include "camera.hpp"
#include "Keyboard.hpp"
#include "Mouse.hpp"

namespace Vry::Subsystems {
    class AAASystemAPI {
    private:
        static Camera* s_MainCamera;
    public:
        static void Initialize() {
            if (!s_MainCamera) {
                s_MainCamera = new Camera();
                s_MainCamera->set_perspective(45.0f, 1280.0f / 720.0f, 0.1f, 1000.0f);
            }
        }
        static void Shutdown() { delete s_MainCamera; s_MainCamera = nullptr; }
        static Camera* GetCamera() { return s_MainCamera; }
    };
    inline Camera* AAASystemAPI::s_MainCamera = nullptr;
}