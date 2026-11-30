# Spatial Cinema Studio

Open-source production toolkit for 3D film workflows, video-editing integration and object-based spatial audio.

Spatial Cinema Studio uses a **hybrid architecture**: an independent C++20 audio engine, open interchange standards, and adapters for external production tools.

> **Dolby Atmos note:** Dolby Atmos and its renderer are proprietary. This project focuses on open spatial-audio workflows and interoperability; it does not replace licensed Dolby mastering software.

## Current status

Early scaffold. The repository currently contains a minimal C++20 core, a command-line executable, a first unit-test target and the initial architecture document. No spatial renderer or ADM implementation is claimed yet.

## Main components

- C++20 core and audio engine
- Spatial scene and speaker-layout model
- EBU ADM / ITU-R BS.2076 interchange
- Blender GUI add-on and shared headless Python runtime
- Planned Kdenlive / MLT integration
- Desktop project-management application

## Build

Requirements: CMake 3.24+, a C++20 compiler and Ninja (recommended).

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

## Repository layout

```text
include/scs/       Public C++ headers
src/               C++ implementation and application entry point
tests/             Automated tests
docs/              Architecture and design notes
integrations/      Blender and Kdenlive adapters (planned)
```

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the design direction.
