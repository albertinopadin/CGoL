# Building CGoL (Conway's Game of Life)

This document describes how to build CGoL from source.

## Prerequisites

### Linux (Ubuntu/Debian)

Install the required dependencies:

```bash
sudo apt install cmake libglu1-mesa-dev freeglut3-dev mesa-common-dev glew-utils libglew-dev libglfw3-dev libomp-dev
```

### macOS

Install dependencies via Homebrew:

```bash
brew install cmake glfw glew libomp
```

### FreeBSD

Install dependencies via pkg:

```bash
sudo pkg install cmake glfw glew
```

## Build Steps

### 1. Create the build directory

```bash
mkdir build
```

### 2. Configure the project with CMake

```bash
cmake -B build
```

This will detect your system and configure the appropriate paths for OpenGL, GLFW, and GLEW.

### 3. Build the project

For a Debug build:

```bash
cmake --build build --config Debug -j 4
```

For a Release build:

```bash
cmake --build build --config Release -j 4
```

The `-j 4` flag enables parallel compilation using 4 threads. Adjust this number based on your CPU cores.

## Quick Build (All-in-One)

You can run all steps together:

```bash
mkdir -p build && cmake -B build && cmake --build build --config Debug -j 4
```

## Troubleshooting

### "Error: could not load cache"

This error occurs when the build directory exists but CMake hasn't been configured yet. Run the configure step:

```bash
cmake -B build
```

### Permission denied on build directory

If the build directory was created with different permissions (e.g., by root), remove it and recreate:

```bash
rm -rf build
mkdir build
cmake -B build
```

### Missing OpenGL/GLFW/GLEW headers

On Ubuntu/Debian, you may need to copy headers manually if the development packages don't include them:

```bash
sudo mkdir -p /usr/include/GL
sudo cp -u dependencies/include/GL/glew.h /usr/include/GL/
sudo mkdir -p /usr/include/GLFW
sudo cp -u dependencies/include/GLFW/glfw3.h /usr/include/GLFW/
sudo cp -u dependencies/include/GLFW/glfw3native.h /usr/include/GLFW/
```

## Running the Application

After a successful build, run the executable from the build directory:

```bash
./build/CGoL
```

The application will open a window displaying Conway's Game of Life simulation with a 500x500 grid.

## Output

After a successful build, the executable `CGoL` will be located in the `build/` directory.

## Build Fixes Applied

### GCC Template Specialization Error

When building with GCC 13+, you may encounter errors like:

```
error: explicit specialization in non-namespace scope 'class VertexBufferLayout'
```

This occurs because C++ requires explicit template specializations to be defined at namespace scope, not inside a class. The fix involves moving the template specializations outside the class definition in `src/graphics/VertexBufferLayout.h`:

**Before (incorrect):**
```cpp
class VertexBufferLayout
{
    template<typename T>
    void Push(unsigned int count) { }

    template<>
    void Push<float>(unsigned int count) { /* ... */ }
};
```

**After (correct):**
```cpp
class VertexBufferLayout
{
    template<typename T>
    void Push(unsigned int count);
};

template<>
inline void VertexBufferLayout::Push<float>(unsigned int count)
{
    /* ... */
}
```

The `inline` keyword is required to prevent multiple definition errors when the header is included in multiple translation units.
