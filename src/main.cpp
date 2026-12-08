#include "effect.hpp"
#include "image.hpp"
#include "image_io.hpp"
#include <chrono>
#include <iostream>

int main() {
    image img = load_image("./assets/input.png");
    auto start = std::chrono::steady_clock::now();
    image sepGauss = sepGaussBlur(img, 20);
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end - start);
    save_image(sepGauss, "assets/output.png");
    std::cout << "Seperated Gaussian Blur took : " << duration.count() << std::endl;

    start = std::chrono::steady_clock::now();
    image processed = gaussBlur(img, 20);
    end = std::chrono::steady_clock::now();
    duration = std::chrono::duration_cast<std::chrono::seconds>(end - start);
    save_image(sepGauss, "assets/gaussoutput.png");
    std::cout << "Seperated Gaussian Blur took : " << duration.count() << std::endl;

    return 0;
}
