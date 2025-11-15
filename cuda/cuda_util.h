#pragma once
#include <cuda_runtime.h>
#include <cstdio>


#define checkCudaErrors(val) check_cuda((val), #val, __FILE__, __LINE__)

inline void check_cuda(cudaError_t result, const char* func, const char* file, int line) {
    if (result != cudaSuccess) {
        std::fprintf(stderr, "[CUDA ERROR(%d)] %s at %s:%d: %s\n", result, func, file, line, cudaGetErrorString(result));
        // Optional: exit(-1);
    }
}


