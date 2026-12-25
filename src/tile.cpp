#include "tile.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

std::vector<tile> genTiles(std::size_t imgWidth, std::size_t imgHeight, std::size_t tileWidth,
                           std::size_t tileHeight) {
    if (imgWidth <= 0 || imgHeight <= 0 || tileHeight <= 0 || tileWidth <= 0) {
        throw std::invalid_argument("INVLID ARGS");
    }
    std::vector<tile> tiles;
    for (std::size_t y = 0; y < imgHeight; y += tileHeight) {
        for (std::size_t x = 0; x < imgWidth; x += tileWidth) {
            tiles.emplace_back(
                tile{x, y, std::min(tileWidth, imgWidth - x), std::min(tileHeight, imgHeight - y)});
        }
    }
    return tiles;
}
