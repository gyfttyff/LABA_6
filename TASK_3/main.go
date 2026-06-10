package main

import "fmt"

func main() {
	fmt.Println("Запуск Задания 3 (LU-разложение, Go)...")
	n := 4
	A := [][]float64{
		{1.08, -0.04, 0.21, -1.16},
		{0.25, -1.23, 0.22, -0.09},
		{-0.21, 0.22, 0.80, -0.13},
		{0.15, -1.31, 0.06, -1.16},
	}
	b := []float64{-1.24, -1.16, 2.56, 1.08}

	L := make([][]float64, n)
	U := make([][]float64, n)
	for i := range L {
		L[i] = make([]float64, n)
		U[i] = make([]float64, n)
	}

	// 1. LU-разложение
	for i := 0; i < n; i++ {
		for k := i; k < n; k++ {
			var sum float64
			for j := 0; j < i; j++ { sum += L[i][j] * U[j][k] }
			U[i][k] = A[i][k] - sum
		}
		for k := i; k < n; k++ {
			if i == k { L[i][i] = 1.0 } 
			else {
				var sum float64
				for j := 0; j < i; j++ { sum += L[k][j] * U[j][i] }
				L[k][i] = (A[k][i] - sum) / U[i][i]
			}
		}
	}

	// 2. Прямой ход: L * y = b
	y := make([]float64, n)
	for i := 0; i < n; i++ {
		var sum float64
		for j := 0; j < i; j++ { sum += L[i][j] * y[j] }
		y[i] = (b[i] - sum) / L[i][i]
	}

	// 3. Обратный ход: U * x = y
	x := make([]float64, n)
	for i := n - 1; i >= 0; i-- {
		var sum float64
		for j := i + 1; j < n; j++ { sum += U[i][j] * x[j] }
		x[i] = (y[i] - sum) / U[i][i]
	}

	fmt.Println("Решение системы:")
	for i := 0; i < n; i++ {
		fmt.Printf("x%d = %.4f\n", i+1, x[i])
	}
}