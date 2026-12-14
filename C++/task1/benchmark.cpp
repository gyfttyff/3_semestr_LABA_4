#include "benchmark.h"
#include <iostream>
#include <algorithm>
#include <cmath>

Benchmark::Benchmark(int warmup, int runs)
    : warmup_count(warmup), run_count(runs) {}

BenchmarkResult Benchmark::Run(const std::string& name, std::function<double()> test_func) {
    std::vector<double> times;

    // Разогрев 
    for (int i = 0; i < warmup_count; ++i) {
        test_func();
    }

    // Основные замеры
    for (int i = 0; i < run_count; ++i) {
        double ms = test_func(); // возвращаем время и добавляем
        times.push_back(ms);
    }

    // Считаем статистику
    double sum = 0, min_val = times[0], max_val = times[0];
    for (double t : times) {
        sum += t;
        if (t < min_val) min_val = t;
        if (t > max_val) max_val = t;
    }

    BenchmarkResult result;
    result.name = name;
    result.mean_ms = sum / run_count;
    result.min_ms = min_val;
    result.max_ms = max_val;
    result.iterations = run_count;
    return result;
}

void Benchmark::Print(const BenchmarkResult& result) {
    std::cout << result.name << ": среднее=" << result.mean_ms
              << " мс, мин=" << result.min_ms
              << ", макс=" << result.max_ms
              << " (прогонов: " << result.iterations << ")\n";
}