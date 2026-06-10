#include "task.h"
#include <iostream>

int main() {
    
    int N, M, K;

    while (N <= 6 || M <= 5 || K < 3){

        std::cout << "\n";
        std::cout <<"Размер NxN для 1-ой матрицы (N > 6): ";
        std::cin >> N;
        std::cout << "\n";

        if (N <= 6) { std::cout << "ОШИБКА! N должно быть > 6!"<<"\n"; continue;}

        std::cout << std::endl <<"Размер MxM для 2-ой матрицы (M > 5): ";
        std::cin >> M;
        std::cout << "\n";

        if (M <= 5) { std::cout << "ОШИБКА! M должно быть > 5!"<<"\n"; continue;}

        std::cout << std::endl <<"Размер KxK для 3-ей матрицы (K >= 3): ";
        std::cin >> K;
        std::cout << "\n";

        if (K < 5) { std::cout << "ОШИБКА! K должно быть >= 3!"<<"\n"; continue;}

    }

    run_task1(N);
    run_task2(M);
    run_task3(K);

    return 0;
}