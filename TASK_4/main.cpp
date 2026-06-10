#include <iostream> 
#include <vector>   
#include <cmath>   

using namespace std; 

// Функция, которая считает ходы до конкретной идеальной картинки
int countMoves(vector<vector<int>> board, vector<vector<int>> target) {
    int rows = board.size();    
    int cols = board[0].size();


    vector<int> badRows; // Строки, где ошибки
    vector<int> badCols; // Столбцы, где ошибки

    // 1. Ищем все ошибки
    for (int i = 0; i < rows; i++) {       
        for (int j = 0; j < cols; j++) {   
            if (board[i][j] != target[i][j]) { 
                badRows.push_back(i);      
                badCols.push_back(j);     
            }
        }
    }

    // 2. Если ошибок нечетное количество — возвращаем -1 (невозможно)
    if (badRows.size() % 2 != 0) {
        return -1;
    }

    // 3. Считаем ходы
    int totalMoves = 0; // Общий счетчик ходов, пока 0
    
    // Берем ошибки по парам: 0-ю с 1-й, 2-ю с 3-й и т.д.
    for (int k = 0; k < badRows.size(); k += 2) {
        // Координаты первой ошибки в паре
        int r1 = badRows[k];
        int c1 = badCols[k];
        
        // Координаты второй ошибки в паре
        int r2 = badRows[k + 1];
        int c2 = badCols[k + 1];

        // Считаем расстояние между ними (сколько шагов по вертикали + по горизонтали)
        int distance = abs(r1 - r2) + abs(c1 - c2);
        
        // Прибавляем к общему счетчику
        totalMoves += distance;
    }

    return totalMoves; 
}

// Функция, которая рисует идеальную шахматку
vector<vector<int>> makeChess(int rows, int cols, bool startWithZero) {
    vector<vector<int>> pattern(rows, vector<int>(cols)); // Создаем пустую доску
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (startWithZero) {
                pattern[i][j] = (i + j) % 2; // Формула чередования 0 и 1
            } else {
                pattern[i][j] = 1 - (i + j) % 2; // Инверсия (1 и 0)
            }
        }
    }
    return pattern; 

int main() {
    

    int N, M;

    cout << "\nВведите кол-во строк в матрице: ";
    cin >> N; 
    cout << "\nВведите кол-во столбцов в матрице: ";
    cin >> M; 
    
    vector<vector<int>> board (N, vector<int> (M)); 


    cout << "\nВведите исходную доску:\n";
    for (auto& row : board) {       
        for (int& cell : row) { 
            cin >> cell;            
        }
    }
    cout << "\n\n";


    // Создаем две идеальные шахматки
    vector<vector<int>> target1 = makeChess(N, M, true);  // 0 1 0 1
    vector<vector<int>> target2 = makeChess(N, M, false); // 1 0 1 0

    // Считаем ходы для каждой
    int moves1 = countMoves(board, target1);
    int moves2 = countMoves(board, target2);

    cout << "Ходов для шахматки 0101: " << moves1 << "\n";
    cout << "Ходов для шахматки 1010: " << moves2 << "\n";

    // Выбираем минимум
    int answer = -1;
    if (moves1 != -1 && moves2 != -1) {
        answer = (moves1 < moves2) ? moves1 : moves2;
    } else if (moves1 != -1) {
        answer = moves1;
    } else if (moves2 != -1) {
        answer = moves2;
    }

    cout << "\nИТОГ: Минимум ходов = " << answer << "\n";

    return 0;
}