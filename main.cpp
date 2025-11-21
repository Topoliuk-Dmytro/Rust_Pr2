#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>
#include <vector>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#include <unistd.h>
#endif

// Клас для матриці 3x3
class Matrix3x3 {
private:
    double data[3][3];

public:
    // Генерація випадкової матриці
    Matrix3x3() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 20);
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                data[i][j] = dis(gen);
            }
        }
    }
    
    // Вивід матриці
    void print() const {
        std::cout << "\nМатриця 3x3:\n";
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                std::cout << std::setw(8) << std::fixed << std::setprecision(2) << data[i][j] << " ";
            }
            std::cout << "\n";
        }
    }
    
    // Отримання елемента матриці
    double get(int row, int col) const {
        return data[row][col];
    }
    
    // Обчислення мінора для елемента (row, col)
    double calculateMinor(int row, int col) const {
        // Створюємо допоміжну матрицю 2x2 без рядка row та стовпчика col
        double minorMatrix[2][2];
        int mi = 0;
        
        for (int i = 0; i < 3; i++) {
            if (i == row) {
                continue;
            }
            int mj = 0;
            for (int j = 0; j < 3; j++) {
                if (j == col) {
                    continue;
                }
                minorMatrix[mi][mj] = data[i][j];
                mj++;
            }
            mi++;
        }
        
        // Обчислюємо визначник матриці 2x2
        // det = a*d - b*c
        return minorMatrix[0][0] * minorMatrix[1][1] - minorMatrix[0][1] * minorMatrix[1][0];
    }
};

// Вимірювання використаної пам'яті
size_t getMemoryUsage() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize;
    }
    return 0;
#else
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
        return usage.ru_maxrss * 1024; // Конвертуємо з KB в байти
    }
    return 0;
#endif
}

int main() {
    std::cout << "=== Обчислення мінора матриці 3x3 ===\n";
    
    // Генерація матриці
    std::cout << "\nГенерація матриці...\n";
    Matrix3x3 matrix;
    matrix.print();
    
    // Введення координат від користувача
    std::cout << "\nВведіть рядок (0-2) та стовпчик (0-2) для обчислення мінора:\n";
    
    int row, col;
    std::cout << "Рядок: ";
    std::cin >> row;
    
    std::cout << "Стовпчик: ";
    std::cin >> col;
    
    if (row < 0 || row > 2 || col < 0 || col > 2) {
        std::cout << "Помилка: індекси повинні бути від 0 до 2\n";
        return 1;
    }
    
    std::cout << "\nЕлемент матриці [" << row << ", " << col << "] = " 
              << std::fixed << std::setprecision(2) << matrix.get(row, col) << "\n";
    
    // Вимірювання часу виконання
    auto start_time = std::chrono::high_resolution_clock::now();
    
    // Обчислення мінора
    double minor = matrix.calculateMinor(row, col);
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time);
    double elapsed_seconds = duration.count() / 1e9;
    
    // Вимірювання пам'яті
    size_t memory_usage = getMemoryUsage();
    size_t struct_size = sizeof(Matrix3x3);
    
    // Вивід результатів
    std::cout << "\n=== Результати ===\n";
    std::cout << "Мінор M[" << row << ", " << col << "] = " 
              << std::fixed << std::setprecision(2) << minor << "\n";
    std::cout << "Час виконання: " << std::scientific << std::setprecision(9) 
              << elapsed_seconds << " секунд\n";
    std::cout << "Використано пам'яті (розмір структури): " << struct_size << " байт\n";
    std::cout << "Використано пам'яті (процес): " << memory_usage << " байт\n";
    
    // Алгебраїчне доповнення
    double algebraic_complement = ((row + col) % 2 == 0) ? minor : -minor;
    std::cout << "\nАлгебраїчне доповнення A[" << row << ", " << col << "] = " 
              << std::fixed << std::setprecision(2) << algebraic_complement << "\n";
    
    return 0;
}

