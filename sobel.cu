#include "sobel.cuh"
#include <cmath>

__global__ void sobelKernel(uint8_t* input, uint8_t* output, int width, int height) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
        int idx = y * width + x;

        int gx = 0;
        int gy = 0;

        gx += -1 * input[(y - 1) * width + (x - 1)];
        gx +=  1 * input[(y - 1) * width + (x + 1)];
        gx += -2 * input[y * width + (x - 1)];
        gx +=  2 * input[y * width + (x + 1)];
        gx += -1 * input[(y + 1) * width + (x - 1)];
        gx +=  1 * input[(y + 1) * width + (x + 1)];

        gy += -1 * input[(y - 1) * width + (x - 1)];
        gy += -2 * input[(y - 1) * width + x];
        gy += -1 * input[(y - 1) * width + (x + 1)];
        gy +=  1 * input[(y + 1) * width + (x - 1)];
        gy +=  2 * input[(y + 1) * width + x];
        gy +=  1 * input[(y + 1) * width + (x + 1)];

        int magnitude = static_cast<int>(sqrtf(static_cast<float>(gx * gx + gy * gy)));
        magnitude = min(max(magnitude, 0), 255);

        output[idx] = static_cast<uint8_t>(magnitude);
    } else {
        int idx = y * width + x;
        output[idx] = 0;
    }
}

void sobelEdgeDetection(uint8_t* input, uint8_t* output, int width, int height) {
    uint8_t* d_input;
    uint8_t* d_output;
    size_t imageSize = width * height * sizeof(uint8_t);

    cudaMalloc(&d_input, imageSize);
    cudaMalloc(&d_output, imageSize);

    cudaMemcpy(d_input, input, imageSize, cudaMemcpyHostToDevice);

    dim3 blockDim(16, 16);
    dim3 gridDim(
        (width + blockDim.x - 1) / blockDim.x,
        (height + blockDim.y - 1) / blockDim.y
    );

    sobelKernel<<<gridDim, blockDim>>>(d_input, d_output, width, height);

    cudaMemcpy(output, d_output, imageSize, cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_output);
}
