#include "Vry_Kernel_Api.hpp"
#include "Vry_Windowing_Api.hpp"
#include "../VRY_Windowing/Vry_Windowing_Macos/Vry_Windowing_Macos.h" 
#include "VRY_Graphics3d_Api.hpp"
#include "VRY_AAA_System.hpp"

// استيراد دوال الماك لربط التركيز
#import <Cocoa/Cocoa.h>

int main() {
    // 1. تهيئة النواة والنافذة
    Vry::Kernel::KernelAPI::Initialize(1024 * 1024 * 60);
    
    Vry::Vry_Windowing_Macos window;
    window.initialize(1280, 720, "VRYENGINE AAA - 3D Cube World & Unreal Controls");

    // تفعيل النافذة لتستقبل الكيبورد والماوس فوراً داخل نظام الماك
    NSWindow* nswin = (__bridge NSWindow*)window.get_native_window();
    [nswin makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];

    Vry::GraphicsSystem::GraphicsAPI::Initialize(window.get_native_window());
    auto* renderer = Vry::GraphicsSystem::GraphicsAPI::GetRenderer();

    // 2. تهيئة الكاميرا والـ Perspective
    Vry::Subsystems::AAASystemAPI::Initialize();
    auto* main_camera = Vry::Subsystems::AAASystemAPI::GetCamera();
    main_camera->set_perspective(60.0f, 1280.0f / 720.0f, 0.1f, 1000.0f);

    VRY_CORE_INFO("ENGINE", "Unreal Movement Active! Click window to focus. Use WASD / Arrows to fly.");

    auto* clock = Vry::Kernel::KernelAPI::GetEngineClock();
    
    // 3. الـ Game Loop
    while (!window.should_close()) {
        clock->update();
        window.poll_events(); // جلب المدخلات المحدثة

        // تعيين DeltaTime ثابت للحركة
        float deltaTime = 0.016f; 

        // تحديث حركة الكاميرا
        main_camera->process_input(deltaTime);
        main_camera->update_view_matrix();

        // تمرير المصفوفات للرندرة
        renderer->set_vc_matrix(main_camera->get_view_matrix(), main_camera->get_projection_matrix());

        renderer->begin_frame();

        // أ) رسم الأرضية
        Vry::Transform floor_transform;
        floor_transform.position = Vry::Vec3(0.0f, -2.0f, -10.0f); // دفعها للخلف وللأسفل لتظهر أمام الكاميرا
        floor_transform.scale = Vry::Vec3(20.0f, 0.2f, 20.0f); 
        floor_transform.update_matrices(); 
        renderer->draw_cube(floor_transform, Vry::Vec4(0.3f, 0.3f, 0.3f, 1.0f));

        // ب) المكعب الأحمر الإرتكازي
        Vry::Transform cube1;
        cube1.position = Vry::Vec3(0.0f, 0.0f, -8.0f); // وضعه في منتصف الرؤية على بعد -8
        cube1.scale = Vry::Vec3(2.0f, 2.0f, 2.0f);
        cube1.update_matrices();
        renderer->draw_cube(cube1, Vry::Vec4(1.0f, 0.0f, 0.0f, 1.0f));

        // ج) المكعب الأخضر
        Vry::Transform cube2;
        cube2.position = Vry::Vec3(4.0f, 0.5f, -12.0f);
        cube2.scale = Vry::Vec3(1.5f, 1.5f, 1.5f);
        cube2.update_matrices();
        renderer->draw_cube(cube2, Vry::Vec4(0.0f, 1.0f, 0.5f, 1.0f));

        renderer->end_frame();
        
        Vry::Mouse::delta_x = 0.0f;
        Vry::Mouse::delta_y = 0.0f;
    }

    Vry::Subsystems::AAASystemAPI::Shutdown();
    Vry::GraphicsSystem::GraphicsAPI::Shutdown();
    window.shutdown();
    Vry::Kernel::KernelAPI::Shutdown();

    return 0;
}