#ifndef QUICKSORT_H
#define QUICKSORT_H


inline long long qcount = 0;
template <typename T>
inline void swap_with_count(T values[], size_t a, size_t b)
{
    if (a == b) return;
    T tmp = values[a];
    values[a] = values[b];
    values[b] = tmp;
    qcount += 2;
}
// QuickSort:
// Sort values[left..right] inclusive using quicksort.
template <typename T>
void QuickSort(T values[], size_t left, size_t right)
{
    if (left >= right) return;

    size_t size = right - left + 1;
    const size_t INSERTION_THRESHOLD = 16;
    if (size <= INSERTION_THRESHOLD) {
        long long writes = InsertionSort(values + left, size);
        qcount += writes;
        return;
    }

    // Median-of-three pivot
    size_t mid = left + (right - left) / 2;
    if (values[mid] < values[left]) swap_with_count(values, left, mid);
    if (values[right] < values[left]) swap_with_count(values, left, right);
    if (values[right] < values[mid]) swap_with_count(values, mid, right);

    swap_with_count(values, mid, right - 1);
    T pivot = values[right - 1]; // pivot copy (no write counted)

    // Use signed integers for indices to prevent underflow
    long long i = static_cast<long long>(left);
    long long j = static_cast<long long>(right - 1);

    while (true) {
        while (values[++i] < pivot) { /* empty */ }
        while (pivot < values[--j] && j >= static_cast<long long>(left)) { /* empty */ }

        if (i >= j) break;
        swap_with_count(values, static_cast<size_t>(i), static_cast<size_t>(j));
    }

    swap_with_count(values, static_cast<size_t>(i), right - 1);

    if (i > 0 && left < static_cast<size_t>(i - 1)) QuickSort(values, left, static_cast<size_t>(i - 1));
    QuickSort(values, static_cast<size_t>(i + 1), right);
}

#endif