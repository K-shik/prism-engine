# Prism Engine

A C++ image-processing application focused on implementing and exploring fundamental image-processing techniques, with an emphasis on performance, multithreading, and extensibility.

## Overview

Prism Engine is a lightweight image-processing project built using C++20. It provides a collection of image effects and experiments with tiled image processing and multithreaded execution to improve performance.

The project is also an opportunity to explore low-level image manipulation, parallel programming, and graphics application development.

## Features

- Image loading and saving.
- Grayscale conversion.
- Box blur with adjustable radius.
- Separable box blur implementation.
- Tiled image processing.
- Multithreaded image processing using C++ threads.
- Interactive graphical interface built with Dear ImGui and SDL3.
- Effect stack with adjustable parameters.
- Image preview with zoom controls.
- Undo support.

## Tech Stack

| Technology | Purpose |
|---|---|
| C++20 | Core implementation |
| CMake | Build system |
| SDL3 | Window and rendering management |
| Dear ImGui | Graphical user interface |
| STB Image | Image loading and saving |
| C++ Threads | Multithreaded processing |

## Project Structure

```text
PrismEngine/
├── include/
│   ├── effect.hpp
│   ├── image_io.hpp
│   ├── pixel.hpp
│   └── tile.hpp
├── src/
│   ├── main.cpp
│   ├── effect.cpp
│   ├── image_io.cpp
│   └── tile.cpp
├── third_parties/
├── CMakeLists.txt
└── README.md
```

*The structure may evolve as the project develops.*

## Building

### Requirements

- C++20 compatible compiler
- CMake 3.20 or newer
- Ninja
- SDL3 development libraries

### Clone the repository

```bash
git clone https://github.com/K-shik/PrismEngine.git
cd PrismEngine
```

### Configure the project

```bash
cmake -S . -B build -G Ninja
```

### Build

```bash
cmake --build build
```

### Run

```bash
./build/prism path/to/image.png
```

Replace `path/to/image.png` with the path to an image you want to process.

## Image Processing Architecture

Prism Engine uses a tiled approach to divide images into smaller rectangular regions.

Instead of processing an entire image sequentially, the image can be divided into tiles that are distributed among multiple worker threads.

This approach allows independent regions of an image to be processed concurrently.

For effects such as box blur, the implementation uses a separable approach:

1. Horizontal blur pass.
2. Vertical blur pass.

The intermediate image produced by the first pass is used as the input for the second pass.

## Goals

Some areas of exploration and planned improvements include:

- Additional image-processing effects.
- Improved multithreading and task scheduling.
- Performance benchmarking.
- More efficient memory management.
- Extensible effect architecture.
- Additional image formats and processing options.

## License

This project is currently under development. License information will be added separately.

---

**Prism Engine** — Exploring image processing, parallel computing, and graphics programming with C++.
