#pragma once
class cudaPoly3;
void gpu_compute_colmat(double a, double b,
                        int w, int h,
                        const cudaPoly3& poly,
                        double phi, double theta, double psi,
                        int* out_colmat, int* out_jsel, int* out_nsel);