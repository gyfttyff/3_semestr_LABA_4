#pragma once

#include <string>
#include <functional>
#include <vector>

struct BenchmarkResult {
    std::string name;// Имя теста 
    double mean_ms;    // Среднее время
    double min_ms;     // Минимальное время
    double max_ms;     // Максимальное время
    int iterations;    // Делим на это для среднего
};

class Benchmark {
    int warmup_count; //разогревочные прогоны
    int run_count; // основные

public:
    Benchmark(int warmup = 3, int runs = 10);

    BenchmarkResult Run(const std::string& name, std::function<double()> test_func/*функция без параметров возвращающая дабл*/);

    static void Print(const BenchmarkResult& result); // можно вызвать без создания объекта
};