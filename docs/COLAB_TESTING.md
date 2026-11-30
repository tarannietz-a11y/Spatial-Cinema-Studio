# Testing Spatial Cinema Studio in Google Colab

The Colab test builds the C++ project, runs its CTest suite and checks whether
Blender, Kdenlive, FFmpeg and the MLT `melt` executable are available.

## Run in a fresh Colab notebook

First clone the public repository:

```python
!git clone https://github.com/tarannietz-a11y/Spatial-Cinema-Studio.git
```

Then run the test script:

```bash
%%bash
cd Spatial-Cinema-Studio
bash tools/colab_test.sh
```

The script installs CMake, Ninja and g++ if they are missing. It uses two
parallel build jobs to keep memory usage modest.

## Interpreting the result

- A successful CMake build means the current C++ sources compile in the Colab
  Linux environment.
- Passing CTest tests means the registered automated tests passed.
- Missing Blender/Kdenlive/FFmpeg/MLT entries are reported separately. They do
  not fail the build or unit tests because these are optional external tools.
- Colab runtimes are temporary. Re-run the setup after starting a new runtime.

This is a Linux build check, not a test of Blender's GUI, Kdenlive's GUI,
Dolby Atmos rendering, GPU audio performance or real-time audio behavior.
