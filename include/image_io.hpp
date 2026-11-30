#pragma once

#include "image.hpp"
#include <string>

image load_image(const std::string &path);
void save_image(const image &img, const std::string &path);
