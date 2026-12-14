#pragma once

#include <mutex> // замок
#include <semaphore> // счётчик ресурсов
#include <atomic>
#include <condition_variable>
#include <thread>
#include <barrier>

// мьютекс
class MutexLock {
    std::mutex m;
public:
    void lock()   { m.lock(); }
    void unlock() { m.unlock(); }
};

// работает как мьютекс
class SemaphoreLock {
    std::counting_semaphore<1> s{1};
public:
    void lock()   { s.acquire(); }
    void unlock() { s.release(); }
};

// флаги свободно занято
class SpinLock {
    std::atomic_flag flag = ATOMIC_FLAG_INIT; // Атомарный флаг 0 = свободно, 1 = занято
public:
    void lock() {
        while (flag.test_and_set(std::memory_order_acquire)) {
            // просто крутимся
        }
    }
    void unlock() {
        flag.clear(std::memory_order_release);
    }
};

// крутится, но уступает процессор 
class SpinWaitLock {
    std::atomic_flag flag = ATOMIC_FLAG_INIT;
public:
    void lock() {
        while (flag.test_and_set(std::memory_order_acquire)) {
            std::this_thread::yield(); // уступаем процессор
        }
    }
    void unlock() {
        flag.clear(std::memory_order_release);
    }
};

// мьютекс + позволяет ждать условия
class MonitorLock {
    std::mutex m;
    std::condition_variable cv; // Условная переменная (звонок)
    bool is_locked = false;
public:
    void lock() {
        std::unique_lock<std::mutex> lk(m);  // Захватываем внутренний мьютекс
    
        cv.wait(lk, [this] { return !is_locked; }); // Ждем пока is_locked не станет false
        is_locked = true;
    }
    void unlock() {
        std::lock_guard<std::mutex> lk(m); // Захватываем мьютекс для безопасности
        is_locked = false;
        cv.notify_one(); // будим один ожидающий поток
    }
};

// 
class MyBarrier {
    std::barrier<> b;
public:
    MyBarrier(int count) : b(count) {} // барьер на N потоков
    void sync() { b.arrive_and_wait(); } // Поток дошел и ждет остальных
};

// для демонстрации гонки
class NoLock {
public:
    void lock()   {}
    void unlock() {}
};