# VRYENGINE AAA - Next-Gen Custom 3D Game Engine

![License](https://img.shields.io/badge/license-MIT-brightgreen)
![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Apple%20Silicon-blue)
![API](https://img.shields.io/badge/graphics-Metal%20API-orange)

**VRYENGINE** is a high-performance, proprietary 3D game engine built entirely from scratch in C++ and Objective-C++. It targets native Apple Silicon hardware utilizing Apple's low-level **Metal API** and Cocoa windowing systems. Designed with modern architecture in mind, the engine bypasses heavy third-party frameworks to maintain minimal overhead, data-oriented memory layouts, and direct hardware interaction.

---

## 🚀 Key Architectural Features

* **Low-Level Graphics Pipeline:** Native Metal API integration featuring custom MSL (Metal Shading Language) shaders for high-fidelity 3D rendering.
* **Custom Math Library (`Mat4` & `Vectors`):** A custom-tailored, SIMD-aligned linear algebra library built specifically to match Metal's `Column-Major` memory layout requirements.
* **Unreal-Style Viewport Controls:** Real-time flying camera implementation utilizing custom hardware hooks into macOS `NSEvent` handling for fluent mouse deltas and frame-independent keyboard polling.
* **Rigid Memory & Resource Isolation:** Dedicated Kernel and RHI (Render Hardware Interface) design patterns ensuring strict separation of platform layers, rendering logic, and core subsystem ticks.

---

## 🛠️ Project Structure

```text
VRYENGINE/
├── VRY_AAA_System/       # Core systems (Camera, Math, Hardware input states)
├── VRY_Graphics3d/       # Render Hardware Interface (RHI) & Metal backend
├── VRY_Windowing/        # Native Cocoa/AppKit window management
├── VRY_Mangement/        # Engine runtime, tick loops, and scene orchestration
└── build/                # Optimized CMake build pipeline