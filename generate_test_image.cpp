#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <string>

void writePGM(const std::string& filename, int width, int height, const std::vector<uint8_t>& pixels) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }

    file << "P5\n";
    file << width << " " << height << "\n";
    file << "255\n";

    file.write(reinterpret_cast<const char*>(pixels.data()), width * height);

    if (!file) {
        throw std::runtime_error("Error writing pixel data to file: " + filename);
    }
}

int main() {
    const int width = 256;
    const int height = 256;

    std::vector<uint8_t> pixels(width * height, 50);

    for (int y = 50; y < 200; ++y) {
        for (int x = 50; x < 200; ++x) {
            pixels[y * width + x] = 200;
        }
    }

    for (int y = 80; y < 170; ++y) {
        for (int x = 80; x < 170; ++x) {
            if ((x + y) % 2 == 0) {
                pixels[y * width + x] = 100;
            }
        }
    }

    for (int i = 0; i < width; ++i) {
        pixels[30 * width + i] = 255;
        pixels[220 * width + i] = 255;
    }

    try {
        writePGM("test_image.pgm", width, height, pixels);
        std::cout << "Test image generated: test_image.pgm\n";
        std::cout << "Image size: " << width << "x" << height << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
