#pragma once

// GLEW_STATIC is already defined in CMakeLists.txt for Windows builds
#ifndef GLEW_STATIC
    #define GLEW_STATIC
#endif
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "VertexArray.h"
#include "IndexBuffer.h"
#include "Shader.h"


#ifdef _MSC_VER
    // Windows: Use abort() to avoid debug CRT dependency
    #include <cstdlib>
    #define ASSERT(x) if (!(x)) std::abort();
#elif defined(__GNUC__) || defined(__clang__)
    // GCC/Clang: Use __builtin_trap()
    #define ASSERT(x) if (!(x)) __builtin_trap();
#else
    // Fallback: Use standard assert
    #include <cassert>
    #define ASSERT(x) assert(x)
#endif
#define GLCall(x) GLClearError();\
    x;\
    ASSERT(GLLogCall(#x, __FILE__, __LINE__))

void GLClearError();
bool GLLogCall(const char* function, const char* file, int line);

class Renderer
{
public:
    void Clear() const;
    void Draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader) const;
};