#ifndef SELECTIONSORT_H
#define SELECTIONSORT_H

#include <cstddef>

// Sorts values in non-decreasing order using selection sort.

template <typename T>
long long SelectionSort(T values[], size_t numValues)
{
    long long writes = 0;

    for (size_t i = 0; i + 1 < numValues; ++i) {
        // find index of minimum element in values
        size_t minIndex = i;
        for (size_t j = i + 1; j < numValues; ++j) {
            if (values[j] < values[minIndex]) {
                minIndex = j;
            }
        }
        // swap values[i] and values[minIndex] when necessary
        if (minIndex != i) {
            T temp = values[i];
            values[i] = values[minIndex];
            values[minIndex] = temp;
            writes += 2;

        }
    }

    return writes;
}

#endif