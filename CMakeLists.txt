cmake_minimum_required(VERSION 3.10)
project(OpenGLClion)

# Add glad source files
add_library(glad dependencies/include/glad/glad.c)
target_include_directories(glad PUBLIC "${CMAKE_SOURCE_DIR}/dependencies/include")

# Your executable
add_executable(OpenGLClion src/main.cpp
        src/shaders/shader.h)

# Include directories
target_include_directories(OpenGLClion PRIVATE "${CMAKE_SOURCE_DIR}/dependencies/include")

# Link libraries statically
target_link_libraries(OpenGLClion
        glad
        "${CMAKE_SOURCE_DIR}/dependencies/dlls/libglfw3.a"  # Use .a not .lib
        opengl32
        gdi32
        user32
        kernel32
        -static-libgcc
        -static-libstdc++
        -static
)
