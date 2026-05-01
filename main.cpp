#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>

#include "sobel.cuh"

struct PGMImage {
    int width;
    int height;
    int maxValue;
    std::vector<uint8_t> pixels;
};

PGMImage readPGM(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::string magic;
    file >> magic;

    if (magic != "P5") {
        throw std::runtime_error("Only P5 binary PGM format is supported");
    }

    PGMImage image;
    file >> image.width >> image.height >> image.maxValue;

    if (image.maxValue != 255) {
        throw std::runtime_error("Only 8-bit PGM images are supported (max value = 255)");
    }

    file.ignore();

    image.pixels.resize(image.width * image.height);
    file.read(reinterpret_cast<char*>(image.pixels.data()), image.width * image.height);

    if (!file) {
        throw std::runtime_error("Error reading pixel data from file: " + filename);
    }

    return image;
}

void writePGM(const std::string& filename, const PGMImage& image) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }

    file << "P5\n";
    file << image.width << " " << image.height << "\n";
    file << image.maxValue << "\n";

    file.write(reinterpret_cast<const char*>(image.pixels.data()), image.width * image.height);

    if (!file) {
        throw std::runtime_error("Error writing pixel data to file: " + filename);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input.pgm> <output.pgm>\n";
        std::cerr << "Example: " << argv[0] << " input.pgm output.pgm\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    try {
        std::cout << "Reading input image: " << inputFile << "\n";
        PGMImage inputImage = readPGM(inputFile);
        std::cout << "Image size: " << inputImage.width << "x" << inputImage.height << "\n";

        PGMImage outputImage;
        outputImage.width = inputImage.width;
        outputImage.height = inputImage.height;
        outputImage.maxValue = 255;
        outputImage.pixels.resize(inputImage.width * inputImage.height);

        std::cout << "Running Sobel edge detection on GPU...\n";
        sobelEdgeDetection(
            inputImage.pixels.data(),
            outputImage.pixels.data(),
            inputImage.width,
            inputImage.height
        );

        std::cout << "Writing output image: " << outputFile << "\n";
        writePGM(outputFile, outputImage);

        std::cout << "Edge detection completed successfully!\n";
        std::cout << "Output saved to: " << outputFile << "\n";

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
