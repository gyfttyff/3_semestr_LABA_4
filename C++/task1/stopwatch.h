#pragma once

#include <chrono>

class Stopwatch {
    // равномерно идущие часы
    std::chrono::steady_clock::time_point start_time;
    std::chrono::steady_clock::time_point end_time;
    bool is_running = false;

public:
    void Start() {
        start_time = std::chrono::steady_clock::now();
        is_running = true;
    }

    void Stop() {
        end_time = std::chrono::steady_clock::now();
        is_running = false;
    }

    // Если секундомер еще работает, берем текущее время как конец
    double ElapsedMilliseconds() {
        if (is_running) {
            end_time = std::chrono::steady_clock::now();
        }
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
            end_time - start_time);
        return duration.count() / 1000.0; // в миллисекундах
    }
};