#include "effect.hpp"
#include "image.hpp"
#include "tile.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <thread>
#include <vector>

// grayscale a specific tile
static void grayscaleTile(const image &img, image &result, const tile &t) {
    for (std::size_t y = t.y; y < t.y + t.height; y++) {
        for (std::size_t x = t.x; x < t.x + t.width; x++) {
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
}

image grayscale(const image &img) {
    std::size_t imgWidth = img.getWidth();
    std::size_t imgHeight = img.getHeight();
    image result(imgWidth, imgHeight);
    std::vector<tile> tiles = genTiles(imgWidth, imgHeight, 256, 256);
    if (tiles.empty()) {
        return result;
    }
    unsigned int threadCount = std::thread::hardware_concurrency();
    if (threadCount == 0) {
        threadCount = 1;
    }
    threadCount = std::min(threadCount, static_cast<unsigned int>(tiles.size()));
    std::size_t tilesPerThread = tiles.size() / threadCount;
    std::size_t remainder = tiles.size() % threadCount;

    std::vector<std::thread> workers;

    std::size_t start = 0;

    for (unsigned int i = 0; i < threadCount; i++) {
        std::size_t count = tilesPerThread + (i < remainder ? 1 : 0);
        std::size_t end = start + count;

        workers.emplace_back([&, start, end]() {
            for (std::size_t j = start; j < end; j++) {
                grayscaleTile(img, result, tiles[j]);
            }
        });

        start = end;
    }

    for (auto &worker : workers) {
        worker.join();
    }

    return result;
}

image threshold(const image &img, float t) {
    std::size_t imgHeight = img.getHeight();
    std::size_t imgWidth = img.getWidth();
    image result(imgWidth, imgHeight);

    for (std::size_t y = 0; y < imgHeight; y++) {
        for (std::size_t x = 0; x < imgWidth; x++) {
            const pixel &p = img.at(x, y);
            float brightness = 0.2126f * p.r + 0.7152f * p.g + 0.0722f * p.b;
            float absolute_value = brightness > t ? 1.0f : 0.0f;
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

image rgbThreshold(const image &img, float r, float g, float b) {
    std::size_t imgWidth = img.getWidth();
    std::size_t imgHeight = img.getHeight();
    image result(imgWidth, imgHeight);

    for (std::size_t y = 0; y < imgHeight; y++) {
        for (std::size_t x = 0; x < imgWidth; x++) {
            const pixel &p = img.at(x, y);
            float rValue = p.r > r ? 1.0f : 0.0f;
            float gValue = p.g > g ? 1.0f : 0.0f;
            float bValue = p.b > b ? 1.0f : 0.0f;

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

static void tileGaussBlur(const image &img, image &result, tile &t, int radius,
                          std::vector<float> &kernel, bool hor) {
    int kernelSize = 2 * radius + 1;
    int center = kernelSize / 2;
    if (hor) {
        for (std::size_t y = t.y; y < t.y + t.height; y++) {
            for (std::size_t x = t.x; x < t.x + t.width; x++) {
                float r = 0.0f;
                float g = 0.0f;
                float b = 0.0f;
                float a = 0.0f;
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
                result.at(x, y) = {r, g, b, a};
            }
        }
    } else {
        for (std::size_t y = t.y; y < t.y + t.height; y++) {
            for (std::size_t x = t.x; x < t.x + t.width; x++) {
                float r = 0.0f;
                float g = 0.0f;
                float b = 0.0f;
                float a = 0.0f;
                for (int ky = 0; ky < kernelSize; ky++) {
                    int offset = ky - center;
                    int imgY = static_cast<int>(y) + offset;
                    imgY = std::clamp(imgY, 0, static_cast<int>(img.getHeight()) - 1);
                    const pixel &p = img.at(x, imgY);
                    float weight = kernel[ky];
                    r += p.r * weight;
                    g += p.g * weight;
                    b += p.b * weight;
                    a += p.a * weight;
                }
                result.at(x, y) = {r, g, b, a};
            }
        }
    }
}

image gaussBlur(const image &img, int radius) {
    if (radius < 1) {
        throw std::invalid_argument("INVLID RADIUS");
    }
    std::vector<float> kernel = gen1DGaussKernel(radius);
    image result(img.getWidth(), img.getHeight());
    image inter(img.getWidth(), img.getHeight());
    std::vector<tile> tiles = genTiles(img.getWidth(), img.getHeight(), 256, 256);
    if (tiles.empty()) {
        return img;
    }
    unsigned int threadCount = std::thread::hardware_concurrency();
    if (threadCount == 0) {
        threadCount = 1;
    }
    threadCount = std::min(threadCount, static_cast<unsigned int>(tiles.size()));
    std::size_t tilesPerThread = tiles.size() / threadCount;
    std::size_t remainder = tiles.size() % threadCount;

    std::vector<std::thread> workers;

    std::size_t start = 0;
    for (unsigned int i = 0; i < threadCount; i++) {
        std::size_t count = tilesPerThread + (i < remainder ? 1 : 0);
        std::size_t end = start + count;

        workers.emplace_back([&, start, end]() {
            for (std::size_t j = start; j < end; j++) {
                tileGaussBlur(img, inter, tiles[j], radius, kernel, true);
            }
        });

        start = end;
    }

    for (auto &worker : workers) {
        worker.join();
    }

    workers.clear();
    start = 0;

    for (unsigned int i = 0; i < threadCount; i++) {
        std::size_t count = tilesPerThread + (i < remainder ? 1 : 0);
        std::size_t end = start + count;

        workers.emplace_back([&, start, end]() {
            for (std::size_t j = start; j < end; j++) {
                tileGaussBlur(inter, result, tiles[j], radius, kernel, false);
            }
        });

        start = end;
    }

    for (auto &worker : workers) {
        worker.join();
    }

    return result;
}

static void tileBoxBlur(int radius, const image &img, image &result, const tile &t, bool hor) {
    int kernelSize = 2 * radius + 1;
    float weight = 1.0f / kernelSize;
    int center = kernelSize / 2;

    if (hor) {
        for (std::size_t y = t.y; y < t.y + t.height; y++) {
            for (std::size_t x = t.x; x < t.x + t.width; x++) {
                float r = 0.0f;
                float g = 0.0f;
                float b = 0.0f;
                float a = 0.0f;
                for (int kx = 0; kx < kernelSize; kx++) {
                    int offset = kx - center;
                    int imgX = static_cast<int>(x) + offset;
                    imgX = std::clamp(imgX, 0, static_cast<int>(img.getWidth()) - 1);
                    const pixel &p = img.at(imgX, y);
                    r += p.r * weight;
                    g += p.g * weight;
                    b += p.b * weight;
                    a += p.a * weight;
                }
                result.at(x, y) = {r, g, b, a};
            }
        }
    } else {
        for (std::size_t y = t.y; y < t.y + t.height; y++) {
            for (std::size_t x = t.x; x < t.x + t.width; x++) {
                float r = 0.0f;
                float g = 0.0f;
                float b = 0.0f;
                float a = 0.0f;
                for (int ky = 0; ky < kernelSize; ky++) {
                    int offset = ky - center;
                    int imgY = static_cast<int>(y) + offset;
                    imgY = std::clamp(imgY, 0, static_cast<int>(img.getHeight()) - 1);
                    const pixel &p = img.at(x, imgY);
                    r += p.r * weight;
                    g += p.g * weight;
                    b += p.b * weight;
                    a += p.a * weight;
                }
                result.at(x, y) = {r, g, b, a};
            }
        }
    }
}

image boxBlur(const image &img, int radius) {
    if (radius < 1) {
        throw std::invalid_argument("Invalid Radius");
    }
    std::size_t imgHeight = img.getHeight();
    std::size_t imgWidth = img.getWidth();
    image result(imgWidth, imgHeight);
    image inter(imgWidth, imgHeight);
    std::vector<tile> tiles = genTiles(imgWidth, imgHeight, 256, 256);
    if (tiles.empty()) {
        return img;
    }
    unsigned int threadCount = std::thread::hardware_concurrency();
    if (threadCount == 0) {
        threadCount = 1;
    }
    threadCount = std::min(threadCount, static_cast<unsigned int>(tiles.size()));
    std::size_t tilesPerThread = tiles.size() / threadCount;
    std::size_t remainder = tiles.size() % threadCount;

    std::vector<std::thread> workers;

    std::size_t start = 0;
    // horizontal pass
    for (unsigned int i = 0; i < threadCount; i++) {
        std::size_t count = tilesPerThread + (i < remainder ? 1 : 0);
        std::size_t end = start + count;

        workers.emplace_back([&, start, end]() {
            for (std::size_t j = start; j < end; j++) {
                tileBoxBlur(radius, img, inter, tiles[j], true);
            }
        });

        start = end;
    }
    for (auto &worker : workers) {
        worker.join();
    }
    // verical pass
    start = 0;
    workers.clear();
    for (unsigned int i = 0; i < threadCount; i++) {
        std::size_t count = tilesPerThread + (i < remainder ? 1 : 0);
        std::size_t end = start + count;

        workers.emplace_back([&, start, end]() {
            for (std::size_t j = start; j < end; j++) {
                tileBoxBlur(radius, inter, result, tiles[j], false);
            }
        });

        start = end;
    }

    for (auto &worker : workers) {
        worker.join();
    }

    return result;
}
