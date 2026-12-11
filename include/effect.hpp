#pragma once

#include "image.hpp"

image grayscale(const image &img);
image threshold(const image &img);
image rgbThreshold(const image &img);
image sepGaussBlur(const image &img, int radius);
image boxBlur(const image &img, int radius);
