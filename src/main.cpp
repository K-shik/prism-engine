#include "effect.hpp"
#include "image.hpp"
#include "image_io.hpp"
#include <iostream>
#include <ostream>

int main() {
    image img = load_image("./assets/input.png");
    image processed = rgbThreshold(img);

    save_image(processed, "assets/output.png");
    return 0;
}
