# VRYENGINE AAA - Next-Gen Custom 3D Game Engine

![License: MIT](https://img.shields.io/badge/license-MIT-green)
![Platform: macOS | Apple Silicon](https://img.shields.io/badge/platform-macOS%20%7C%20Apple%20Silicon-blue)
![Graphics: Metal API](https://img.shields.io/badge/graphics-Metal%20API-orange)

**VRYENGINE** is a high-performance, proprietary 3D game engine built entirely from scratch in C++ and Objective-C++. It targets native Apple Silicon hardware utilizing Apple's low-level **Metal API** and **Cocoa windowing systems**. Designed with modern architecture in mind, the engine bypasses heavy third-party frameworks to maintain minimal overhead, data-oriented memory layouts, and direct hardware interaction.

*Note: The engine is currently under active development tailored exclusively for macOS, with architectural abstractions pre-built to support future cross-platform deployment on Windows and Linux.*

---

## 🛠️ Core File Architecture & Source Map

To facilitate ease of review during our current developmental phase, the core subsystems of VRYENGINE are mapped out below. Each component has been built from the ground up without relying on commercial middleware:

### 🚀 Entry Point
*   `vryengine.mm`: The primary initialization hub and runtime execution lifecycle of the engine.

###   Memory Management Subsystem (Custom Arenas)
*   `Vry_Liner_Memory.hpp` / `.cpp`: Custom linear arena allocator engineered for high-speed, sequential, frame-bound allocations with instant single-pointer resets.
*   `Vry_Pool_Memory.hpp` / `.cpp`: Fixed-size pool allocator designed for rapid, O(1) allocation and deallocation of recurrent engine object types to avoid runtime memory fragmentation.

### 📊 Engine Infrastructure & Utilities
*   `Vry_FPS_Time.hpp` / `.cpp`: Core delta time accumulation and high-resolution frame-rate tracking systems.
*   `Vry_Log_Errors.hpp` / `.cpp`: Internal engine logger and automated diagnostic system for low-level runtime error trapping.
*   `Vry_transform.hpp` / `.cpp`: 3D transformation systems handling local/world space hierarchical updates.
*   `Vry_AAA_Math.hpp` / `.cpp`: A custom-tailored, SIMD-aligned linear algebra library built specifically to meet the high-fidelity demands and column-major memory layouts of AAA graphics processing.

### 🖥️ Native OS & Graphics Subsystems
*   `Vry_Windowing_Macos.mm`: Native Cocoa integration abstraction layer handling macOS window lifecycles, screen bounds, and raw input event pooling.
*   `Vry_Graphics3d_Macos.mm`: Low-level backend renderer managing Metal command queues, render pipeline states (RPS), and native command buffer encoding.

### 🔮 Forward-Looking Architectures
*   Remaining files in the root directory comprise structural abstraction layers and custom MSL (Metal Shading Language) shaders designed to cleanly scale the renderer and engine modularity as features expand.
