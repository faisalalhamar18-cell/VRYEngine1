#include "Mouse.hpp"
namespace Vry {
    float Mouse::x = 0.0f, Mouse::y = 0.0f;
    float Mouse::delta_x = 0.0f, Mouse::delta_y = 0.0f;
    void Mouse::update_position(float new_x, float new_y) {
        delta_x = new_x - x; delta_y = new_y - y;
        x = new_x; y = new_y;
    }
}