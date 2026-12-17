#ifndef GEOMETRIC_MEAN_TPP
#define GEOMETRIC_MEAN_TPP

#include <cmath>
#include <stdexcept>

template <typename T>
double geometricMean(const T* arr, std::size_t size) {
    if (arr == nullptr || size == 0) {
        throw std::invalid_argument("Масив не може бути порожнім.");
    }

    double product = 1.0;
    for (std::size_t i = 0; i < size; ++i) {
        if (arr[i] < 0) {
            throw std::domain_error("Середнє геометричне не визначене для від'ємних елементів.");
        }
        product *= arr[i];
    }

    return std::pow(product, 1.0 / size);
}

template <>
inline double geometricMean<char>(const char* arr, std::size_t size) {
    if (arr == nullptr || size == 0) {
        throw std::invalid_argument("Масив символів не може бути порожнім.");
    }

    double product = 1.0;
    for (std::size_t i = 0; i < size; ++i) {
        unsigned char code = arr[i];
        product *= code;
    }

    return std::pow(product, 1.0 / size);
}


#endif // GEOMETRIC_MEAN_TPP