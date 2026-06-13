#pragma once
#include "Vry_Windowing_RHI.hpp"
#include <memory>

namespace Vry {
    class Vry_Windowing {
    private:
        std::unique_ptr<Vry_Windowing_RHI> m_platform_window;

    public:
        Vry_Windowing();
        ~Vry_Windowing() = default;

        bool create_window(int width, int height, std::string_view title);
        void update();
        bool is_running() const;
        void destroy();
    };
}