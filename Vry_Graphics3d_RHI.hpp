#pragma once

namespace Vry {
    class Vry_Graphics3d_RHI {
    public:
        virtual ~Vry_Graphics3d_RHI() = default;
        
        virtual bool init_graphics(void* window_handle) = 0;
        virtual void begin_frame() = 0;
        virtual void draw_triangle() = 0;
        virtual void end_frame() = 0;
        virtual void shutdown_graphics() = 0;
    };
}