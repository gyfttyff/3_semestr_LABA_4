#include "banker.h"
#include <iostream>
#include <vector>

using namespace std;

int main() {
    cout << "Задание 3: Алгоритм банкира\n\n";

    // Инициализация системы
    BankerState state = initializeState();

    // Вывод начального состояния
    printState(state);

    // Проверка безопасности начального состояния
    vector<int> safeSeq;
    cout << "Проверка безопасности начального состояния:\n";
    if (isSafe(state, safeSeq)) {
        cout << "Система в безопасном состоянии. Последовательность: ";
        for (int i : safeSeq) {
            cout << "P" << i << " ";
        }
        cout << "\n\n";
    } else {
        cout << "Система в небезопасном состоянии!\n\n";
    }

    cout << " Ввод запросов ресурсов \n";
    cout << "Введите номер процесса (0-" << state.processes - 1 
         << ") и три числа (ресурсы A, B, C).\n";
    cout << "Для выхода введите номер процесса -1.\n\n";

        while (true) {
        int pid;
        cout << "\nНомер процесса (или -1 для выхода): ";
        
        if (!(cin >> pid)) {
            if (cin.eof()) {
                cout << "\nКонец ввода. Завершение.\n";
                break;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка: введите число!\n";
            continue;
        }

        if (pid == -1) {
            cout << "Завершение программы.\n";
            break;
        }

        if (pid < 0 || pid >= state.processes) {
            cout << "Ошибка: процесс P" << pid << " не существует.\n";
            continue;
        }

        vector<int> request(state.resources);
        cout << "Введите запрос для P" << pid << " (" << state.resources << " чисел): ";
        
        bool input_ok = true;
        for (int j = 0; j < state.resources; ++j) {
            if (!(cin >> request[j])) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Ошибка: введите числа!\n";
                input_ok = false;
                break;
            }
        }
        if (!input_ok) continue;

        bool has_negative = false;
        for (int j = 0; j < state.resources; ++j) {
            if (request[j] < 0) has_negative = true;
        }
        if (has_negative) {
            cout << "Ошибка: отрицательные числа запрещены.\n";
            continue;
        }

        cout << "\nОбработка запроса P" << pid << " {";
        for (int j = 0; j < state.resources; ++j) {
            cout << request[j] << (j == state.resources - 1 ? "" : ", ");
        }
        cout << "} \n";

        bool result = requestResources(state, pid, request);

        if (result) {
            cout << "Результат: ЗАПРОС ОДОБРЕН.\n";
            cout << "Новое Available: ";
            for (int j = 0; j < state.resources; ++j) {
                cout << state.available[j] << " ";
            }
            cout << "\n";
        } else {
            cout << "Результат: ЗАПРОС ОТКЛОНЁН (откат).\n";
        }

        vector<int> newSafeSeq;
        if (isSafe(state, newSafeSeq)) {
            cout << "Текущее состояние: БЕЗОПАСНО. Последовательность: ";
            for (int i : newSafeSeq) {
                cout << "P" << i << " ";
            }
            cout << "\n";
        } else {
            cout << "Текущее состояние: НЕБЕЗОПАСНО!\n";
        }
    }
}