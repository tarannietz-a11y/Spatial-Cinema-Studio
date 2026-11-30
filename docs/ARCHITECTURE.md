# Architecture

## 1. Product boundary

Spatial Cinema Studio is an independent production toolkit. Its internal audio model must not depend on Dolby-specific metadata or proprietary SDKs.

The project targets open spatial-audio interchange, especially EBU ADM and ITU-R BS.2076. Dolby Atmos mastering remains a separate licensed workflow; this project does not implement or claim to replace the Dolby Atmos Renderer.

## 2. High-level components

- **Core model:** projects, stable object IDs, timeline/timebase, beds, audio objects, buses and metadata.
- **Audio engine:** realtime graph execution, routing, monitoring and rendering.
- **Spatial layer:** coordinate transforms, source trajectories, speaker layouts and panning.
- **Format layer:** ADM/BW64 parsing and writing, with explicit profile validation.
- **Blender integration:** shared Python runtime, thin GUI add-on and headless scripts.
- **Kdenlive integration:** exchange of timeline, render and media metadata.
- **Desktop application:** project management, editing and engine control.

## 3. Hybrid audio strategy

The engine is implemented independently in C++20. Open standards provide interchange and interoperability. Vendor-specific adapters are isolated at the edges rather than embedded in the core model.

Initial monitoring targets include stereo, 5.1, 7.1, 5.1.4 and 7.1.4. A speaker layout is a monitoring configuration; it is not, by itself, an immersive delivery format.

## 4. Realtime constraints

The audio callback must not perform dynamic allocation, blocking I/O, logging, or wait on blocking mutexes. File decoding, project loading and other non-realtime work belong on worker threads. Communication with the realtime engine should use bounded, predictable data transfer.

## 5. Blender: GUI and headless

Blender integration is divided into three layers:

- `integrations/blender/runtime/`: reusable scene-reading and export logic.
- `integrations/blender/addon/`: optional user-interface layer.
- `integrations/blender/scripts/`: command-line entry points for background mode.

Both GUI and headless workflows call the same runtime code. Core export logic must not depend on `bpy.context.screen`, windows, active viewports or UI operators. Prefer Blender's data API and evaluated dependency-graph data where evaluated animation is required.

Example invocation (once the exporter exists):

```bash
blender --background scene.blend --python integrations/blender/scripts/export_audio.py
```

## 6. Initial implementation sequence

1. Establish the C++20 build, core model and tests.
2. Define stable IDs, coordinate conventions and an explicit timebase.
3. Add audio-object and bed representations.
4. Implement a deterministic offline renderer before realtime device integration.
5. Add ADM import/export with conformance tests.
6. Build Blender runtime and headless exporter.
7. Add realtime audio I/O and desktop controls.
8. Integrate video-editing workflows.

## 7. Coordinate and time conventions

These conventions must be made explicit in the serialized project format before interchange is implemented. Do not silently assume Blender's axis convention matches the engine's convention. Conversion belongs in a tested adapter.

Timeline positions should use an integer or rational timebase rather than accumulating floating-point seconds. Object identity should remain stable when objects are renamed or moved.
