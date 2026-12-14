#pragma once
#include <string>
#include <vector>

// Структура одного сотрудника
struct Employee {
    std::string name;       
    char gender;            
    int birth_year;         
    int birth_month;        
    int birth_day;          
    std::string grade;      // "junior", "middle", "senior"
};

// Структура для хранения статистики по грейду
struct GradeStats {
    long long total_age = 0;  // Сумма возрастов
    int count = 0;            // Количество сотрудников
};

// Функция обработки куска массива (для одного потока)
void processChunk(const std::vector<Employee>& data, size_t start, size_t end, 
                  GradeStats& j_stats, GradeStats& m_stats, GradeStats& s_stats);

// Функция генерации случайных данных
std::vector<Employee> generateData(size_t size);