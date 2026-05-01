#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <string>
#include <cmath>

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

void drawCircle(std::vector<uint8_t>& pixels, int width, int height, 
                int cx, int cy, int radius, uint8_t color) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx + dy * dy <= radius * radius) {
                pixels[y * width + x] = color;
            }
        }
    }
}

void drawCircleOutline(std::vector<uint8_t>& pixels, int width, int height,
                       int cx, int cy, int radius, uint8_t color, int thickness = 1) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int dx = x - cx;
            int dy = y - cy;
            int distSq = dx * dx + dy * dy;
            int innerRadius = radius - thickness;
            if (distSq <= radius * radius && distSq >= innerRadius * innerRadius) {
                pixels[y * width + x] = color;
            }
        }
    }
}

void drawRectangle(std::vector<uint8_t>& pixels, int width, int height,
                   int x1, int y1, int x2, int y2, uint8_t color) {
    for (int y = y1; y <= y2 && y < height; ++y) {
        for (int x = x1; x <= x2 && x < width; ++x) {
            if (y >= 0 && x >= 0) {
                pixels[y * width + x] = color;
            }
        }
    }
}

void drawLine(std::vector<uint8_t>& pixels, int width, int height,
              int x1, int y1, int x2, int y2, uint8_t color, int thickness = 1) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        for (int t = -thickness/2; t <= thickness/2; ++t) {
            for (int s = -thickness/2; s <= thickness/2; ++s) {
                int px = x1 + t;
                int py = y1 + s;
                if (px >= 0 && px < width && py >= 0 && py < height) {
                    pixels[py * width + px] = color;
                }
            }
        }

        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx) { err += dx; y1 += sy; }
    }
}

void drawTriangle(std::vector<uint8_t>& pixels, int width, int height,
                  int x1, int y1, int x2, int y2, int x3, int y3, uint8_t color) {
    int minX = std::min(std::min(x1, x2), x3);
    int maxX = std::max(std::max(x1, x2), x3);
    int minY = std::min(std::min(y1, y2), y3);
    int maxY = std::max(std::max(y1, y2), y3);

    for (int y = minY; y <= maxY && y < height; ++y) {
        for (int x = minX; x <= maxX && x < width; ++x) {
            if (x >= 0 && y >= 0) {
                int w0 = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1);
                int w1 = (x3 - x2) * (y - y2) - (y3 - y2) * (x - x2);
                int w2 = (x1 - x3) * (y - y3) - (y1 - y3) * (x - x3);
                
                if ((w0 >= 0 && w1 >= 0 && w2 >= 0) || 
                    (w0 <= 0 && w1 <= 0 && w2 <= 0)) {
                    pixels[y * width + x] = color;
                }
            }
        }
    }
}

void drawCheckerboard(std::vector<uint8_t>& pixels, int width, int height,
                      int startX, int startY, int boardWidth, int boardHeight,
                      int cellSize, uint8_t color1, uint8_t color2) {
    for (int y = 0; y < boardHeight && startY + y < height; ++y) {
        for (int x = 0; x < boardWidth && startX + x < width; ++x) {
            if (startX + x >= 0 && startY + y >= 0) {
                int cellX = x / cellSize;
                int cellY = y / cellSize;
                if ((cellX + cellY) % 2 == 0) {
                    pixels[(startY + y) * width + (startX + x)] = color1;
                } else {
                    pixels[(startY + y) * width + (startX + x)] = color2;
                }
            }
        }
    }
}

void drawSineWave(std::vector<uint8_t>& pixels, int width, int height,
                  int startX, int endX, int centerY, 
                  float amplitude, float frequency, uint8_t color, int thickness = 2) {
    for (int x = startX; x <= endX && x < width; ++x) {
        if (x >= 0) {
            float t = static_cast<float>(x - startX) / (endX - startX) * 2.0f * 3.14159f * frequency;
            int y = static_cast<int>(centerY + amplitude * sin(t));
            for (int t2 = -thickness/2; t2 <= thickness/2; ++t2) {
                int py = y + t2;
                if (py >= 0 && py < height) {
                    pixels[py * width + x] = color;
                }
            }
        }
    }
}

int main() {
    const int width = 512;
    const int height = 512;

    std::vector<uint8_t> pixels(width * height, 30);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            float gradient = static_cast<float>(x + y) / (width + height);
            pixels[y * width + x] = static_cast<uint8_t>(20 + gradient * 60);
        }
    }

    drawRectangle(pixels, width, height, 50, 50, 150, 150, 220);
    drawRectangle(pixels, width, height, 70, 70, 130, 130, 100);
    drawRectangle(pixels, width, height, 90, 90, 110, 110, 240);

    drawCircle(pixels, width, height, 380, 100, 60, 200);
    drawCircle(pixels, width, height, 380, 100, 35, 120);
    drawCircle(pixels, width, height, 380, 100, 15, 255);

    drawCircleOutline(pixels, width, height, 100, 380, 50, 230, 3);
    drawCircleOutline(pixels, width, height, 100, 380, 30, 230, 2);
    drawCircleOutline(pixels, width, height, 100, 380, 15, 230, 1);

    drawTriangle(pixels, width, height, 350, 300, 450, 450, 300, 450, 210);
    drawTriangle(pixels, width, height, 350, 330, 420, 420, 330, 420, 100);

    drawCheckerboard(pixels, width, height, 180, 180, 150, 150, 15, 200, 80);
    drawCheckerboard(pixels, width, height, 195, 195, 120, 120, 15, 80, 200);

    drawLine(pixels, width, height, 20, 250, 490, 250, 255, 3);
    drawLine(pixels, width, height, 250, 20, 250, 490, 255, 2);
    drawLine(pixels, width, height, 50, 50, 460, 460, 180, 2);
    drawLine(pixels, width, height, 460, 50, 50, 460, 180, 2);

    drawSineWave(pixels, width, height, 30, 480, 280, 25.0f, 4.0f, 255, 3);
    drawSineWave(pixels, width, height, 30, 480, 320, 15.0f, 8.0f, 200, 2);

    for (int i = 0; i < 8; ++i) {
        int y = 350 + i * 15;
        uint8_t color = static_cast<uint8_t>(50 + i * 25);
        drawLine(pixels, width, height, 380, y, 480, y, color, 4);
    }

    drawRectangle(pixels, width, height, 0, 0, width-1, 10, 255);
    drawRectangle(pixels, width, height, 0, height-11, width-1, height-1, 255);
    drawRectangle(pixels, width, height, 0, 0, 10, height-1, 255);
    drawRectangle(pixels, width, height, width-11, 0, width-1, height-1, 255);

    try {
        writePGM("test_image.pgm", width, height, pixels);
        std::cout << "Complex test image generated: test_image.pgm\n";
        std::cout << "Image size: " << width << "x" << height << "\n";
        std::cout << "Features included:\n";
        std::cout << "  - Gradient background\n";
        std::cout << "  - Nested rectangles\n";
        std::cout << "  - Solid circles (multiple sizes)\n";
        std::cout << "  - Concentric circle outlines\n";
        std::cout << "  - Nested triangles\n";
        std::cout << "  - Checkerboard patterns (inverted)\n";
        std::cout << "  - Horizontal, vertical, and diagonal lines\n";
        std::cout << "  - Sine waves (different frequencies)\n";
        std::cout << "  - Intensity gradient bars\n";
        std::cout << "  - Image border\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
