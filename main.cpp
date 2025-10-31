#include <iostream>
#include <vector>
#include <chrono>
#include "selectionsort.h"
#include "insertionsort.h"
#include "quicksort.h"

using namespace std;

void fill_test1(vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i)
        a[i] = static_cast<int>(i);
}

void fill_test2(vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i)
        a[i] = -static_cast<int>(i);
}

void fill_test3(vector<int>& a) {
    for (size_t i = 0; i < a.size(); ++i)
        a[i] = (i % 2 == 0) ? static_cast<int>(i) : -static_cast<int>(i);
}

// helper to check sorted correctness
bool isSorted(const vector<int>& a) {
    for (size_t i = 1; i < a.size(); ++i) {
        if (a[i - 1] > a[i]) return false;
    }
    return true;
}

int main() {
    cout << "Testing SelectionSort and InsertionSort on small inputs...\n";

    const size_t N = 2000; // small size for testing (safe for O(n^2))
    vector<int> arr(N);

    // ---------- Selection Sort ----------
    fill_test2(arr); // reversed array
    auto start = chrono::high_resolution_clock::now();
    long long selWrites = SelectionSort(arr.data(), arr.size());
    auto end = chrono::high_resolution_clock::now();

    cout << "\nSelectionSort:\n";
    cout << "Writes: " << selWrites << endl;
    cout << "Sorted correctly? " << (isSorted(arr) ? "Yes" : "No") << endl;
    cout << "Time (ms): "
         << chrono::duration_cast<chrono::milliseconds>(end - start).count()
         << endl;

    // ---------- Insertion Sort ----------
    fill_test3(arr); // mixed positive/negative array
    start = chrono::high_resolution_clock::now();
    long long insWrites = InsertionSort(arr.data(), arr.size());
    end = chrono::high_resolution_clock::now();

    cout << "\nInsertionSort:\n";
    cout << "Writes: " << insWrites << endl;
    cout << "Sorted correctly? " << (isSorted(arr) ? "Yes" : "No") << endl;
    cout << "Time (ms): "
         << chrono::duration_cast<chrono::milliseconds>(end - start).count()
         << endl;

    // ---------- Quick Sort (for comparison) ----------
    const size_t NQ = 100000;
    vector<int> arrQ(NQ);
    fill_test3(arrQ);
    qcount = 0;
    start = chrono::high_resolution_clock::now();
    QuickSort(arrQ.data(), 0, arrQ.size() - 1);
    end = chrono::high_resolution_clock::now();

    cout << "\nQuickSort:\n";
    cout << "Writes: " << qcount << endl;
    cout << "Sorted correctly? " << (isSorted(arrQ) ? "Yes" : "No") << endl;
    cout << "Time (ms): "
         << chrono::duration_cast<chrono::milliseconds>(end - start).count()
         << endl;

    return 0;
}// TIP See CLion help at <a
// href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>.
//  Also, you can try interactive lessons for CLion by selecting
//  'Help | Learn IDE Features' from the main menu.