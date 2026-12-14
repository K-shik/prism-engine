#include "effect.hpp"
#include "image.hpp"
#include "image_io.hpp"
#include <string>

int main() {
    image img = load_image("./assets/input.png");
    save_image(boxBlur(img, 12), "./assets/output.png");

    return 0;
}
