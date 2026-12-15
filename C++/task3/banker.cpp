#include "banker.h"
#include <iostream>

using namespace std;

BankerState initializeState() {
    BankerState state;
    
    cout << "Настройка начального состояния системы\n";
    
    // Вводим размеры
    cout << "Введите количество процессов (P): ";
    cin >> state.processes;
    cout << "Введите количество типов ресурсов (R): ";
    cin >> state.resources;

    int P = state.processes;
    int R = state.resources;

    // Выделяем память под матрицы нужного размера
    state.allocation.resize(P, vector<int>(R));
    state.max_need.resize(P, vector<int>(R));
    state.available.resize(R);

    // Allocation (что уже есть)
    cout << "\nВведите матрицу Allocation (" << P << " строк по " << R << " чисел):\n";
    cout << "(Пример: если P0 имеет 0, 1, 0 - введите '0 1 0' и нажмите Enter)\n";
    for (int i = 0; i < P; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cin >> state.allocation[i][j];
        }
    }

    // Max (максимум)
    cout << "\nВведите матрицу Max (" << P << " строк по " << R << " чисел):\n";
    for (int i = 0; i < P; ++i) {
        cout << "P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cin >> state.max_need[i][j];
        }
    }

    // Available (свободно)
    cout << "\nВведите вектор Available (" << R << " чисел через пробел): ";
    for (int j = 0; j < R; ++j) {
        cin >> state.available[j];
    }

    cout << "\nСистема настроена!\n\n";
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