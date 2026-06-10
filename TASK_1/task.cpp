#include "task.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

void print_matrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        for (int val : row) cout << setw(4) << val << " ";
        cout << "\n";
    }
    cout << "\n";
}

void run_task1(const int N){
    srand(time(nullptr));
    cout << "=== ПОДЗАДАЧА 1.1 ===\n";
    vector<vector<int>> matrix1(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            matrix1[i][j] = rand() % 101;

    cout << "Исходная матрица N x N:\n";
    print_matrix(matrix1);

    // Динамический массив 2 x N
    vector<vector<int>> diagonals(2, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        diagonals[0][i] = matrix1[i][i];
        diagonals[1][i] = matrix1[i][N - 1 - i]; ;
    }

    cout << "ДО сортировки:\nГлавная: "; for(int x : diagonals[0]) cout << x << " "; cout << "\n";
    cout << "Побочная: "; for(int x : diagonals[1]) cout << x << " "; cout << "\n"; 

    sort(diagonals[0].begin(), diagonals[0].end());
    sort(diagonals[1].begin(), diagonals[1].end(), greater<int>()); // greater<int>() переворачивает правило: сортирует от большего к меньшему

    cout << "ПОСЛЕ сортировки:\nГлавная: "; for(int x : diagonals[0]) cout << x << " "; cout << "\n";
    cout << "Побочная: "; for(int x : diagonals[1]) cout << x << " "; cout << "\n\n";
}

void run_task2(const int M){  
    srand(time(nullptr));
    cout << "=== ПОДЗАДАЧА 1.2 ===\n";
    vector<vector<int>> matrix2(M, vector<int>(M));
    vector<int> all_elements;
    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < M; ++j) {
            matrix2[i][j] = 10 + rand() % 91;
            all_elements.push_back(matrix2[i][j]);
        }
    }
    cout << "Исходная матрица M x M:\n";
    print_matrix(matrix2);

    sort(all_elements.begin(), all_elements.end());
    int max_val = all_elements.back();
    int min_val = all_elements[0];
    int second_min = min_val;
    for (int val : all_elements) {
        if (val > min_val) { second_min = val; break; }
    }
    
    int diff = max_val - second_min;
    cout << "Макс: " << max_val << ", Второй мин: " << second_min << ", Разность: " << diff << "\n";

    for (int i = 0; i < M; ++i) {
        matrix2[i][i] = diff;
        matrix2[i][M - 1 - i] = diff;
    }
    cout << "После замены диагоналей:\n";
    print_matrix(matrix2);
}

void run_task3(const int K){
    srand(time(nullptr));
    cout << "=== ПОДЗАДАЧА 1.3 ===\n";
    vector<vector<int>> matrix3(K, vector<int>(K));
    for (int i = 0; i < K; ++i)
        for (int j = 0; j < K; ++j)
            matrix3[i][j] = 1 + rand() % 9;

    cout << "До поворота:\n";
    print_matrix(matrix3);

    // Поворот на 90 градусов без доп. памяти
    for (int i = 0; i < K; ++i)
        for (int j = i + 1; j < K; ++j)
            swap(matrix3[i][j], matrix3[j][i]);
    
    for (int i = 0; i < K; ++i)
        reverse(matrix3[i].begin(), matrix3[i].end());

    cout << "После поворота на 90 градусов:\n";
    print_matrix(matrix3);
}