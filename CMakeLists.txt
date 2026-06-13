cmake_minimum_required(VERSION 3.20)
project(VryEngineExecutable LANGUAGES CXX)

add_executable(VryEngine Vryengine.mm) # تغيير الامتداد هنا إلى .mm

# ربط كل المجلدات الفرعية للمحرك
target_link_libraries(VryEngine PRIVATE 
    VRY_Kernel 
    VRY_Windowing 
    VRY_Graphics3d 
    VRY_AAA_System
)

# حل مشكلة العتاد: حقن الـ Frameworks الخاصة بأبل للـ Linker في نظام الماك
if(APPLE)
    target_link_libraries(VryEngine PRIVATE 
        "-framework Cocoa"
        "-framework Metal"
        "-framework QuartzCore"
        "-framework AppKit"
    )
endif()