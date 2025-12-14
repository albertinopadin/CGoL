# Dependency Upgrade Guide

This document describes the process of upgrading the vendored libraries in the CGoL project.

## Upgrade Summary

| Library | Previous Version | New Version | Release Date |
|---------|------------------|-------------|--------------|
| ImGui | 1.60 | 1.91.6 | 2024 |
| GLM | 0.9.9.8 | 1.0.1 | 2024 |
| stb_image | 2.27 | 2.30 | 2024 |

## Download Sources

- **ImGui**: https://github.com/ocornut/imgui/releases
- **GLM**: https://github.com/g-truc/glm/releases
- **stb_image**: https://github.com/nothings/stb (single header file)

---

## 1. stb_image Upgrade (2.27 → 2.30)

### Steps
1. Download the latest `stb_image.h` from the stb repository:
   ```bash
   curl -sL https://raw.githubusercontent.com/nothings/stb/master/stb_image.h -o stb_image.h
   ```

2. Replace `src/vendor/stb_image/stb_image.h` with the downloaded file.

### Breaking Changes
None. The stb_image API is stable and backward compatible.

---

## 2. GLM Upgrade (0.9.9.8 → 1.0.1)

### Steps
1. Download GLM 1.0.1:
   ```bash
   curl -sL https://github.com/g-truc/glm/archive/refs/tags/1.0.1.tar.gz | tar xz
   ```

2. Replace the entire `src/vendor/glm/` directory with the `glm/` folder from the extracted archive.

### Breaking Changes
- GLM 1.0.1 is largely backward compatible with 0.9.9.x for common operations.
- The standard includes (`glm/glm.hpp`, `glm/gtc/matrix_transform.hpp`) remain the same.
- Starting from GLM 1.1, C++17 will be required. GLM 1.0.x supports older C++ standards.

### Files Changed
- All files in `src/vendor/glm/` were updated
- Some files were added (e.g., `glm.cppm` for C++20 modules, `gtx/pca.hpp`)
- Some files were removed (e.g., `gtc/reciprocal.inl`, `gtx/number_precision.inl`)

---

## 3. ImGui Upgrade (1.60 → 1.91.6)

This is the most significant upgrade due to major API changes in the backend system.

### Steps
1. Download ImGui 1.91.6:
   ```bash
   curl -sL https://github.com/ocornut/imgui/archive/refs/tags/v1.91.6.tar.gz | tar xz
   ```

2. Clear the old ImGui directory:
   ```bash
   rm -rf src/vendor/imgui/*
   ```

3. Copy the core ImGui files:
   ```bash
   cp imgui-1.91.6/imconfig.h \
      imgui-1.91.6/imgui.cpp \
      imgui-1.91.6/imgui_demo.cpp \
      imgui-1.91.6/imgui_draw.cpp \
      imgui-1.91.6/imgui.h \
      imgui-1.91.6/imgui_internal.h \
      imgui-1.91.6/imgui_tables.cpp \
      imgui-1.91.6/imgui_widgets.cpp \
      imgui-1.91.6/imstb_rectpack.h \
      imgui-1.91.6/imstb_textedit.h \
      imgui-1.91.6/imstb_truetype.h \
      src/vendor/imgui/
   ```

4. Copy the GLFW + OpenGL3 backend files:
   ```bash
   cp imgui-1.91.6/backends/imgui_impl_glfw.cpp \
      imgui-1.91.6/backends/imgui_impl_glfw.h \
      imgui-1.91.6/backends/imgui_impl_opengl3.cpp \
      imgui-1.91.6/backends/imgui_impl_opengl3.h \
      imgui-1.91.6/backends/imgui_impl_opengl3_loader.h \
      src/vendor/imgui/
   ```

### Breaking Changes

#### Backend Split
The most significant change is the backend architecture. The old combined backend file has been split:

| Old (1.60) | New (1.80+) |
|------------|-------------|
| `imgui_impl_glfw_gl3.h` | `imgui_impl_glfw.h` + `imgui_impl_opengl3.h` |
| `imgui_impl_glfw_gl3.cpp` | `imgui_impl_glfw.cpp` + `imgui_impl_opengl3.cpp` |

#### New Files
- `imgui_tables.cpp` - Table rendering (new feature)
- `imgui_widgets.cpp` - Widget rendering (split from imgui.cpp)
- `imgui_impl_opengl3_loader.h` - OpenGL function loader
- `imstb_*.h` - Renamed from `stb_*.h` to avoid conflicts

#### Code Changes Required

**Include statements** (`src/main.cpp`):
```cpp
// Old (1.60)
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw_gl3.h"

// New (1.91.6)
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
```

