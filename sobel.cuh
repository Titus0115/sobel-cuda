#ifndef SOBEL_CUH
#define SOBEL_CUH

#include <cstdint>

void sobelEdgeDetection(uint8_t* input, uint8_t* output, int width, int height);

#endif // SOBEL_CUH
