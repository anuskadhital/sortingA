#ifndef INSERTIONSORT_H
#define INSERTIONSORT_H

#include <cstddef>

// Sorts values in non-decreasing order using insertion sort.
template <typename T>
long long InsertionSort(T values[], size_t numValues)
{
    long long writes = 0;

    for (size_t i = 1; i < numValues; ++i) {
        T key = values[i];
        long long j = static_cast<long long>(i) - 1;

        // Shift elements greater than key to the right
        while (j >= 0 && values[static_cast<size_t>(j)] > key) {
            values[static_cast<size_t>(j + 1)] = values[static_cast<size_t>(j)];
            ++writes;
            --j;
        }
        // Place key at its correct position
        values[static_cast<size_t>(j + 1)] = key;
        ++writes;
    }

    return writes;
}

#endif