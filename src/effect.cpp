#include "effect.hpp"
#include "image.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ios>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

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

static inline std::vector<float> gen1DGaussKernel(int radius) {
    int kernelSize = 2 * radius + 1;
    int center = kernelSize / 2;
    std::vector<float> kernel(kernelSize);
    float weightSum = 0.0f;
    float sigma = radius / 2.0f;

    for (int i = 0; i < kernelSize; i++) {
        float offset = i - center;
        float weight = std::exp(-((std::pow(offset, 2)) / (2.0f * (std::pow(sigma, 2)))));
        kernel.at(i) = weight;
        weightSum += weight;
    }
    for (int i = 0; i < kernelSize; i++) {
        kernel.at(i) /= weightSum;
    }
    return kernel;
}

image sepGaussBlur(const image &img, std::size_t radius) {
    if (radius < 1) {
        throw std::invalid_argument("INVLID RADIUS");
    }
    std::vector kernel = gen1DGaussKernel(radius);
    int kernelSize = 2 * radius + 1;
    int center = kernelSize / 2;
    image result(img.getWidth(), img.getHeight());
    image inter(img.getWidth(), img.getHeight());
    for (std::size_t y = 0; y < img.getHeight(); y++) {
        for (std::size_t x = 0; x < img.getWidth(); x++) {
            float r = 0;
            float g = 0;
            float b = 0;
            float a = 0;
            for (int kx = 0; kx < kernelSize; kx++) {
                int offset = kx - center;
                int imgX = static_cast<int>(x) + offset;
                imgX = std::clamp(imgX, 0, static_cast<int>(img.getWidth()) - 1);
                const pixel &p = img.at(imgX, y);
                float weight = kernel[kx];
                r += p.r * weight;
                g += p.g * weight;
                b += p.b * weight;
                a += p.a * weight;
            }
            inter.at(x, y) = {r, g, b, a};
        }
    }
    for (std::size_t y = 0; y < img.getHeight(); y++) {
        for (std::size_t x = 0; x < img.getWidth(); x++) {
            float r = 0;
            float g = 0;
            float b = 0;
            float a = 0;
            for (int ky = 0; ky < kernelSize; ky++) {
                int offset = ky - center;
                int imgY = static_cast<int>(y) + offset;
                imgY = std::clamp(imgY, 0, static_cast<int>(img.getHeight()) - 1);
                const pixel &p = inter.at(x, imgY);
                float weight = kernel[ky];
                r += p.r * weight;
                g += p.g * weight;
                b += p.b * weight;
                a += p.a * weight;
            }
            result.at(x, y) = {r, g, b, a};
        }
    }
    return result;
}

image boxBlur(const image &img, int radius) {
    if (radius < 1) {
        throw std::invalid_argument("Invalid Radius");
    }
    int kernelSize = 2 * radius + 1;
    float weight = 1.0f / kernelSize;
    int center = kernelSize / 2;
    image result(img.getWidth(), img.getHeight());
    image inter(img.getWidth(), img.getHeight());

    for (std::size_t y = 0; y < img.getHeight(); y++) {
        for (std::size_t x = 0; x < img.getWidth(); x++) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            float a = 0.0f;
            for (int kx = 0; kx < kernelSize; kx++) {
                int offset = kx - center;
                int imgX = static_cast<int>(x) + offset;
                imgX = std::clamp(imgX, 0, static_cast<int>(img.getWidth()) - 1);
                const pixel p = img.at(imgX, y);
                r += p.r * weight;
                g += p.g * weight;
                b += p.b * weight;
                a += p.a * weight;
            }
            inter.at(x, y) = {r, g, b, a};
        }
    }

    for (std::size_t y = 0; y < img.getHeight(); y++) {
        for (std::size_t x = 0; x < img.getWidth(); x++) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            float a = 0.0f;
            for (int ky = 0; ky < kernelSize; ky++) {
                int offset = ky - center;
                int imgY = static_cast<int>(y) + offset;
                imgY = std::clamp(imgY, 0, static_cast<int>(img.getHeight()) - 1);
                const pixel p = inter.at(x, imgY);
                r += p.r * weight;
                g += p.g * weight;
                b += p.b * weight;
                a += p.a * weight;
            }
            result.at(x, y) = {r, g, b, a};
        }
    }
    return result;
}
