#include "timing.h"
void Timing::start() { _begin = std::chrono::steady_clock::now(); }
void Timing::stop() { _end = std::chrono::steady_clock::now(); }
double Timing::elapsed() const {
    using dsec = std::chrono::duration<double>;
    return std::chrono::duration_cast<dsec>(_end - _begin).count();
}