**Initialization**:
```cpp
// Old (1.60)
ImGui::CreateContext();
ImGui_ImplGlfwGL3_Init(window, true);
ImGui::StyleColorsDark();

// New (1.91.6)
ImGui::CreateContext();
ImGui_ImplGlfw_InitForOpenGL(window, true);
#ifdef __APPLE__
ImGui_ImplOpenGL3_Init("#version 410");
#else
ImGui_ImplOpenGL3_Init("#version 400");
#endif
ImGui::StyleColorsDark();
```

**New Frame**:
```cpp
// Old (1.60)
ImGui_ImplGlfwGL3_NewFrame();

// New (1.91.6)
ImGui_ImplOpenGL3_NewFrame();
ImGui_ImplGlfw_NewFrame();
ImGui::NewFrame();
```

**Render**:
```cpp
// Old (1.60)
ImGui::Render();
ImGui_ImplGlfwGL3_RenderDrawData(ImGui::GetDrawData());

// New (1.91.6)
ImGui::Render();
ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
```

**Shutdown**:
```cpp
// Old (1.60)
ImGui_ImplGlfwGL3_Shutdown();
ImGui::DestroyContext();

// New (1.91.6)
ImGui_ImplOpenGL3_Shutdown();
ImGui_ImplGlfw_Shutdown();
ImGui::DestroyContext();
```

---

## 4. HiDPI Display Support

After upgrading ImGui, additional changes were made to ensure the UI scales properly on HiDPI displays.

### Problem

On HiDPI displays (e.g., Retina, 4K monitors), the ImGui UI appears tiny because it renders at native resolution without scaling.

### Solution

Three changes were implemented:

#### 1. DPI Scale Detection

Use GLFW's content scale API to detect the display's DPI scaling factor:

```cpp
float xscale, yscale;
glfwGetWindowContentScale(window, &xscale, &yscale);
float dpiScale = xscale;  // Typically 2.0 on HiDPI displays
```

#### 2. TrueType Font Loading

Load a system TrueType font at the scaled size for sharp text (instead of scaling the default bitmap font):

```cpp
ImGuiIO& io = ImGui::GetIO();
float baseFontSize = 16.0f;
float scaledFontSize = baseFontSize * dpiScale;

ImFont* font = io.Fonts->AddFontFromFileTTF(
    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    scaledFontSize
);
if (font == nullptr) {
    // Fall back to scaled default font
    io.Fonts->AddFontDefault();
    io.FontGlobalScale = dpiScale;
}
```

#### 3. Style Scaling

Scale all ImGui widget sizes (buttons, padding, etc.):

```cpp
ImGui::GetStyle().ScaleAllSizes(dpiScale);
```

#### 4. Auto-sized Buttons

Remove hardcoded button sizes so they adapt to the scaled font:

```cpp
// Old (hardcoded sizes)
if (ImGui::Button("Play", ImVec2(50, 25))) { ... }

// New (auto-sized)
if (ImGui::Button("Play")) { ... }
```

### Files Changed

- `src/main.cpp` - Added DPI detection, font loading, and style scaling
- `src/Grid.cpp` - Changed buttons to use auto-sizing

### Platform Notes

- **Linux**: Uses DejaVu Sans from `/usr/share/fonts/truetype/dejavu/`
- **macOS**: Would need a different font path (e.g., `/System/Library/Fonts/`)
- **Windows**: Would need a different font path (e.g., `C:\Windows\Fonts\segoeui.ttf`)

---

## Build Verification

After upgrading, rebuild the project:

```bash
rm -rf cmake-build
mkdir cmake-build
cmake -B cmake-build
cmake --build cmake-build --config Debug -j 4
```

Run the application to verify everything works:

```bash
./cmake-build/CGoL
```

---

## CMakeLists.txt

No changes were required to `CMakeLists.txt`. The existing glob pattern picks up all `.cpp` files in the vendor directories:

```cmake
file(GLOB VENDOR_SOURCES "src/vendor/stb_image/*.cpp" "src/vendor/glm/*.cpp" "src/vendor/imgui/*.cpp")
```

---

## Troubleshooting

### ImGui: "undefined reference to ImGui_ImplGlfwGL3_*"
You're still using the old API. Update your includes and function calls as described above.

### GLM: Compilation errors with C++17 features
Make sure you're using GLM 1.0.x (not 1.1+) if you need C++14 compatibility.

### stb_image: Multiple definition errors
Ensure `STB_IMAGE_IMPLEMENTATION` is defined in exactly one `.cpp` file (typically `stb_image.cpp`).

---

## References

- [ImGui Releases](https://github.com/ocornut/imgui/releases)
- [ImGui CHANGELOG](https://github.com/ocornut/imgui/blob/master/docs/CHANGELOG.txt)
- [GLM Releases](https://github.com/g-truc/glm/releases)
- [stb Repository](https://github.com/nothings/stb)
