package main

import "fmt"

// BankerState — состояние системы
type BankerState struct {
	Processes  int
	Resources  int
	Allocation [][]int
	MaxNeed    [][]int
	Available  []int
}

// InitializeState — инициализация состояния системы (интерактивный ввод)
func InitializeState() BankerState {
	var state BankerState

	fmt.Println("Настройка начального состояния системы")

	fmt.Print("Введите количество процессов (P): ")
	fmt.Scanln(&state.Processes)
	fmt.Print("Введите количество типов ресурсов (R): ")
	fmt.Scanln(&state.Resources)

	P := state.Processes
	R := state.Resources

	// Выделяем память под матрицы нужного размера
	state.Allocation = make([][]int, P)
	state.MaxNeed = make([][]int, P)
	state.Available = make([]int, R)

	for i := 0; i < P; i++ {
		state.Allocation[i] = make([]int, R)
		state.MaxNeed[i] = make([]int, R)
	}

	// Allocation (что уже есть)
	fmt.Printf("\nВведите матрицу Allocation (%d строк по %d чисел):\n", P, R)
	fmt.Println("(Пример: если P0 имеет 0, 1, 0 - введите '0 1 0' и нажмите Enter)")
	for i := 0; i < P; i++ {
		fmt.Printf("P%d: ", i)
		for j := 0; j < R; j++ {
			fmt.Scan(&state.Allocation[i][j])
		}
	}

	// Max (максимум)
	fmt.Printf("\nВведите матрицу Max (%d строк по %d чисел):\n", P, R)
	for i := 0; i < P; i++ {
		fmt.Printf("P%d: ", i)
		for j := 0; j < R; j++ {
			fmt.Scan(&state.MaxNeed[i][j])
		}
	}

	// Available (свободно)
	fmt.Printf("\nВведите вектор Available (%d чисел через пробел): ", R)
	for j := 0; j < R; j++ {
		fmt.Scan(&state.Available[j])
	}

	fmt.Println("\nСистема настроена!\n")
	return state
}

// IsSafe — проверка безопасности системы
// Возвращает true если система в безопасном состоянии
// safeSequence — безопасная последовательность завершения процессов
func IsSafe(state BankerState) (bool, []int) {
	P := state.Processes
	R := state.Resources

	// Work — виртуальные свободные ресурсы
	work := make([]int, R)
	copy(work, state.Available)

	// флаг завершения каждого процесса
	finish := make([]bool, P)

	var safeSequence []int

	// Пытаемся найти безопасную последовательность
	for count := 0; count < P; count++ {
		found := false

		// Ищем процесс, которому хватает ресурсов
		for i := 0; i < P; i++ {
			if !finish[i] {
				// Проверяем, хватает ли ресурсов процессу i
				canFinish := true
				for j := 0; j < R; j++ {
					need := state.MaxNeed[i][j] - state.Allocation[i][j]
					if need > work[j] {
						canFinish = false
						break
					}
				}

				// Если ресурсов хватает
				if canFinish {
					// Возвращаем ресурсы процесса в банк
					for j := 0; j < R; j++ {
						work[j] += state.Allocation[i][j]
					}
					finish[i] = true
					safeSequence = append(safeSequence, i)
					found = true
					break // Начинаем поиск заново
				}
			}
		}

		// Если ни один процесс не может завершиться — тупик
		if !found {
			return false, nil
		}
	}

	return true, safeSequence
}

// RequestResources — запрос ресурсов процессом
func RequestResources(state *BankerState, pid int, request []int) bool {
	R := state.Resources

	// запрос не превышает максимальные потребности
	for j := 0; j < R; j++ {
		need := state.MaxNeed[pid][j] - state.Allocation[pid][j]
		if request[j] > need {
			fmt.Printf("Ошибка: процесс P%d запрашивает больше, чем ему нужно максимум.\n", pid)
			return false
		}
	}

	// запрос не превышает доступные ресурсы
	for j := 0; j < R; j++ {
		if request[j] > state.Available[j] {
			fmt.Printf("Ошибка: недостаточно ресурсов. Процесс P%d должен ждать.\n", pid)
			return false
		}
	}

	// Пробное выделение ресурсов
	for j := 0; j < R; j++ {
		state.Available[j] -= request[j]
		state.Allocation[pid][j] += request[j]
	}

		// Проверка безопасности после выделения
	safe, safeSeq := IsSafe(*state)
	if safe {
		fmt.Printf("Запрос процесса P%d одобрен. Безопасная последовательность: ", pid)
		for _, i := range safeSeq {
			fmt.Printf("P%d ", i)
		}
		fmt.Println()
		return true
	} else {
		// возвращаем ресурсы обратно
		fmt.Printf("Запрос процесса P%d отклонён (приведёт к тупику). Откат...\n", pid)
		for j := 0; j < R; j++ {
			state.Available[j] += request[j]
			state.Allocation[pid][j] -= request[j]
		}
		return false
	}
}

// PrintState — вывод состояния системы
func PrintState(state BankerState) {
	P := state.Processes
	R := state.Resources

	fmt.Println("Состояние системы:")
	fmt.Printf("Processes: %d, Resources: %d\n\n", P, R)

	fmt.Println("Allocation:")
	for i := 0; i < P; i++ {
		fmt.Printf("P%d: ", i)
		for j := 0; j < R; j++ {
			fmt.Printf("%d ", state.Allocation[i][j])
		}
		fmt.Println()
	}

	fmt.Println("\nMax:")
	for i := 0; i < P; i++ {
		fmt.Printf("P%d: ", i)
		for j := 0; j < R; j++ {
			fmt.Printf("%d ", state.MaxNeed[i][j])
		}
		fmt.Println()
	}

	fmt.Print("\nAvailable: ")
	for j := 0; j < R; j++ {
		fmt.Printf("%d ", state.Available[j])
	}
	fmt.Println("\n")

	fmt.Println("Need (Max - Allocation):")
	for i := 0; i < P; i++ {
		fmt.Printf("P%d: ", i)
		for j := 0; j < R; j++ {
			fmt.Printf("%d ", state.MaxNeed[i][j]-state.Allocation[i][j])
		}
		fmt.Println()
	}
	fmt.Println()
}