cmake_minimum_required(VERSION 3.20)

project(PrismEngine LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)
add_executable(
    prism
    src/main.cpp
    src/image_io.cpp
    src/effect.cpp
    src/tile.cpp
)

target_include_directories(prism PRIVATE include third_parties/stb)
target_link_libraries(prism PRIVATE SDL3::SDL3)
include(FetchContent)
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.92.1
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(imgui)

target_sources(prism PRIVATE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp)
target_include_directories(prism PRIVATE ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
if(MSVC)
    target_compile_options(prism PRIVATE /W4)
else()
    target_compile_options(prism PRIVATE -Wall -Wextra -Wpedantic)
endif()
