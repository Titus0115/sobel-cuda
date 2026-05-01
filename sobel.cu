#include "sobel.cuh"
#include <cmath>

const int BLOCK_SIZE = 16;
const int TILE_SIZE = BLOCK_SIZE + 2;

__global__ void sobelKernel(uint8_t* input, uint8_t* output, int width, int height) {
    __shared__ uint8_t sharedTile[TILE_SIZE][TILE_SIZE];

    int blockX = blockIdx.x;
    int blockY = blockIdx.y;
    int threadX = threadIdx.x;
    int threadY = threadIdx.y;

    int globalX = blockX * BLOCK_SIZE + threadX;
    int globalY = blockY * BLOCK_SIZE + threadY;

    int sharedX = threadX + 1;
    int sharedY = threadY + 1;

    if (globalX < width && globalY < height) {
        sharedTile[sharedY][sharedX] = input[globalY * width + globalX];
    } else {
        sharedTile[sharedY][sharedX] = 0;
    }

    if (threadX == 0) {
        int leftX = blockX * BLOCK_SIZE - 1;
        if (leftX >= 0 && globalY < height) {
            sharedTile[sharedY][0] = input[globalY * width + leftX];
        } else {
            sharedTile[sharedY][0] = 0;
        }
    }

    if (threadX == BLOCK_SIZE - 1) {
        int rightX = blockX * BLOCK_SIZE + BLOCK_SIZE;
        if (rightX < width && globalY < height) {
            sharedTile[sharedY][TILE_SIZE - 1] = input[globalY * width + rightX];
        } else {
            sharedTile[sharedY][TILE_SIZE - 1] = 0;
        }
    }

    if (threadY == 0) {
        int topY = blockY * BLOCK_SIZE - 1;
        if (topY >= 0 && globalX < width) {
            sharedTile[0][sharedX] = input[topY * width + globalX];
        } else {
            sharedTile[0][sharedX] = 0;
        }
    }

    if (threadY == BLOCK_SIZE - 1) {
        int bottomY = blockY * BLOCK_SIZE + BLOCK_SIZE;
        if (bottomY < height && globalX < width) {
            sharedTile[TILE_SIZE - 1][sharedX] = input[bottomY * width + globalX];
        } else {
            sharedTile[TILE_SIZE - 1][sharedX] = 0;
        }
    }

    if (threadX == 0 && threadY == 0) {
        int cornerX = blockX * BLOCK_SIZE - 1;
        int cornerY = blockY * BLOCK_SIZE - 1;
        if (cornerX >= 0 && cornerY >= 0) {
            sharedTile[0][0] = input[cornerY * width + cornerX];
        } else {
            sharedTile[0][0] = 0;
        }
    }

    if (threadX == BLOCK_SIZE - 1 && threadY == 0) {
        int cornerX = blockX * BLOCK_SIZE + BLOCK_SIZE;
        int cornerY = blockY * BLOCK_SIZE - 1;
        if (cornerX < width && cornerY >= 0) {
            sharedTile[0][TILE_SIZE - 1] = input[cornerY * width + cornerX];
        } else {
            sharedTile[0][TILE_SIZE - 1] = 0;
        }
    }

    if (threadX == 0 && threadY == BLOCK_SIZE - 1) {
        int cornerX = blockX * BLOCK_SIZE - 1;
        int cornerY = blockY * BLOCK_SIZE + BLOCK_SIZE;
        if (cornerX >= 0 && cornerY < height) {
            sharedTile[TILE_SIZE - 1][0] = input[cornerY * width + cornerX];
        } else {
            sharedTile[TILE_SIZE - 1][0] = 0;
        }
    }

    if (threadX == BLOCK_SIZE - 1 && threadY == BLOCK_SIZE - 1) {
        int cornerX = blockX * BLOCK_SIZE + BLOCK_SIZE;
        int cornerY = blockY * BLOCK_SIZE + BLOCK_SIZE;
        if (cornerX < width && cornerY < height) {
            sharedTile[TILE_SIZE - 1][TILE_SIZE - 1] = input[cornerY * width + cornerX];
        } else {
            sharedTile[TILE_SIZE - 1][TILE_SIZE - 1] = 0;
        }
    }

    __syncthreads();

    if (globalX > 0 && globalX < width - 1 && globalY > 0 && globalY < height - 1) {
        if (threadX < BLOCK_SIZE && threadY < BLOCK_SIZE) {
            int gx = 0;
            int gy = 0;

            gx += -1 * sharedTile[sharedY - 1][sharedX - 1];
            gx +=  1 * sharedTile[sharedY - 1][sharedX + 1];
            gx += -2 * sharedTile[sharedY][sharedX - 1];
            gx +=  2 * sharedTile[sharedY][sharedX + 1];
            gx += -1 * sharedTile[sharedY + 1][sharedX - 1];
            gx +=  1 * sharedTile[sharedY + 1][sharedX + 1];

            gy += -1 * sharedTile[sharedY - 1][sharedX - 1];
            gy += -2 * sharedTile[sharedY - 1][sharedX];
            gy += -1 * sharedTile[sharedY - 1][sharedX + 1];
            gy +=  1 * sharedTile[sharedY + 1][sharedX - 1];
            gy +=  2 * sharedTile[sharedY + 1][sharedX];
            gy +=  1 * sharedTile[sharedY + 1][sharedX + 1];

            int magnitude = static_cast<int>(sqrtf(static_cast<float>(gx * gx + gy * gy)));
            magnitude = min(max(magnitude, 0), 255);

            output[globalY * width + globalX] = static_cast<uint8_t>(magnitude);
        }
    } else if (globalX < width && globalY < height) {
        output[globalY * width + globalX] = 0;
    }

    __syncthreads();
}

void sobelEdgeDetection(uint8_t* input, uint8_t* output, int width, int height) {
    uint8_t* d_input;
    uint8_t* d_output;
    size_t imageSize = width * height * sizeof(uint8_t);

    cudaMalloc(&d_input, imageSize);
    cudaMalloc(&d_output, imageSize);

    cudaMemcpy(d_input, input, imageSize, cudaMemcpyHostToDevice);

    dim3 blockDim(BLOCK_SIZE, BLOCK_SIZE);
    dim3 gridDim(
        (width + blockDim.x - 1) / blockDim.x,
        (height + blockDim.y - 1) / blockDim.y
    );

    sobelKernel<<<gridDim, blockDim>>>(d_input, d_output, width, height);

    cudaMemcpy(output, d_output, imageSize, cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_output);
}
