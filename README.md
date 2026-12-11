# Flappy Bird

Flappy Bird prototype built with C++20, SDL2, and TinyGL.

SDL2 and TinyGL are Git submodules under `vendor/`. CMake applies the project's
TinyGL compatibility changes during configuration.

## Clone and build

```powershell
git clone --recurse-submodules <repository-url>
cd FlappyBird
cmake -S . -B build
cmake --build build --config Release
```

If you already cloned without submodules, initialize them with:

```powershell
git submodule update --init --recursive
```

The executable and game assets are placed in the build output directory.

During configuration, CMake applies the TinyGL compatibility fixes required by
this project directly to the submodule's working tree. The fixes are maintained
in this repository's `CMakeLists.txt`.

## Controls

- Space: flap
- Escape: quit

