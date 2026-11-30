# Blender integration

The Blender connector must work both as an optional GUI add-on and in background/headless mode.

## Planned layout

- `runtime/`: reusable scene inspection, coordinate conversion and export logic.
- `addon/`: thin Blender UI that calls the runtime.
- `scripts/`: command-line entry points for `blender --background`.
- `tests/`: tests for pure Python logic that can run outside Blender where possible.

## Headless contract

A headless entry point should:

1. Parse explicit input and output paths.
2. Read scene data through Blender's data API.
3. Use the evaluated dependency graph when evaluated animation data is needed.
4. Avoid UI-only APIs such as `bpy.context.screen`, windows and viewport operators.
5. Write deterministic, versioned output and return a non-zero process exit code on failure.

Example target invocation (the script will be added in a later implementation step):

```bash
blender --background scene.blend --python integrations/blender/scripts/export_audio.py
```

Blender ships its own Python runtime. Keep the first connector implementation dependent only on the Python standard library and `bpy`; external packages can be considered later.
