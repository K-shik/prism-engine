#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "image.hpp"
#include "stb_image_write.h"

#include "image_io.hpp"

image load_image(const std::string &path) {
    int width;
    int height;
    int channels;

    unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 4);

    if (!data) {
        throw std::runtime_error("FILE NOT LOADED" + path);
    }

    std::size_t imageWidth = static_cast<std::size_t>(width);
    std::size_t imageHeight = static_cast<std::size_t>(height);

    image img(imageWidth, imageHeight);
    for (std::size_t y = 0; y < imageHeight; y++) {
        for (std::size_t x = 0; x < imageWidth; x++) {
            std::size_t index = (y * width + x) * 4;
            pixel p{
                static_cast<float>(data[index]) / 255.0f,
                static_cast<float>(data[index + 1]) / 255.0f,
                static_cast<float>(data[index + 2]) / 255.0f,
                static_cast<float>(data[index + 3]) / 255.0f,
            };
            img.at(x, y) = p;
        }
    }
    stbi_image_free(data);
    return img;
}

void save_image(const image &img, const std::string &path) {
    std::size_t imageWidth = img.getWidth();
    std::size_t imageHeight = img.getHeight();

    std::vector<unsigned char> data(imageWidth * imageHeight * 4);

    for (std::size_t y = 0; y < imageHeight; y++) {
        for (std::size_t x = 0; x < imageWidth; x++) {
            std::size_t index = (y * imageWidth + x) * 4;
            const pixel &p = img.at(x, y);
            data[index] =
                static_cast<unsigned char>(std::round(std::clamp(p.r, 0.0f, 1.0f) * 255.0f));
            data[index + 1] =
                static_cast<unsigned char>(std::round(std::clamp(p.g, 0.0f, 1.0f) * 255.0f));
            data[index + 2] =
                static_cast<unsigned char>(std::round(std::clamp(p.b, 0.0f, 1.0f) * 255.0f));
            data[index + 3] =
                static_cast<unsigned char>(std::round(std::clamp(p.a, 0.0f, 1.0f) * 255.0f));
        }
    }

    if (!stbi_write_png(path.c_str(), static_cast<int>(imageWidth), static_cast<int>(imageHeight),
                        4, data.data(), imageWidth * 4)) {
        throw std::runtime_error("FAILED TO SAVE IMAGE: " + path);
    }
}
