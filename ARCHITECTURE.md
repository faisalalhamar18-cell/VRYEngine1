# VRYENGINE - Software Architecture & Pipeline Specification

This document details the architectural decisions, memory layout, and rendering pipeline phases implemented in **VRYENGINE**.

## 1. Subsystem Isolation & Engine Core
The engine enforces a strict decoupled architecture to ensure memory boundaries between platform-specific code and core simulation tick loops:

* **Kernel Subsystem:** Manages hardware-agnostic high-resolution engine clocks, fundamental OS wrappers, and core memory allocations.
* **Windowing RHI:** Abstracted interface implemented via native macOS AppKit (`NSWindow`, `NSEvent`). It captures hardware inputs asynchronously without blocking the main render thread.
* **AAA Systems (Camera & Input Processing):** Translates physical keycodes and hardware mouse deltas into normalized modern game control algorithms (Unreal Engine flight mechanics).

## 2. Graphics Pipeline Architecture (Metal API)
The rendering hardware interface (RHI) interacts directly with Apple Silicon GPUs using a low-overhead command recording architecture:

```text
[Engine Tick] 
      │
      ▼
[Update Camera View & Perspective Matrices]
      │
      ▼
[Transform Matrix Multiplications (Column-Major SIMD Alignment)]
      │
      ▼
[MTLCommandBuffer Generation] ──► [MTLRenderCommandEncoder]
                                            │
                                            ▼
                                  [Vertex Shader (MSL)]
                                            │
                                            ▼
                                  [Fragment Shader (MSL)]
                                            │
                                            ▼
                                  [CAMetalDrawable Present]