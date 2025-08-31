cmake_minimum_required(VERSION 3.23)
set(CMAKE_CXX_STANDARD 20)

project(CGoL VERSION 0.1.0)

find_package(OpenGL REQUIRED)
set(INCLUDE_DIRS ${OPENGL_INCLUDE_DIR})

message("CMAKE SYSTEM NAME = ${CMAKE_SYSTEM_NAME}")
if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    # Check /opt/homebrew/Cellar/glfw/ for correct version on macos
    set(GLFW_VERSION 3.4)
    set(GLEW_VERSION 2.2.0_1)
    set(GLFW_LIBRARIES_GLOB_PATH /opt/homebrew/Cellar/glfw/${GLFW_VERSION}/lib/*.dylib)
    file(GLOB GLFW_LIBRARIES ${GLFW_LIBRARIES_GLOB_PATH})
    file(GLOB GLEW_LIBRARIES "/opt/homebrew/Cellar/glew/${GLEW_VERSION}/lib/*.dylib")

    set(GLFW_INCLUDE_DIR /opt/homebrew/Cellar/glfw/${GLFW_VERSION}/include)
    set(GLFW_LIB_DIR /opt/homebrew/Cellar/glfw/${GLFW_VERSION}/lib)

    set(GLEW_INCLUDE_DIR /opt/homebrew/Cellar/glew/${GLEW_VERSION}/include)
    set(GLEW_LIB_DIR /opt/homebrew/Cellar/glew/${GLEW_VERSION}/lib)
endif ()

if (${CMAKE_SYSTEM_NAME} MATCHES "Linux")
    set(GLFW_LIBRARIES_GLOB_PATH "/usr/lib/aarch64-linux-gnu/libglfw*")
    file(GLOB GLFW_LIBRARIES ${GLFW_LIBRARIES_GLOB_PATH})
    file(GLOB GLEW_LIBRARIES "/usr/lib/aarch64-linux-gnu/libGLEW*")

    set(GLFW_INCLUDE_DIR "/usr/include/GLFW")
    set(GLFW_LIB_DIR "/usr/lib/aarch64-linux-gnu")

    set(GLEW_INCLUDE_DIR "/usr/include/GL")
    set(GLEW_LIB_DIR "/usr/lib/aarch64-linux-gnu")
endif ()

if (${CMAKE_SYSTEM_NAME} MATCHES "FreeBSD")
    set(GLFW_LIBRARIES_GLOB_PATH "/usr/local/lib/libglfw*")
    file(GLOB GLFW_LIBRARIES ${GLFW_LIBRARIES_GLOB_PATH})
    file(GLOB GLEW_LIBRARIES "/usr/local/lib/libGLEW*")

    set(GLFW_INCLUDE_DIR "/usr/local/include/GLFW")
    set(GLFW_LIB_DIR "/usr/local/lib")

    set(GLEW_INCLUDE_DIR "/usr/local/include/GL")
    set(GLEW_LIB_DIR "/usr/local/lib")
endif ()

if (${CMAKE_SYSTEM_NAME} MATCHES "Windows")
    # set(GLFW_LIBRARIES_GLOB_PATH "C:\\Users\\alber\\OpenGL\\glfw\\lib-mingw-w64\\libglfw*")
    # file(GLOB GLFW_LIBRARIES ${GLFW_LIBRARIES_GLOB_PATH})
    # file(GLOB GLEW_LIBRARIES "C:\\Users\\alber\\OpenGL\\glew\\bin\\Release\\x64\\glew32.dll")
    # file(GLOB GLEW_LIBRARIES "C:\\Users\\alber\\OpenGL\\glew\\lib\\Release\\x64\\glew32.lib")

    # Use DLL runtime for both Debug and Release to match GLEW static library
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")

    add_definitions(-DGLEW_STATIC)

    set(GLFW_INCLUDE_DIR "C:\\Users\\alber\\OpenGL\\glfw\\include")
    set(GLFW_LIB_DIR "C:\\Users\\alber\\OpenGL\\glfw\\lib-vc2022")

    set(GLEW_INCLUDE_DIR "C:\\Users\\alber\\OpenGL\\glew\\include")
    set(GLEW_LIB_DIR "C:\\Users\\alber\\OpenGL\\glew\\lib\\Release\\x64")

    set(GLFW_LIBRARIES "C:\\Users\\alber\\OpenGL\\glfw\\lib-vc2022\\glfw3.lib")
    # set(GLEW_LIBRARIES "C:\\Users\\alber\\OpenGL\\glew\\lib\\Release\\x64\\glew32.lib" "C:\\Users\\alber\\OpenGL\\glew\\lib\\Release\\x64\\glew32s.lib")
    set(GLEW_LIBRARIES "C:\\Users\\alber\\OpenGL\\glew\\lib\\Release\\x64\\glew32s.lib")

    # Remove all /NODEFAULTLIB flags - let CMake handle runtime library linking
    # set(CMAKE_EXE_LINKER_FLAGS_DEBUG "${CMAKE_EXE_LINKER_FLAGS_DEBUG} /NODEFAULTLIB:LIBCMT /NODEFAULTLIB:MSVCRT /NODEFAULTLIB:LIBCMTD")
    # set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /NODEFAULTLIB:LIBCMTD /NODEFAULTLIB:MSVCRTD")
    
endif ()

set(LIBRARIES ${OPENGL_LIBRARIES} ${GLFW_LIBRARIES} ${GLEW_LIBRARIES})

if (${CMAKE_SYSTEM_NAME} MATCHES "Windows")
    list(APPEND LIBRARIES "opengl32.lib" "glu32.lib" "gdi32.lib" "user32.lib" "shell32.lib" "msvcrt.lib")
endif ()

message("LIBRARIES = ${LIBRARIES}")

include_directories(${INCLUDE_DIRS})

set(CGOL_DIR .)
message("CGOL_DIR = ${CGOL_DIR}")
set(CGOL_INCLUDE_DIR ${CGOL_DIR}/dependencies/include)
set(CGOL_LIB_DIR ${CGOL_DIR}/dependencies/library)

file(GLOB PROJECT_HEADER_FILES "src/*.h")
set(HEADER_FILES ${PROJECT_HEADER_FILES} ${CGOL_INCLUDE_DIR}/GLFW/glfw3.h)

file(GLOB PROJECT_SOURCES "src/*.cpp")
file(GLOB PROJECT_GRAPHICS_SOURCES "src/graphics/*.cpp")
file(GLOB VENDOR_SOURCES "src/vendor/stb_image/*.cpp" "src/vendor/glm/*.cpp" "src/vendor/imgui/*.cpp")
set(SOURCES ${PROJECT_SOURCES} ${PROJECT_GRAPHICS_SOURCES} ${VENDOR_SOURCES} ${HEADER_FILES})

set(PROJECT_SRC_DIR ${CGOL_DIR}/src)
set(VENDOR_INCLUDE_DIR ${CGOL_DIR}/src/vendor)

set(RESOURCE_FILES 
    "resources/shaders/BasicMac.shader"
    "resources/shaders/BasicLinux.shader"
    "LICENSE"
    "README.md")

add_executable(${PROJECT_NAME}
        ${SOURCES}
        ${RESOURCE_FILES})

target_include_directories(
    ${PROJECT_NAME} 
    PRIVATE 
    ${CGOL_DIR} 
    ${PROJECT_SRC_DIR}
    ${PROJECT_TESTS_DIR}
    ${GLFW_INCLUDE_DIR}
    ${GLFW_LIB_DIR}
    ${GLEW_INCLUDE_DIR} 
    ${GLEW_LIB_DIR}
    ${VENDOR_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME} PUBLIC ${LIBRARIES})

find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    target_link_libraries(${PROJECT_NAME} PUBLIC OpenMP::OpenMP_CXX)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_FRAMEWORK_IDENTIFIER org.tino.CGoL
        RESOURCE "${RESOURCE_FILES}")

if (${CMAKE_SYSTEM_NAME} MATCHES "Linux" OR ${CMAKE_SYSTEM_NAME} MATCHES "FreeBSD" OR ${CMAKE_SYSTEM_NAME} MATCHES "Windows")
    # Copy shader files individually since wildcards don't work with copy_if_different
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different 
                ${CMAKE_SOURCE_DIR}/resources/shaders/BasicLinux.shader
                ${CMAKE_SOURCE_DIR}/resources/shaders/BasicMac.shader
                $<TARGET_FILE_DIR:${PROJECT_NAME}>)
endif ()

# if (${CMAKE_SYSTEM_NAME} MATCHES "Windows")
#     add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#         COMMAND ${CMAKE_COMMAND} -E copy_if_different "${GLEW_LIB_DIR}/../bin/glew32.dll" $<TARGET_FILE_DIR:${PROJECT_NAME}>
#     )
# endif ()
