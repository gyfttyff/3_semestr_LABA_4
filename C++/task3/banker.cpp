#include "banker.h"
#include <iostream>

using namespace std;

BankerState initializeState() {
    BankerState state;
    state.processes = 5;
    state.resources = 3;

    // сколько ресурсов уже есть у каждого процесса
    state.allocation = {
        {0, 1, 0},  // P0
        {2, 0, 0},  // P1
        {3, 0, 2},  // P2
        {2, 1, 1},  // P3
        {0, 0, 2}   // P4
    };

    // максимальные потребности каждого процесса
    state.max_need = {
        {7, 5, 3},  // P0
        {3, 2, 2},  // P1
        {9, 0, 2},  // P2
        {2, 2, 2},  // P3
        {4, 3, 3}   // P4
    };

    // сколько ресурсов свободно
    state.available = {3, 3, 2};

    return state;
}

// Проверка безопасности системы
bool isSafe(const BankerState& state, std::vector<int>& safeSequence) {
    int P = state.processes;
    int R = state.resources;

    // Work виртуальные свободные ресурсы
    vector<int> work = state.available;

    // флаг завершения каждого процесса 
    vector<bool> finish(P, false);

    safeSequence.clear();

    // Пытаемся найти безопасную последовательность
    for (int count = 0; count < P; ++count) {
        bool found = false;

        // Ищем процесс, которому хватает ресурсов
        for (int i = 0; i < P; ++i) {
            if (!finish[i]) {
                // Проверяем, хватает ли ресурсов процессу i
                bool canFinish = true;
                for (int j = 0; j < R; ++j) {
                    int need = state.max_need[i][j] - state.allocation[i][j];
                    if (need > work[j]) {
                        canFinish = false;
                        break;
                    }
                }

                // Если ресурсов хватает
                if (canFinish) {
                    // Возвращаем ресурсы процесса в банк
                    for (int j = 0; j < R; ++j) {
                        work[j] += state.allocation[i][j];
                    }
                    finish[i] = true;
                    safeSequence.push_back(i); // Добавляем в безопастную последоватлеьность
                    found = true;
                    break;  // Начинаем поиск заново
                }
            }
        }

        // Если ни один процесс не может завершиться тупик
        if (!found) {
            return false;
        }
    }

    return true;
}

// Запрос ресурсов процессом
bool requestResources(BankerState& state, int pid, const std::vector<int>& request) {
    int R = state.resources;

    // запрос не превышает максимальные потребности
    for (int j = 0; j < R; ++j) {
        int need = state.max_need[pid][j] - state.allocation[pid][j];
        if (request[j] > need) {
            cout << "Ошибка: процесс P" << pid << " запрашивает больше, чем ему нужно максимум.\n";
            return false;
        }
    }

    // запрос не превышает доступные ресурсы
    for (int j = 0; j < R; ++j) {
        if (request[j] > state.available[j]) {
            cout << "Ошибка: недостаточно ресурсов. Процесс P" << pid << " должен ждать.\n";
            return false;
        }
    }

    // Пробное выделение ресурсов
    for (int j = 0; j < R; ++j) {
        state.available[j] -= request[j];
        state.allocation[pid][j] += request[j];
    }

    // Проверка безопасности после выделения
    vector<int> safeSeq;
    if (isSafe(state, safeSeq)) {
        cout << "Запрос процесса P" << pid << " одобрен. Безопасная последовательность: ";
        for (int i : safeSeq) {
            cout << "P" << i << " ";
        }
        cout << "\n";
        return true;
    } else {
        // возвращаем ресурсы обратно
        cout << "Запрос процесса P" << pid << " отклонён (приведёт к тупику). Откат...\n";
        for (int j = 0; j < R; ++j) {
            state.available[j] += request[j];
            state.allocation[pid][j] -= request[j];
        }
        return false;
    }
}

// Вывод состояния системы
void printState(const BankerState& state) {
    int P = state.processes;
    int R = state.resources;

    cout << "Состояние системы:\n";
    cout << "Processes: " << P << ", Resources: " << R << "\n\n";

    cout << "Allocation:\n";
    for (int i = 0; i < P; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cout << state.allocation[i][j] << " ";
        }
        cout << "\n";
    }

    cout << "\nMax:\n";
    for (int i = 0; i < P; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cout << state.max_need[i][j] << " ";
        }
        cout << "\n";
    }

    cout << "\nAvailable: ";
    for (int j = 0; j < R; ++j) {
        cout << state.available[j] << " ";
    }
    cout << "\n\n";

    
    cout << "Need (Max - Allocation):\n";
    for (int i = 0; i < P; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cout << state.max_need[i][j] - state.allocation[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}