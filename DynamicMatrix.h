#ifndef DYNAMIC_MATRIX_H
#define DYNAMIC_MATRIX_H

#include <cstddef>
#include <iostream>

template <typename T>
class DynamicMatrix {
private:
    T** data;
    std::size_t rows;
    std::size_t cols;

    void allocate(std::size_t r, std::size_t c);
    void deallocate();

public:
    DynamicMatrix();
    DynamicMatrix(std::size_t r, std::size_t c);
    DynamicMatrix(const DynamicMatrix<T>& other);
    DynamicMatrix<T>& operator=(const DynamicMatrix<T>& other);
    ~DynamicMatrix();

    std::size_t getRows() const;
    std::size_t getCols() const;

    // Операції копіювання
    DynamicMatrix<T> copyByRows() const;
    DynamicMatrix<T> copyByCols() const;
    DynamicMatrix<T> copyRow(std::size_t rowIndex) const;
    DynamicMatrix<T> copyCol(std::size_t colIndex) const;
    DynamicMatrix<T> copyMainDiagonal() const;

    // Потокове введення і виведення
    template <typename U>
    friend std::istream& operator>>(std::istream& is, DynamicMatrix<U>& matrix);

    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const DynamicMatrix<U>& matrix);
};

#include "DynamicMatrix.tpp"

#endif // DYNAMIC_MATRIX_H