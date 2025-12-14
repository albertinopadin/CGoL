# HiDPI Support in CGoL

This document explains how HiDPI (High Dots Per Inch) display support works in the CGoL application and the implementation details for proper rendering on high-resolution displays.

## Background

### The Problem

On HiDPI displays (Retina displays, 4K monitors with scaling, etc.), there's a distinction between:

- **Window size (screen coordinates)**: The logical size of the window as reported by the OS
- **Framebuffer size (pixels)**: The actual number of pixels the window occupies

For example, on a display with 200% scaling:
- A 1000x1000 window (screen coordinates) = 2000x2000 framebuffer (pixels)

If an application renders using window coordinates instead of framebuffer coordinates, the content appears at 1/4 the expected size on a 2x scaled display.

### Platform Differences

| Platform | Behavior |
|----------|----------|
| **macOS (Retina)** | `glfwGetWindowSize()` returns logical size, `glfwGetFramebufferSize()` returns 2x pixels |
| **Linux (X11)** | Usually 1:1 ratio unless explicit scaling is configured |
| **Linux (Wayland)** | Native fractional scaling support, framebuffer may differ from window size |
| **Windows** | Requires manifest file for proper DPI awareness |

## GLFW HiDPI APIs

GLFW 3.3+ provides these functions for HiDPI support:

### glfwGetFramebufferSize()

```cpp
int fbWidth, fbHeight;
glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
```

Returns the actual pixel dimensions of the framebuffer. Use this for:
- `glViewport()` calls
- Texture/renderbuffer allocation
- Any size-dependent rendering calculations

### glfwGetWindowContentScale()

```cpp
float xscale, yscale;
glfwGetWindowContentScale(window, &xscale, &yscale);
```

Returns the content scale factor (e.g., 2.0 for 200% scaling). Use this for:
- Scaling UI element sizes
- Font size calculations
- Any logical-to-physical size conversions

### glfwSetFramebufferSizeCallback()

```cpp
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}
glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
```

Called when the framebuffer is resized, including:
- Window resize by user
- Window moved to a monitor with different DPI
- System DPI settings changed

### glfwSetWindowContentScaleCallback()

```cpp
void content_scale_callback(GLFWwindow* window, float xscale, float yscale) {
    // Reload fonts, update UI scaling, etc.
}
glfwSetWindowContentScaleCallback(window, content_scale_callback);
```

Called when the content scale changes (e.g., window moved to a different monitor).

### GLFW_SCALE_TO_MONITOR Window Hint

```cpp
glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);
```

When enabled, the window size specified in `glfwCreateWindow()` is automatically scaled based on the monitor's content scale.

## Implementation in CGoL

### Key Changes Made

1. **Framebuffer size queries**: The application queries `glfwGetFramebufferSize()` to get actual pixel dimensions for rendering.

2. **Viewport setup**: `glViewport()` is called with framebuffer dimensions before rendering.

3. **Framebuffer callback**: A callback is registered to handle framebuffer size changes dynamically.

4. **Grid updates**: The Grid class projection matrix is updated when the framebuffer size changes.

### Code Flow

```
Window Creation
       |
       v
Query Framebuffer Size (glfwGetFramebufferSize)
       |
       v
Initialize Grid with Framebuffer Dimensions
       |
       v
Register Framebuffer Size Callback
       |
       v
Render Loop:
  1. Query current framebuffer size
  2. Set glViewport with framebuffer dimensions
  3. Render grid (uses framebuffer-aware projection)
  4. Render ImGui (already HiDPI-aware)
```

### ImGui HiDPI Handling

The ImGui implementation (`imgui_impl_glfw_gl3.cpp`) already handles HiDPI correctly:

```cpp
// From imgui_impl_glfw_gl3.cpp
glfwGetWindowSize(g_Window, &w, &h);
glfwGetFramebufferSize(g_Window, &display_w, &display_h);
io.DisplaySize = ImVec2((float)w, (float)h);
io.DisplayFramebufferScale = ImVec2(
    w > 0 ? ((float)display_w / w) : 0,
    h > 0 ? ((float)display_h / h) : 0
);
```

This computes the scale factor and applies it to clip rectangles and rendering.

## Testing HiDPI Support

### Linux (X11)

Force a scale factor for testing:

```bash
# Set 2x scaling
export GDK_SCALE=2
./CGoL
```

### Linux (Wayland)

Use your desktop environment's display settings to configure scaling.

### macOS

HiDPI is automatic on Retina displays. To test on non-Retina:
- Use Quartz Debug to enable HiDPI modes
- Or test on a Retina Mac

### Windows

1. Right-click desktop → Display settings
2. Adjust "Scale and layout" percentage
3. Run the application

## Troubleshooting

### Window appears too small

- Verify `glViewport()` is using framebuffer dimensions, not window dimensions
- Check that the projection matrix uses framebuffer dimensions

### Window appears blurry (Windows)

- Ensure DPI awareness is set in the application manifest
- Check that the application isn't being scaled by Windows compatibility mode

### UI elements wrong size

- Use `glfwGetWindowContentScale()` to get the scale factor
- Scale UI element sizes by this factor

## References

- [GLFW Window Guide](https://www.glfw.org/docs/latest/window_guide.html)
- [GLFW Window Reference](https://www.glfw.org/docs/3.3/group__window.html)
- [ImGui HiDPI Discussion](https://github.com/ocornut/imgui/issues/5081)
- [GLFW HiDPI Platform Issues](https://github.com/glfw/glfw/issues/677)
