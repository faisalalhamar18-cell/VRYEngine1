#pragma once

namespace Vry {
    class Mouse {
    public:
        static float x, y;
        static float delta_x, delta_y;
        static void update_position(float new_x, float new_y);
    };
}