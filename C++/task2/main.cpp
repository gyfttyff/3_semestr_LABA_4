#include <iostream>
#include <vector>
#include <thread>       
#include <chrono>       
#include "employees.h"   

int main() {
    size_t total_employees = 1000; // сотрудников 5 млн.
    int num_threads = 4;              //  4 потока 
    
    std::cout << "Генерация данных..." << std::endl;
    // сохранение списка в переменную data
    std::vector<Employee> data = generateData(total_employees);
    std::cout << "Данные готовы." << std::endl;

    // ОБЫЧНЫЙ ЗАПУСК 

    // Точный секундомер 
    auto start_seq = std::chrono::high_resolution_clock::now(); 
    
    // три пустые коробки с суммой возрастов и кол-ва людей для джунов, мидлов, сеньёров
    GradeStats seq_j, seq_m, seq_s;
    
    processChunk(data, 0, data.size(), seq_j, seq_m, seq_s);
    
    // время ФИНИШ
    auto end_seq = std::chrono::high_resolution_clock::now();
    // разница между финишем и стартом в миллисекундах

    std::chrono::duration<double> diff_seq = end_seq - start_seq;
    double time_seq = diff_seq.count();
   
    // ПАРАЛЛЕЛЬНЫЙ ЗАПУСК 
    
    auto start_par = std::chrono::high_resolution_clock::now(); // Старт секундомера для параллельного режима

   // У каждого потока  своя личная коробка
    std::vector<GradeStats> j_stats(num_threads); // 4 коробки для джунов
    std::vector<GradeStats> m_stats(num_threads); // 4 коробки для мидлов
    std::vector<GradeStats> s_stats(num_threads); // 4 коробки для сеньоров
    
    // Создаем пустой список, куда будем складывать сами потоки (рабочих)
    std::vector<std::thread> threads;

    size_t chunk_size = data.size() / num_threads; 

    // Цикл создания потоков
    for (int i = 0; i < num_threads; ++i) {
        // Вычисляем, с какого индекса начинает этот поток
        size_t start_idx = i * chunk_size;
        
    
        // для последнего потока (i == 3) мы стконец data.size(), 
        // чтобы захватить хвост, если число не делится на 4 потока нацело
        size_t end_idx = (i == num_threads - 1) ? data.size() : start_idx + chunk_size;

        // ЗАПУСК ПОТОКА
        // emplace_back создает новый поток и сразу добавляет его в вектор threads
        // Аргументы, которые мы передаем в функцию processChunk:
        // processChunk имя функции, которую поток должен выполнить
        // std::cref(data) ссылка cref = const reference, читать можно, менять нельзя
        // start_idx, end_idx  границы куска для этого конкретного потока
        threads.emplace_back(processChunk, std::cref(data), start_idx, end_idx, 
                             std::ref(j_stats[i]), std::ref(m_stats[i]), std::ref(s_stats[i]));
    }


    for (auto& t : threads) {
        t.join(); // стоим и ждём пока поток не завершится
    }
    // все 4 потока дописали свои коробки

    
    GradeStats par_j, par_m, par_s;
    
    // складываем личные результаты в общие
    for (int i = 0; i < num_threads; ++i) {
        par_j.total_age += j_stats[i].total_age;
        par_j.count += j_stats[i].count;

        par_m.total_age += m_stats[i].total_age;
        par_m.count += m_stats[i].count;
        
        par_s.total_age += s_stats[i].total_age;
        par_s.count += s_stats[i].count;
    }

    auto end_par = std::chrono::high_resolution_clock::now(); // Финиш секундомера
    std::chrono::duration<double> diff_par = end_par - start_par;
    double time_par = diff_par.count();

    
    std::cout << "\nРЕЗУЛЬТАТЫ " << std::endl;
   
    
    // обычный метод
    std::cout << "\nПоследовательный расчет:" << std::endl;
    
    // Для Junior
    if (seq_j.count > 0) {
        // на 1.0, чтобы компилятор сделал деление дробным 
        double avg = (seq_j.total_age * 1.0) / seq_j.count;
        std::cout << "Junior: средний возраст = " << avg << " (всего: " << seq_j.count << " чел.)" << std::endl;
    } else {
        std::cout << "Junior: нет данных" << std::endl;
    }
    // Для Middle
    if (seq_m.count > 0) {
        double avg = (seq_m.total_age * 1.0) / seq_m.count;
        std::cout << "Middle: средний возраст = " << avg << " (всего: " << seq_m.count << " чел.)" << std::endl;
    } else {
        std::cout << "Middle: нет данных" << std::endl;
    }
    // Для Senior
    if (seq_s.count > 0) {
        double avg = (seq_s.total_age * 1.0) / seq_s.count;
        std::cout << "Senior: средний возраст = " << avg << " (всего: " << seq_s.count << " чел.)" << std::endl;
    } else {
        std::cout << "Senior: нет данных" << std::endl;
    }
    std::cout << "Время: " << time_seq << " мс" << std::endl;

    // многопоточный метод 
    std::cout << "\nПараллельный расчет (" << num_threads << " потоков):" << std::endl;
    
    if (par_j.count > 0) {
        double avg = (par_j.total_age * 1.0) / par_j.count;
        std::cout << "Junior: средний возраст = " << avg << " (всего: " << par_j.count << " чел.)" << std::endl;
    } else {
        std::cout << "Junior: нет данных" << std::endl;
    }
    if (par_m.count > 0) {
        double avg = (par_m.total_age * 1.0) / par_m.count;
        std::cout << "Middle: средний возраст = " << avg << " (всего: " << par_m.count << " чел.)" << std::endl;
    } else {
        std::cout << "Middle: нет данных" << std::endl;
    }
    if (par_s.count > 0) {
        double avg = (par_s.total_age * 1.0) / par_s.count;
        std::cout << "Senior: средний возраст = " << avg << " (всего: " << par_s.count << " чел.)" << std::endl;
    } else {
        std::cout << "Senior: нет данных" << std::endl;
    }
    std::cout << "Время: " << time_par << " мс" << std::endl;

    // проверка
    bool is_ok = true; 
    
    if (seq_j.total_age != par_j.total_age || seq_j.count != par_j.count) {
        is_ok = false; 
    }
    if (seq_m.total_age != par_m.total_age || seq_m.count != par_m.count) {
        is_ok = false;
    }
    if (seq_s.total_age != par_s.total_age || seq_s.count != par_s.count) {
        is_ok = false;
    }
                 
    if (is_ok) {
        std::cout << "\nРезультаты совпадают: ДА (УСПЕХ)" << std::endl;
    } else {
        std::cout << "\nРезультаты совпадают: НЕТ (ОШИБКА)" << std::endl;
    }
    
    // ускорение
    if (time_par > 0) { 
        double speedup = (time_seq * 1.0) / time_par;
        std::cout << "Ускорение: x" << speedup << std::endl;
    }

    return 0;
}
