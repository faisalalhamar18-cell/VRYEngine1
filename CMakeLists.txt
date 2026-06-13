cmake_minimum_required(VERSION 3.20)
project(VRY_AAA_System LANGUAGES CXX)

add_library(VRY_AAA_System STATIC
    VRY_AAA_System.hpp
    VRY_Camera/camera.hpp
    VRY_Camera/camera.cpp
    VRY_Hardware/Keyboard.hpp
    VRY_Hardware/Keyboard.cpp
    VRY_Hardware/Mouse.hpp
    VRY_Hardware/Mouse.cpp
)

# ربط النواة والجرافيكس لأن الكاميرا تحتاج مصفوفات الـ Math
target_link_libraries(VRY_AAA_System PUBLIC VRY_Kernel VRY_Graphics3d)
target_include_directories(VRY_AAA_System PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/VRY_Camera
    ${CMAKE_CURRENT_SOURCE_DIR}/VRY_Hardware
)