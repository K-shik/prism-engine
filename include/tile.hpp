#pragma once
#include <cstddef>
#include <vector>

struct tile {
    std::size_t x;
    std::size_t y;
    std::size_t width;
    std::size_t height;
};

std::vector<tile> genTiles(std::size_t imgWidth, std::size_t imgHeight, std::size_t tileWidth,
                           std::size_t tileHeight);
