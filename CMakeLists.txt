cmake_minimum_required(VERSION 3.25)
project(AlienEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_shadercross CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(imguizmo CONFIG REQUIRED)

# 1. AlienCore: Static library with zero knowledge of ImGui or Editor UI
add_library(AlienCore STATIC
    AlienCore/Core/Engine.h
    AlienCore/Core/Engine.cpp
    AlienCore/Renderer/GpuContext.h
    AlienCore/Renderer/GpuContext.cpp
)
target_include_directories(AlienCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/AlienCore
)
target_link_libraries(AlienCore PUBLIC
    SDL3::SDL3
    SDL3_shadercross::SDL3_shadercross
    glm::glm
)

# 2. AlienEditor: Links AlienCore + private editor UI libraries
add_executable(AlienEditor
    AlienEditor/main.cpp
)
target_link_libraries(AlienEditor PRIVATE
    AlienCore
    imgui::imgui
    imguizmo::imguizmo
)

# 3. AlienRuntime: Standalone game launcher with zero editor bloat
add_executable(AlienRuntime
    AlienRuntime/main.cpp
)
target_link_libraries(AlienRuntime PRIVATE
    AlienCore
)
