#ifndef GEOMETRIC_MEAN_TPP
#define GEOMETRIC_MEAN_TPP

#include <cmath>
#include <stdexcept>

template <typename T>
double geometricMean(const T* arr, std::size_t size) {
    if (arr == nullptr || size == 0) {
        throw std::invalid_argument("Масив не може бути порожнім.");
    }

    long double logSum = 0.0L;
    for (std::size_t i = 0; i < size; ++i) {
        if (arr[i] < 0) {
            throw std::domain_error("Середнє геометричне не визначене для від'ємних елементів.");
        }
        if (arr[i] == 0) {
            return 0.0;
        }
        logSum += std::log(static_cast<long double>(arr[i]));
    }

    return static_cast<double>(std::exp(logSum / static_cast<long double>(size)));
}

#endif // GEOMETRIC_MEAN_TPP