cmake_minimum_required(VERSION 3.20)

project(PrismEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(
    prism 
    src/main.cpp
    src/image_io.cpp
    src/effect.cpp
)

target_include_directories(prism PRIVATE include third_parties/stb)

target_compile_options(prism PRIVATE 
    -Wall
    -Wextra
    -Wpedantic
)


