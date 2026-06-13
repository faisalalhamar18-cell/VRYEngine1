#pragma once
#include <string_view>

namespace Vry {
    class Vry_Windowing_RHI {
    public:
        virtual ~Vry_Windowing_RHI() = default;

        // دالات قياسية موحدة للمحرك بالكامل
        virtual bool initialize(int width, int height, std::string_view title) = 0;
        virtual void poll_events() = 0;
        virtual bool should_close() const = 0;
        virtual void shutdown() = 0;
    };
}