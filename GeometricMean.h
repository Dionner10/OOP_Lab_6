#ifndef GEOMETRIC_MEAN_H
#define GEOMETRIC_MEAN_H

#include <cstddef>

template <typename T>
double geometricMean(const T* arr, std::size_t size);

#include "GeometricMean.tpp"

#endif // GEOMETRIC_MEAN_H