cmake_minimum_required(VERSION 3.28)
project(nea-sfml LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Modules")

# Default to building SFML statically so NEA.exe doesn't fail to launch due to missing SFML DLLs in bin/
# (still overridable with -DBUILD_SHARED_LIBS=ON, e.g. in CI)
if(NOT DEFINED BUILD_SHARED_LIBS)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build libraries statically")
endif()

# Single-config generators (Ninja): build/bin/; multi-config (VS): build/bin/<Config>/
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(SFML)

# Dear ImGui (required by ImGui-SFML)
FetchContent_Declare(ImGui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.8
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(ImGui)

# ImGui-SFML: SFML 3 backend for Dear ImGui
set(IMGUI_DIR "${imgui_SOURCE_DIR}")
option(IMGUI_SFML_FIND_SFML "Use find_package to find SFML" OFF)
option(IMGUI_SFML_IMGUI_DEMO "Build imgui_demo.cpp" OFF)

FetchContent_Declare(ImGui-SFML
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG v3.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM
)
FetchContent_MakeAvailable(ImGui-SFML)

add_executable(NEA
    src/main.cpp
    src/genome.cpp
    src/simulationconfig.cpp
    src/simulationphysics.cpp
    src/neuralnetwork.cpp
    src/cell.cpp
    src/camera.cpp
    include/genome.hpp
    include/simulationconfig.hpp
    include/simulationphysics.hpp
    include/neuralnetwork.hpp
    include/cell.hpp
    include/camera.hpp
)

target_include_directories(NEA PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_link_libraries(NEA PRIVATE
    SFML::Graphics
    ImGui-SFML::ImGui-SFML
)

set_property(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" PROPERTY VS_STARTUP_PROJECT NEA)
