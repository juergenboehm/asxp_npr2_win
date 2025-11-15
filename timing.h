#ifndef __timing_h
#define __timing_h
#include <chrono>
class Timing {
public:
    Timing() = default;
    void start();
    void stop();
    double elapsed() const;
private:
    std::chrono::steady_clock::time_point _begin{};
    std::chrono::steady_clock::time_point _end{};
};
#endif