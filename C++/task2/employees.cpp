#include "employees.h"
#include <random>

// Функция обработки куска массива
void processChunk(const std::vector<Employee>& data, size_t start, size_t end, 
                  GradeStats& j_stats, GradeStats& m_stats, GradeStats& s_stats) {
    // Фиксированная дата для расчёта возраста
    int cy = 2026, cm = 12, cd = 14;

    for (size_t i = start; i < end; ++i) {
        // Считаем возраст
        int age = cy - data[i].birth_year;
        if (cm < data[i].birth_month || (cm == data[i].birth_month && cd < data[i].birth_day)) {
            age--;  // Если день рождения ещё не наступил в этом году
        }
        
        // Распределяем по грейдам
        if (data[i].grade == "junior") {
            j_stats.total_age += age;
            j_stats.count++;
        } else if (data[i].grade == "middle") {
            m_stats.total_age += age;
            m_stats.count++;
        } else if (data[i].grade == "senior") {
            s_stats.total_age += age;
            s_stats.count++;
        }
    }
}

// Функция генерации случайных данных
std::vector<Employee> generateData(size_t size) {
    std::vector<Employee> data(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Диапазоны для случайных чисел
    std::uniform_int_distribution<> year_dist(1970, 2005);
    std::uniform_int_distribution<> month_dist(1, 12);
    std::uniform_int_distribution<> day_dist(1, 28);
    std::uniform_int_distribution<> grade_dist(0, 2);
    
    std::vector<std::string> grades = {"junior", "middle", "senior"};

    for (size_t i = 0; i < size; ++i) {
        data[i].name = "Employee_" + std::to_string(i);
        data[i].gender = (gen() % 2 == 0) ? 'M' : 'F';
        data[i].birth_year = year_dist(gen);
        data[i].birth_month = month_dist(gen);
        data[i].birth_day = day_dist(gen);
        data[i].grade = grades[grade_dist(gen)];
    }
    return data;
}