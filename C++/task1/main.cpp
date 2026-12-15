#include "locks.h"
#include "stopwatch.h"
#include "benchmark.h"

#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <random>

using namespace std;

// запускает N потоков, каждый пишет M случайных символов в общую строку
// Возвращает время выполнения в мс
// Замок передаётся по ссылке, чтобы все потоки использовали один и тот же
template <typename LockType>
void worker_func(string& shared_text, LockType& lock, int iterations, int seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(33, 126);

    for (int j = 0; j < iterations; ++j) {
        char c = (char)dist(rng);
        lock.lock();
        shared_text += c;
        lock.unlock();
    }
}

// Шаблонная функция теста для ЗАМКОВ 
template <typename LockType>
double run_lock_test(int threads, int iterations) {
    string shared_text;
    shared_text.reserve(threads * iterations);
    LockType lock;

    vector<thread> workers;
    for (int i = 0; i < threads; ++i) {
        // std::ref нужен, чтобы передать shared_text и lock по ссылке, а не по копии
        workers.push_back(thread(worker_func<LockType>, ref(shared_text), ref(lock), iterations, i + 1)); // конструктор потока, функция которую будет ввыполнять поток замка такого-то 
    }

    Stopwatch sw;
    sw.Start();
    for (int i = 0; i < threads; ++i) {
        workers[i].join(); // ждём пока все потоки не закончат работу
    }
    sw.Stop();

    if (shared_text.size() != (size_t)threads * iterations) {
        cout << " Гонка! Ожидалось " << threads * iterations 
             << " символов, получено " << shared_text.size() << "\n";
    }

    double elapsed = sw.ElapsedMilliseconds();
    if (elapsed < 0) elapsed = 0;  
    return elapsed; // возвращаем прошедшее время в миллисекундах
}

// Функция для потока с барьером 
void barrier_worker_func(string& shared_text, MyBarrier& barrier, int iterations, int seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(33, 126);

    barrier.sync(); // Все потоки стартуют одновременно

    for (int j = 0; j < iterations; ++j) {
        char c = (char)dist(rng);
        // нет замка Пишем напрямую в общую строку
        shared_text += c;
    }
}

// Тест барьера 
double run_barrier_test(int threads, int iterations) {
    string shared_text;
    shared_text.reserve(threads * iterations);
    MyBarrier barrier(threads);

    vector<thread> workers;
    for (int i = 0; i < threads; ++i) {
        workers.push_back(thread(barrier_worker_func, ref(shared_text), ref(barrier), iterations, i + 1));
    }

    Stopwatch sw;
    sw.Start();
    for (int i = 0; i < threads; ++i) {
        workers[i].join();
    }
    sw.Stop();

    if (shared_text.size() != (size_t)threads * iterations) {
        cout << " Гонка! Барьер не защитил данные. Ожидалось " << threads * iterations 
             << " символов, получено " << shared_text.size() << "\n";
    }

    double elapsed = sw.ElapsedMilliseconds();
    if (elapsed < 0) elapsed = 0;  
    return elapsed;
}

int main() {
    int threads = 4;
    int iterations = 50000;

    cout << "Задание 1: Гонка символов\n";
    cout << "Потоков: " << threads << ", итераций: " << iterations << "\n\n";

    Benchmark bench(3, 10);

    cout << "Результаты\n";
    Benchmark::Print(bench.Run("NoLock",          [&]() { return run_lock_test<NoLock>(threads, iterations); })); //захват значений в лямбду без параметров по ссылке
    Benchmark::Print(bench.Run("Mutex",           [&]() { return run_lock_test<MutexLock>(threads, iterations); }));
    Benchmark::Print(bench.Run("Semaphore",       [&]() { return run_lock_test<SemaphoreLock>(threads, iterations); }));
    Benchmark::Print(bench.Run("SpinLock",        [&]() { return run_lock_test<SpinLock>(threads, iterations); }));
    Benchmark::Print(bench.Run("SpinWait",        [&]() { return run_lock_test<SpinWaitLock>(threads, iterations); }));
    Benchmark::Print(bench.Run("Monitor",         [&]() { return run_lock_test<MonitorLock>(threads, iterations); }));
    Benchmark::Print(bench.Run("Barrier",         [&]() { return run_barrier_test(threads, iterations); }));

    cout << "\nАнализ\n";
    cout << "1. NoLock: гонка данных (строка портится, длина неверная).\n";
    cout << "2. Mutex/Semaphore: стандартная защита, поток засыпает при ожидании.\n";
    cout << "3. SpinLock/SpinWait: поток крутится в цикле, быстрее на коротких операциях.\n";
    cout << "4. Monitor: мьютекс + ожидание условия (звонок).\n";
    cout << "5. Barrier: синхронизирует старт потоков, но НЕ защищает данные.\n";

    return 0;
}
