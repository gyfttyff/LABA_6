package main // Говорим, что это главная программа

import (
	"fmt"  // Библиотека для ввода-вывода (как iostream в C++)
	"math" // Библиотека для математики (как cmath в C++)
)

// Функция, которая считает ходы до конкретной идеальной картинки
func countMoves(board [][]int, target [][]int) int {
	rows := len(board)    // Сколько строк в доске (len = длина)
	cols := len(board[0]) // Сколько столбцов в доске

	// Сюда будем складывать координаты ошибок
	var badRows []int // Строки, где ошибки (пустой список)
	var badCols []int // Столбцы, где ошибки (пустой список)

	// 1. Ищем все ошибки
	for i := 0; i < rows; i++ {     // Проходим по каждой строке
		for j := 0; j < cols; j++ { // Проходим по каждому столбцу
			if board[i][j] != target[i][j] { // Если монета не совпадает с идеалом
				badRows = append(badRows, i) // Запоминаем номер строки ошибки
				badCols = append(badCols, j) // Запоминаем номер столбца ошибки
			}
		}
	}

	// 2. Если ошибок нечетное количество — возвращаем -1 (невозможно)
	if len(badRows)%2 != 0 {
		return -1
	}

	// 3. Считаем ходы
	totalMoves := 0 // Общий счетчик ходов, пока 0

	// Берем ошибки по парам: 0-ю с 1-й, 2-ю с 3-й и т.д.
	for k := 0; k < len(badRows); k += 2 {
		// Координаты первой ошибки в паре
		r1 := badRows[k]
		c1 := badCols[k]

		// Координаты второй ошибки в паре
		r2 := badRows[k+1]
		c2 := badCols[k+1]

		// Считаем расстояние между ними (сколько шагов по вертикали + по горизонтали)
		// В Go функция Abs работает только с float64, поэтому конвертируем
		distance := int(math.Abs(float64(r1-r2))) + int(math.Abs(float64(c1-c2)))

		// Прибавляем к общему счетчику
		totalMoves += distance
	}

	return totalMoves // Возвращаем результат
}

// Функция, которая рисует идеальную шахматку
func makeChess(rows, cols int, startWithZero bool) [][]int {
	// Создаем пустую доску размером rows x cols
	pattern := make([][]int, rows) // Создаем срез из rows элементов
	for i := range pattern {
		pattern[i] = make([]int, cols) // Каждая строка — это срез из cols элементов
	}

	for i := 0; i < rows; i++ {
		for j := 0; j < cols; j++ {
			if startWithZero {
				pattern[i][j] = (i + j) % 2 // Формула чередования 0 и 1
			} else {
				pattern[i][j] = 1 - (i+j)%2 // Инверсия (1 и 0)
			}
		}
	}
	return pattern // Отдаем готовую доску
}

func main() {
	var N, M int

	fmt.Print("\nВведите кол-во строк в матрице: ")
	fmt.Scan(&N) // &N означает "адрес переменной N" (как указатель)

	fmt.Print("\nВведите кол-во столбцов в матрице: ")
	fmt.Scan(&M)

	// Наша исходная доска
	board := make([][]int, N) // Создаем срез из N строк
	for i := range board {
		board[i] = make([]int, M) // Каждая строка — срез из M элементов
	}

	fmt.Println("\nВведите исходную доску:")
	for i := 0; i < N; i++ {
		for j := 0; j < M; j++ {
			fmt.Scan(&board[i][j]) // Вводим число прямо в ячейку доски
		}
	}
	fmt.Println("\n")

	// Создаем две идеальные шахматки
	target1 := makeChess(N, M, true)  // 0 1 0 1
	target2 := makeChess(N, M, false) // 1 0 1 0

	// Считаем ходы для каждой
	moves1 := countMoves(board, target1)
	moves2 := countMoves(board, target2)

	fmt.Printf("Ходов для шахматки 0101: %d\n", moves1)
	fmt.Printf("Ходов для шахматки 1010: %d\n", moves2)

	// Выбираем минимум
	answer := -1
	if moves1 != -1 && moves2 != -1 {
		// В Go нет тернарного оператора ? :, поэтому пишем через if-else
		if moves1 < moves2 {
			answer = moves1
		} else {
			answer = moves2
		}
	} else if moves1 != -1 {
		answer = moves1
	} else if moves2 != -1 {
		answer = moves2
	}

	fmt.Printf("\nИТОГ: Минимум ходов = %d\n", answer)
}