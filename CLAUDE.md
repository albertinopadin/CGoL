# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Conway's Game of Life implementation using C++20 and OpenGL for graphics rendering. Cross-platform support for Windows, macOS, Linux, and FreeBSD.

## Build Commands

```bash
# Setup (Ubuntu/Debian)
./ubuntu-setup.sh

# Build
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run
./bin/cgol
```

## Architecture

### Core Components

1. **Cell** (`src/Cell.h/cpp`): Individual cell logic with double-buffering for state management
2. **Grid** (`src/Grid.h/cpp`): Game board management, update logic, and rendering coordination
3. **Graphics Wrapper** (`src/graphics/`): Custom OpenGL abstractions for vertex/index buffers, shaders, and rendering

### Key Patterns

- **Double Buffering**: Cells maintain current/next state for proper Game of Life updates
- **Batch Rendering**: All cells rendered in single draw call for performance
- **RAII**: Smart pointers throughout for resource management

### Dependencies

- OpenGL/GLFW/GLEW for graphics
- ImGui for UI controls
- GLM for mathematics
- Platform-specific shader versions: Mac uses 4.1, others use 4.0

## Development Notes

- No existing test framework - consider adding tests for Cell/Grid logic
- No linting configuration - code follows general C++ conventions
- CMake handles all platform-specific configurations
- Shaders located in `resources/shaders/` with platform variants