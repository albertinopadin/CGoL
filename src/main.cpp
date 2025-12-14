#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>

#include "graphics/Renderer.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include "Grid.h"

// Forward declaration for framebuffer callback
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void setWindowHints()
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // Have to create VAO if running Core
    
    #ifdef __APPLE__
    std::cout << "Running in an Apple machine" << std::endl;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #else
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    #endif
}

void printOpenGLShaderVersion(GLFWwindow* window)
{
    unsigned int major = glfwGetWindowAttrib(window, GLFW_CONTEXT_VERSION_MAJOR);
    unsigned int minor = glfwGetWindowAttrib(window, GLFW_CONTEXT_VERSION_MINOR);
    std::cout << "OpenGL shader version: " << major << "." << minor << std::endl;
}

void printOpenGLVersion()
{
    std::cout << "OpenGL version: " << std::endl;
    std::cout << glGetString(GL_VERSION) << std::endl;
}

void initGlew()
{
    // Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
    glewExperimental = GL_TRUE;
    // Initialize GLEW to setup the OpenGL Function pointers
    glewInit();
}

uint64_t getCurrentTime()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

int main()
{
    std::cout << "Starting CGoL..." << std::endl;

    std::cout << "Initializing GLFW..." << std::endl;
    /* Initialize the library */
    if (!glfwInit()) {
        return -1;
    }

    std::cout << "Setting window hints..." << std::endl;
    setWindowHints();

    std::cout << "Creating GLFW window..." << std::endl;
    /* Create a windowed mode window and its OpenGL context */
    WindowSize windowSize { 1000, 1000 };
    GLFWwindow* window = glfwCreateWindow(windowSize.width, windowSize.height, "CGoL", NULL, NULL);

    if (!window)
    {
        std::cout << "GLFW window init failed, terminating!" << std::endl;
        glfwTerminate();
        return -1;
    }

    printOpenGLShaderVersion(window);

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);  // Make refresh rate same as monitor

    initGlew();

    printOpenGLVersion();

    // Query framebuffer size for HiDPI support
    // On HiDPI displays, framebuffer size may be larger than window size
    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    std::cout << "Window size: " << windowSize.width << "x" << windowSize.height << std::endl;
    std::cout << "Framebuffer size: " << framebufferWidth << "x" << framebufferHeight << std::endl;

    // Set initial viewport to framebuffer size
    GLCall(glViewport(0, 0, framebufferWidth, framebufferHeight));

    GLCall(glEnable(GL_BLEND));                                            // Enable blending
    GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));   // Setting blending function

    Renderer renderer;

    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    #ifdef __APPLE__
    ImGui_ImplOpenGL3_Init("#version 410");
    #else
    ImGui_ImplOpenGL3_Init("#version 400");
    #endif
    ImGui::StyleColorsDark();

    // HiDPI scaling for ImGui
    float xscale, yscale;
    glfwGetWindowContentScale(window, &xscale, &yscale);
    float dpiScale = xscale;  // Use x scale (usually same as y)
    std::cout << "DPI scale: " << dpiScale << std::endl;

    // Load a TrueType font at the scaled size for sharp text on HiDPI displays
    ImGuiIO& io = ImGui::GetIO();
    float baseFontSize = 16.0f;
    float scaledFontSize = baseFontSize * dpiScale;

    // Try to load DejaVu Sans, fall back to default font if not available
    ImFont* font = io.Fonts->AddFontFromFileTTF(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        scaledFontSize
    );
    if (font == nullptr) {
        std::cout << "Failed to load DejaVu Sans font, using default" << std::endl;
        io.Fonts->AddFontDefault();
        io.FontGlobalScale = dpiScale;  // Fall back to scaling default font
    } else {
        std::cout << "Loaded DejaVu Sans at " << scaledFontSize << "px" << std::endl;
    }

    // Scale ImGui style (widget sizes, padding, etc.)
    ImGui::GetStyle().ScaleAllSizes(dpiScale);

    unsigned int generation = 0;
    int gridSize = 500;
    // Use framebuffer size for Grid to ensure proper rendering on HiDPI displays
    WindowSize framebufferSize { framebufferWidth, framebufferHeight };
    Grid grid(gridSize, gridSize, framebufferSize);

    // Store grid pointer for framebuffer callback to access
    glfwSetWindowUserPointer(window, &grid);

    // Register framebuffer size callback for handling resize and DPI changes
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    uint64_t prevTime = getCurrentTime();

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */

        GLCall(glClearColor(0.0f, 0.0f, 0.0f, 1.0f));
        renderer.Clear();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Update and then render:
        if (grid.running) {
            uint64_t currTime = getCurrentTime();
            uint64_t updateInterval = grid.GetUpdateInterval();
            if (currTime - prevTime >= updateInterval) {
                generation = grid.Update();
                prevTime = currTime;
            }
        }

        grid.OnRender(renderer);
        grid.OnImGuiRender();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        /* Swap front and back buffers */
        GLCall(glfwSwapBuffers(window));

        /* Poll for and process events */
        GLCall(glfwPollEvents());
    }

    // delete Grid and Cells ???
    
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    GLCall(glfwTerminate());
    return 0;
}

// Callback for framebuffer size changes (window resize, DPI changes, monitor changes)
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // Update viewport to new framebuffer size
    glViewport(0, 0, width, height);

    // Update grid projection matrix
    Grid* grid = static_cast<Grid*>(glfwGetWindowUserPointer(window));
    if (grid) {
        WindowSize newSize { width, height };
        grid->UpdateWindowSize(newSize);
    }

    std::cout << "Framebuffer resized to: " << width << "x" << height << std::endl;
}