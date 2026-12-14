#pragma once

#include <vector>

// состояния системы
struct BankerState {
    int processes;              // Количество процессов
    int resources;              // Количество типов ресурсов
    std::vector<std::vector<int>> allocation;  // Сколько ресурсов уже выдано
    std::vector<std::vector<int>> max_need;    // Максимальные потребности
    std::vector<int> available;                // Сколько ресурсов свободно
};

// Инициализация состояния системы 
BankerState initializeState();

// Проверка безопасности системы
// Возвращает true если система в безопасном состоянии
// safeSequence безопасная последовательность завершения процессов
bool isSafe(const BankerState& state, std::vector<int>& safeSequence);

// Запрос ресурсов процессом
bool requestResources(BankerState& state, int pid, const std::vector<int>& request);

// Вывод состояния системы на экран
void printState(const BankerState& state);