#ifndef DYNAMIC_MATRIX_TPP
#define DYNAMIC_MATRIX_TPP

#include <algorithm>
#include <iomanip>
#include <stdexcept>

template <typename T>
void DynamicMatrix<T>::allocate(std::size_t r, std::size_t c) {
    rows = r;
    cols = c;
    if (rows == 0 || cols == 0) {
        data = nullptr;
        rows = 0;
        cols = 0;
        return;
    }

    data = new T*[rows];
    for (std::size_t i = 0; i < rows; ++i) {
        data[i] = new T[cols]{};
    }
}

template <typename T>
void DynamicMatrix<T>::deallocate() {
    if (data != nullptr) {
        for (std::size_t i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
        data = nullptr;
    }
    rows = 0;
    cols = 0;
}

template <typename T>
DynamicMatrix<T>::DynamicMatrix() : data(nullptr), rows(0), cols(0) {}

template <typename T>
DynamicMatrix<T>::DynamicMatrix(std::size_t r, std::size_t c) : data(nullptr), rows(0), cols(0) {
    allocate(r, c);
}

template <typename T>
DynamicMatrix<T>::DynamicMatrix(const DynamicMatrix<T>& other) : data(nullptr), rows(0), cols(0) {
    allocate(other.rows, other.cols);
    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t j = 0; j < cols; ++j) {
            data[i][j] = other.data[i][j];
        }
    }
}

template <typename T>
DynamicMatrix<T>& DynamicMatrix<T>::operator=(const DynamicMatrix<T>& other) {
    if (this != &other) {
        deallocate();
        allocate(other.rows, other.cols);
        for (std::size_t i = 0; i < rows; ++i) {
            for (std::size_t j = 0; j < cols; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }
    return *this;
}

template <typename T>
DynamicMatrix<T>::~DynamicMatrix() {
    deallocate();
}

template <typename T>
std::size_t DynamicMatrix<T>::getRows() const {
    return rows;
}

template <typename T>
std::size_t DynamicMatrix<T>::getCols() const {
    return cols;
}

template <typename T>
DynamicMatrix<T> DynamicMatrix<T>::copyByRows() const {
    DynamicMatrix<T> result(rows, cols);
    for (std::size_t i = 0; i < rows; ++i) {
        for (std::size_t j = 0; j < cols; ++j) {
            result.data[i][j] = data[i][j];
        }
    }
    return result;
}

template <typename T>
DynamicMatrix<T> DynamicMatrix<T>::copyByCols() const {
    DynamicMatrix<T> result(rows, cols);
    for (std::size_t j = 0; j < cols; ++j) {
        for (std::size_t i = 0; i < rows; ++i) {
            result.data[i][j] = data[i][j];
        }
    }
    return result;
}

template <typename T>
DynamicMatrix<T> DynamicMatrix<T>::copyRow(std::size_t rowIndex) const {
    if (rowIndex >= rows) {
        throw std::out_of_range("Індекс рядка виходить за межі масиву.");
    }

    DynamicMatrix<T> result(1, cols);
    for (std::size_t j = 0; j < cols; ++j) {
        result.data[0][j] = data[rowIndex][j];
    }
    return result;
}

template <typename T>
DynamicMatrix<T> DynamicMatrix<T>::copyCol(std::size_t colIndex) const {
    if (colIndex >= cols) {
        throw std::out_of_range("Індекс стовпця виходить за межі масиву.");
    }

    DynamicMatrix<T> result(rows, 1);
    for (std::size_t i = 0; i < rows; ++i) {
        result.data[i][0] = data[i][colIndex];
    }
    return result;
}

template <typename T>
DynamicMatrix<T> DynamicMatrix<T>::copyMainDiagonal() const {
    if (rows == 0 || cols == 0) {
        throw std::invalid_argument("Матриця порожня.");
    }

    std::size_t diagSize = std::min(rows, cols);
    DynamicMatrix<T> result(1, diagSize);
    for (std::size_t i = 0; i < diagSize; ++i) {
        result.data[0][i] = data[i][i];
    }
    return result;
}

template <typename T>
std::istream& operator>>(std::istream& is, DynamicMatrix<T>& matrix) {
    for (std::size_t i = 0; i < matrix.rows; ++i) {
        for (std::size_t j = 0; j < matrix.cols; ++j) {
            is >> matrix.data[i][j];
        }
    }
    return is;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const DynamicMatrix<T>& matrix) {
    for (std::size_t i = 0; i < matrix.rows; ++i) {
        for (std::size_t j = 0; j < matrix.cols; ++j) {
            os << std::setw(8) << matrix.data[i][j] << ' ';
        }
        os << '\n';
    }
    return os;
}

#endif // DYNAMIC_MATRIX_TPP