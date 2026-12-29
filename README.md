# Game-Engine

A C++ game engine built from scratch for Windows, with an OpenGL renderer that supports instancing and deferred lighting.

| | |
|---|---|
| **Period** | 2025.12 – Present |
| **Tech** | C++17, Win32, WGL, OpenGL 4.5, GLSL |
| **Result** | With one million cube instances in Release, frame time fell from 185 ms to about 45 ms (5.4 to about 22 FPS). |
| **Details** | [Portfolio page](https://winteradio.github.io/en/engine.html) |

![One million cube instances rendered with GPU transforms](https://winteradio.github.io/assets/gpu-computue-trs-1m-cubes-light.webp)

## Design

- **Workers** run World, Render, the rendering hardware interface (RHI), and Asset separately so loading assets can overlap with rendering. A task pool handles additional jobs.
- **Instance transforms** use a compute shader to build matrices from translation, rotation, and scale. This moves the work for each instance off the CPU.
- **Change tracking** skips hash operations when state has not changed. This and the compute shader account for the frame time reduction above.
- **Pass dependencies** use `SetDependency` on an `ECS::Graph` to run Transform, Shadow, Geometry, Lighting, then Debug. Both shadow and geometry draws use the computed transforms.
- **Deferred lighting** reads surface data from the geometry pass so directional, point, and spot lights can share it. The lighting pass uses the Phong model.
- **Directional shadows** snap the shadow projection to the texel grid to reduce shimmer. A slope-based depth bias reduces self-shadowing, and averaging nearby depth comparisons softens shadow edges.

## Modules

| Module | Role |
|---|---|
| [ECS](https://github.com/Winteradio/ECS-with-Scene-and-Node) | Stores world data and orders render passes. |
| [MemoryPool](https://github.com/Winteradio/MemoryPool) | Allocates world objects and provides reference-counted handles for render resources. |
| [Reflection](https://github.com/Winteradio/Reflection) | Provides runtime type information across the engine, for example to find Components and Nodes by type. |
| [Container](https://github.com/Winteradio/Container) | Provides dynamic arrays, hash maps, and hash sets. |
| [CMake](https://github.com/Winteradio/CMake) | Sets compiler options shared across projects. |

## Documents

- [Architecture](Docs/Design_Architecture.md) and [threading](Docs/Design_Threading.md)
- [World](Docs/Design_World.md) and [asset loading](Docs/Design_Asset.md)
- [Renderer](Docs/Design_Renderer.md) and [rendering hardware interface](Docs/Design_RHI.md)

## Build

Tested on Windows with MSVC in Release mode. Requires CMake 3.20 or later.

```powershell
git clone https://github.com/Winteradio/Game-Engine.git
cd Game-Engine
git submodule update --init
cmake -S . -B build
cmake --build build --config Release
cd build
./Release/GameEngine.exe
```

Do not use `--recursive`. The build only uses the submodules at the top level.

Run the executable from the `build` folder because it reads files from `../asset`.

## Limits

- The engine does not run garbage collection yet.
- The engine runs on Windows only. The default branch uses OpenGL. Vulkan support is in progress on [update/vulkan-rhi](https://github.com/Winteradio/Game-Engine/tree/update/vulkan-rhi).
- `CullingPass` does not yet discard invisible instances on the GPU.
- Only directional lights cast shadows. Cascaded shadow maps are not implemented.

## Related

[Log](https://github.com/Winteradio/Log) and the modules listed above are included as Git submodules.

## License

MIT
