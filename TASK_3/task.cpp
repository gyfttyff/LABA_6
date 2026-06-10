#include "task.h"
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void run_task() {
    int n = 4; // Размер системы 4x4
    // Данные из таблицы 3.1 для Варианта 3: M=1.08, N=0.22, P=-1.16
    vector<vector<double>> A = {
        { 1.08, -0.04,  0.21, -1.16},
        { 0.25, -1.23,  0.22, -0.09},
        {-0.21,  0.22,  0.80, -0.13},
        { 0.15, -1.31,  0.06, -1.16}
    };
    vector<double> b = {-1.24, -1.16, 2.56, 1.08}; // Вектор свободных членов (правая часть уравнений, буква b)

    // Создаем пустые матрицы L и U, заполненные нулями
    vector<vector<double>> L(n, vector<double>(n, 0.0));
    vector<vector<double>> U(n, vector<double>(n, 0.0));

    // 1. LU-разложение (алгоритм Дулитла)
    for (int i = 0; i < n; i++) {
   
    // Формула: u_ij = a_ij - Σ(k=1 до i-1) l_ik * u_kj
   
    for (int j = i; j < n; j++) {  // j - это номер столбца 
        double sum = 0;
        
        // Вот эта сумма: Σ(k=1 до i-1) l_ik * u_kj
        // В коде: k идет от 0 до i-1 
        for (int k = 0; k < i; k++) {
            // l_ik * u_kj из формулы
            sum += L[i][k] * U[k][j];
        }
        
        // u_ij = a_ij - sum
        U[i][j] = A[i][j] - sum;
    }
    
    
    // Формула: l_ij = (a_ij - Σ(k=1 до j-1) l_ik * u_kj) / u_jj
    
    for (int j = i; j < n; j++) {  // j - номер строки (для столбца i)
        if (i == j) {
            // На главной диагонали всегда 1
            L[i][i] = 1.0;
        } else {
            double sum = 0;
            
            // Вот эта сумма: Σ(k=1 до j-1) l_ik * u_kj
            // В коде: k идет от 0 до i-1 (потому что j в формуле = i в коде)
            for (int k = 0; k < i; k++) {
                // l_ik * u_kj из формулы
                sum += L[j][k] * U[k][i];
            }
            
            // l_ij = (a_ij - sum) / u_jj
            // u_jj в формуле = U[i][i] в коде
            L[j][i] = (A[j][i] - sum) / U[i][i];
        }
    }
}

    // 2. Прямой ход: решаем L * y = b, находим промежуточный вектор y
    vector<double> y(n);
    for (int i = 0; i < n; i++) {
        double sum = 0;
        for (int j = 0; j < i; j++) sum += L[i][j] * y[j];
        y[i] = (b[i] - sum) / L[i][i];
    }

    // 3. Обратный ход: решаем U * x = y, находим итоговые ответы x
    vector<double> x(n);
    for (int i = n - 1; i >= 0; i--) { // Идем снизу вверх
        double sum = 0;
        for (int j = i + 1; j < n; j++) sum += U[i][j] * x[j];
        x[i] = (y[i] - sum) / U[i][i];
    }

    cout << "Решение системы (LU-разложение, C++):\n";
    for (int i = 0; i < n; i++) {
        cout << "x" << i + 1 << " = " << fixed << setprecision(4) << x[i] << "\n";
    }
}