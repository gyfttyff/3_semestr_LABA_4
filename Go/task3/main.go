package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	fmt.Println("Задание 3: Алгоритм банкира (Go)\n")

	// Инициализация системы
	state := InitializeState()

	// Вывод начального состояния
	PrintState(state)

	// Проверка безопасности начального состояния
	safe, safeSeq := IsSafe(state)
	fmt.Println("Проверка безопасности начального состояния:")
	if safe {
		fmt.Print("Система в безопасном состоянии. Последовательность: ")
		for _, i := range safeSeq {
			fmt.Printf("P%d ", i)
		}
		fmt.Println("\n")
	} else {
		fmt.Println("Система в небезопасном состоянии!\n")
	}

	fmt.Println("Ввод запросов ресурсов")
	fmt.Printf("Введите номер процесса (0-%d) и %d чисел (ресурсы).\n", state.Processes-1, state.Resources)
	fmt.Println("Для выхода введите номер процесса -1.\n")

	scanner := bufio.NewScanner(os.Stdin)

	for {
		fmt.Print("\nНомер процесса (или -1 для выхода): ")

		if !scanner.Scan() {
			break
		}
		line := strings.TrimSpace(scanner.Text())
		if line == "" {
			continue
		}

		pid, err := strconv.Atoi(line)
		if err != nil {
			fmt.Println("Ошибка: введите число!")
			continue
		}

		if pid == -1 {
			fmt.Println("Завершение программы.")
			break
		}

		if pid < 0 || pid >= state.Processes {
			fmt.Printf("Ошибка: процесс P%d не существует.\n", pid)
			continue
		}

		request := make([]int, state.Resources)
		fmt.Printf("Введите запрос для P%d (%d чисел): ", pid, state.Resources)

		if !scanner.Scan() {
			break
		}
		parts := strings.Fields(scanner.Text())

		inputOK := true
		if len(parts) < state.Resources {
			fmt.Println("Ошибка: введите числа!")
			inputOK = false
		} else {
			for j := 0; j < state.Resources; j++ {
				v, err := strconv.Atoi(parts[j])
				if err != nil {
					fmt.Println("Ошибка: введите числа!")
					inputOK = false
					break
				}
				request[j] = v
			}
		}
		if !inputOK {
			continue
		}

		hasNegative := false
		for j := 0; j < state.Resources; j++ {
			if request[j] < 0 {
				hasNegative = true
			}
		}
		if hasNegative {
			fmt.Println("Ошибка: отрицательные числа запрещены.")
			continue
		}

		fmt.Printf("\nОбработка запроса P%d {", pid)
		for j := 0; j < state.Resources; j++ {
			if j > 0 {
				fmt.Print(", ")
			}
			fmt.Print(request[j])
		}
		fmt.Println("} ")

		result := RequestResources(&state, pid, request)

		if result {
			fmt.Println("Результат: ЗАПРОС ОДОБРЕН.")
			fmt.Print("Новое Available: ")
			for j := 0; j < state.Resources; j++ {
				fmt.Printf("%d ", state.Available[j])
			}
			fmt.Println()
		} else {
			fmt.Println("Результат: ЗАПРОС ОТКЛОНЁН (откат).")
		}

		newSafe, newSafeSeq := IsSafe(state)
		if newSafe {
			fmt.Print("Текущее состояние: БЕЗОПАСНО. Последовательность: ")
			for _, i := range newSafeSeq {
				fmt.Printf("P%d ", i)
			}
			fmt.Println()
		} else {
			fmt.Println("Текущее состояние: НЕБЕЗОПАСНО!")
		}
	}
}