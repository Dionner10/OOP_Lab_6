#include <iostream>
#include <iomanip>
#include "GeometricMean.h"
#include "DynamicMatrix.h"
#include <windows.h>

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    try {
        // === Завдання 1 ===
        std::cout << "=== Завдання 1 ===\n";
        int intArr[] = {2, 8, 4};
        double doubleArr[] = {1.5, 2.5, 3.5, 4.5};

        std::cout << std::fixed << std::setprecision(4);
        std::cout << "Масив int {2, 8, 4}: "
                  << geometricMean(intArr, 3) << "\n";
        std::cout << "Масив double {1.5, 2.5, 3.5, 4.5}: "
                  << geometricMean(doubleArr, 4) << "\n\n";

        // === Завдання 2 ===
        std::cout << "=== Завдання 2 ===\n";
        std::size_t rows, cols;
        std::cout << "Введіть кількість рядків та стовпців: ";
        std::cin >> rows >> cols;

        DynamicMatrix<double> matrix(rows, cols);
        std::cout << "Введіть елементи матриці (" << rows * cols << " шт.):\n";
        std::cin >> matrix;

        std::cout << "\nПочаткова матриця:\n" << matrix;

        DynamicMatrix<double> byRows = matrix.copyByRows();
        std::cout << "\nКопія за рядками:\n" << byRows;

        DynamicMatrix<double> byCols = matrix.copyByCols();
        std::cout << "\nКопія за стовпцями:\n" << byCols;

        std::size_t rowIdx, colIdx;
        std::cout << "\nВведіть індекс рядка для копіювання (0.." << rows - 1 << "): ";
        std::cin >> rowIdx;
        std::cout << "Скопійований рядок:\n" << matrix.copyRow(rowIdx);

        std::cout << "\nВведіть індекс стовпця для копіювання (0.." << cols - 1 << "): ";
        std::cin >> colIdx;
        std::cout << "Скопійований стовпець:\n" << matrix.copyCol(colIdx);

        std::cout << "\nГоловна діагональ:\n" << matrix.copyMainDiagonal();
    }
    catch (const std::exception& ex) {
        std::cerr << "Помилка: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}