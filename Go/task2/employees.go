package main

import (
	"math/rand"
	"strconv"
)

type Employee struct {
	Name    string
	Gender  byte
	BirthY  int
	BirthM  int
	BirthD  int
	Grade   string
}

// GradeStats — структура для хранения статистики по грейду
type GradeStats struct {
	TotalAge int64
	Count    int
}

// processChunk — функция обработки куска массива (для одной горутины)
func processChunk(data []Employee, start, end int, jStats, mStats, sStats *GradeStats) {
	cy, cm, cd := 2026, 12, 14

	for i := start; i < end; i++ {
		// Считаем возраст
		age := cy - data[i].BirthY
		if cm < data[i].BirthM || (cm == data[i].BirthM && cd < data[i].BirthD) {
			age-- // Если день рождения ещё не наступил в этом году
		}

		// Распределяем по грейдам
		switch data[i].Grade {
		case "junior":
			jStats.TotalAge += int64(age)
			jStats.Count++
		case "middle":
			mStats.TotalAge += int64(age)
			mStats.Count++
		case "senior":
			sStats.TotalAge += int64(age)
			sStats.Count++
		}
	}
}

// generateData — функция генерации случайных данных
func generateData(size int) []Employee {
	data := make([]Employee, size)
	rng := rand.New(rand.NewSource(42))

	grades := []string{"junior", "middle", "senior"}

	for i := 0; i < size; i++ {
		data[i] = Employee{
			Name:   "Employee_" + strconv.Itoa(i),
			Gender: 'M',
			BirthY: 1970 + rng.Intn(36),
			BirthM: 1 + rng.Intn(12),
			BirthD: 1 + rng.Intn(28),
			Grade:  grades[rng.Intn(3)],
		}
		if rng.Intn(2) == 0 {
			data[i].Gender = 'F'
		}
	}
	return data
}