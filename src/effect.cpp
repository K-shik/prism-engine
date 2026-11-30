#include "effect.hpp"
#include "image.hpp"
#include <cstddef>
#include <ios>
#include <iostream>
#include <limits>
#include <string>

image grayscale(const image &img) {
    std::size_t imgWidth = img.getWidth();
    std::size_t imgHeight = img.getHeight();
    image result(imgWidth, imgHeight);
    for (std::size_t y = 0; y < imgHeight; y++) {
        for (std::size_t x = 0; x < imgWidth; x++) {
            const pixel &p = img.at(x, y);
            float brightness = 0.2126f * p.r + 0.7152f * p.g + 0.0722f * p.b;
            result.at(x, y) = {
                brightness,
                brightness,
                brightness,
                p.a,
            };
        }
    }
    return result;
}

static inline float getThreshold(const std::string &label) {
    float threshold;
    while (true) {
        std::cout << "Enter the threshold amount between 0.0 and 1.0 for " << label << ": \n";

        if (!(std::cin >> threshold)) {
            std::cout << "INVALID INPUT";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (threshold < 0.0 || threshold > 1.0) {
            std::cout << "Value Must be between 0.0 and 1.0";
            continue;
        }

        return threshold;
    }
}

image threshold(const image &img) {
    float threshold = getThreshold("threshold");
    std::size_t imgHeight = img.getHeight();
    std::size_t imgWidth = img.getWidth();
    image result(imgWidth, imgHeight);

    for (std::size_t y = 0; y < imgHeight; y++) {
        for (std::size_t x = 0; x < imgWidth; x++) {
            const pixel &p = img.at(x, y);
            float brightness = 0.2126f * p.r + 0.7152f * p.g + 0.0722f * p.b;
            float absolute_value = brightness > threshold ? 1.0f : 0.0f;
            result.at(x, y) = {
                absolute_value,
                absolute_value,
                absolute_value,
                p.a,
            };
        }
    }
    return result;
}

image rgbThreshold(const image &img) {
    float rThreshold = getThreshold("red threshold");
    float gThreshold = getThreshold("green threshold");
    float bThreshold = getThreshold("blue threshola");

    std::size_t imgWidth = img.getWidth();
    std::size_t imgHeight = img.getHeight();
    image result(imgWidth, imgHeight);

    for (std::size_t y = 0; y < imgHeight; y++) {
        for (std::size_t x = 0; x < imgWidth; x++) {
            const pixel &p = img.at(x, y);
            float rValue = p.r > rThreshold ? 1.0f : 0.0f;
            float gValue = p.g > gThreshold ? 1.0f : 0.0f;
            float bValue = p.b > bThreshold ? 1.0f : 0.0f;

            result.at(x, y) = {
                rValue,
                gValue,
                bValue,
                p.a,
            };
        }
    }

    return result;
}
