#include "gpu_stub.h"
#include <cstdio>

void gpu_compute_colmat(double a, double b,
    int w, int h,
    const cudaPoly3& poly,
    double phi, double theta, double psi,
    int* out_colmat, int* out_jsel, int* out_nsel)
{
    if (out_colmat) {
        std::fprintf(stderr, "[WARN] gpu_compute_colmat: CUDA nicht aktiv. Fallback-Stub.\n");
    }
    if (out_jsel) *out_jsel = 0;
    if (out_nsel) *out_nsel = 0;
}