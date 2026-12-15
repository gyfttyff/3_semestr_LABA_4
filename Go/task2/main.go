package main

import (
	"fmt"
	"sync"
	"time"
)

func main() {
	totalEmployees := 5000000 // сотрудников 5 млн.
	numThreads := 4           // 4 потока

	fmt.Println("Генерация данных...")
	data := generateData(totalEmployees)
	fmt.Println("Данные готовы.")

	// ОБЫЧНЫЙ ЗАПУСК

	// Точный секундомер
	startSeq := time.Now()

	// три пустые коробки с суммой возрастов и кол-ва людей
	seqJ, seqM, seqS := GradeStats{}, GradeStats{}, GradeStats{}

	processChunk(data, 0, len(data), &seqJ, &seqM, &seqS)

	endSeq := time.Now()
	timeSeq := endSeq.Sub(startSeq).Milliseconds()

	// ПАРАЛЛЕЛЬНЫЙ ЗАПУСК

	startPar := time.Now()

	// У каждой горутины своя личная коробка
	jStats := make([]GradeStats, numThreads)
	mStats := make([]GradeStats, numThreads)
	sStats := make([]GradeStats, numThreads)

	var wg sync.WaitGroup
	wg.Add(numThreads)

	chunkSize := len(data) / numThreads

	// Цикл создания горутин
	for i := 0; i < numThreads; i++ {
		startIdx := i * chunkSize
		endIdx := startIdx + chunkSize
		if i == numThreads-1 {
			endIdx = len(data)
		}

		go func(idx, s, e int) {
			defer wg.Done()
			processChunk(data, s, e, &jStats[idx], &mStats[idx], &sStats[idx])
		}(i, startIdx, endIdx)
	}

	wg.Wait()

	endPar := time.Now()
	timePar := endPar.Sub(startPar).Milliseconds()

	// Складываем личные результаты в общие
	parJ, parM, parS := GradeStats{}, GradeStats{}, GradeStats{}
	for i := 0; i < numThreads; i++ {
		parJ.TotalAge += jStats[i].TotalAge
		parJ.Count += jStats[i].Count
		parM.TotalAge += mStats[i].TotalAge
		parM.Count += mStats[i].Count
		parS.TotalAge += sStats[i].TotalAge
		parS.Count += sStats[i].Count
	}

	fmt.Println("\nРЕЗУЛЬТАТЫ")

	// обычный метод
	fmt.Println("\nПоследовательный расчет:")
	printGrade("Junior", seqJ)
	printGrade("Middle", seqM)
	printGrade("Senior", seqS)
	fmt.Printf("Время: %d мс\n", timeSeq)

	// многопоточный метод
	fmt.Printf("\nПараллельный расчет (%d потоков):\n", numThreads)
	printGrade("Junior", parJ)
	printGrade("Middle", parM)
	printGrade("Senior", parS)
	fmt.Printf("Время: %d мс\n", timePar)

	// проверка
	isOK := seqJ.TotalAge == parJ.TotalAge && seqJ.Count == parJ.Count &&
		seqM.TotalAge == parM.TotalAge && seqM.Count == parM.Count &&
		seqS.TotalAge == parS.TotalAge && seqS.Count == parS.Count

	if isOK {
		fmt.Println("\nРезультаты совпадают: ДА (УСПЕХ)")
	} else {
		fmt.Println("\nРезультаты совпадают: НЕТ (ОШИБКА)")
	}

	// ускорение
	if timePar > 0 {
		speedup := float64(timeSeq) / float64(timePar)
		fmt.Printf("Ускорение: x%.6f\n", speedup)
	}
}

func printGrade(name string, g GradeStats) {
	if g.Count > 0 {
		avg := float64(g.TotalAge) / float64(g.Count)
		fmt.Printf("%s: средний возраст = %.4f (всего: %d чел.)\n", name, avg, g.Count)
	} else {
		fmt.Printf("%s: нет данных\n", name)
	}
}