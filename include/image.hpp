#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "pixel.hpp"

class image {
  private:
    std::size_t width;
    std::size_t height;

    std::vector<pixel> pixels;

  public:
    image(std::size_t width, std::size_t height)
        : width(width), height(height), pixels(width * height) {
        if (width == 0 || height == 0) {
            throw std::invalid_argument("Invalid Image Dimensions");
        }
    }

    pixel &at(std::size_t x, std::size_t y) {
        if (x >= width || y >= height) {
            throw std::out_of_range("Out of Bounds");
        }
        return (pixels[y * width + x]);
    }

    const pixel &at(std::size_t x, std::size_t y) const {
        if (x >= width || y >= height) {
            throw std::out_of_range("Out of Bounds");
        }
        return (pixels[y * width + x]);
    }

    std::size_t getWidth() const {
        return width;
    }

    std::size_t getHeight() const {
        return height;
    }

    void fill(const pixel &fill_pixel) {
        for (std::size_t y = 0; y < height; y++) {
            for (std::size_t x = 0; x < width; x++) {
                at(x, y) = fill_pixel;
            }
        }
    }
};
