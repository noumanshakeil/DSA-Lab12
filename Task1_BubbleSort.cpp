// Lab 12 - Task 1: Bubble Sort (normal and optimized)
// Name: Muhammad Nouman Shakeel   CMS ID: 546177   Class: BSAI 2A
// Course: CS250 Data Structures and Algorithms
//
// Acknowledgement: The bubble sort idea (compare neighbours, push the largest value
// to the end) follows our class lectures and the Lab 12 handout. The code itself was
// written by me. No std::sort or any other library sorting function is used.

#include <iostream>
using namespace std;

int comparisons = 0;    // counts arr[j] > arr[j + 1] checks (value comparisons only)
int swaps = 0;          // counts real exchanges of two neighbours
bool showTrace = true;  // print the array after every pass or not

// Print arr[0..n-1] inside curly braces.
void printArray(int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "}";
}

// Copy src[0..n-1] into dst so every test starts from a fresh array.
void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// Normal bubble sort: always makes n - 1 passes. After pass k the k largest
// values are at the end, so the unsorted part shrinks by one each pass.
// Time: O(n^2) in every case. Extra space: O(1).
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int cBefore = comparisons, sBefore = swaps;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {          // swap only if left > right
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                swaps++;
            }
        }
        if (showTrace) {
            cout << "Pass " << pass + 1 << ": ";
            printArray(arr, n);
            cout << "  comparisons = " << comparisons - cBefore
                 << "  swaps = " << swaps - sBefore << endl;
        }
    }
}

// Optimized bubble sort: same as above, but a swapped flag stops the loop as soon
// as one full pass makes no swap (the array is already sorted).
// Time: O(n) best case (sorted input), O(n^2) worst case. Extra space: O(1).
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        int cBefore = comparisons, sBefore = swaps;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        if (showTrace) {
            cout << "Pass " << pass + 1 << ": ";
            printArray(arr, n);
            cout << "  comparisons = " << comparisons - cBefore
                 << "  swaps = " << swaps - sBefore << endl;
        }
        if (!swapped) {                          // no swap in this pass -> sorted
            if (showTrace)
                cout << "No swaps in pass " << pass + 1 << ", so stop early." << endl;
            break;
        }
    }
}

// Run one version on a fresh copy of the input and print the trace and the totals.
void runTest(const char* title, void (*sortFunc)(int[], int), const int input[], int n) {
    int arr[10];
    copyArray(input, arr, n);
    comparisons = 0;
    swaps = 0;

    cout << "=== " << title << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;
    sortFunc(arr, n);
    cout << "After:  ";
    printArray(arr, n);
    cout << endl;
    cout << "Total comparisons = " << comparisons
         << ", total swaps = " << swaps << endl << endl;
}

int main() {
    const int mixed[5] = {6, 2, 4, 5, 1};
    const int sorted[5] = {1, 2, 4, 5, 6};

    runTest("Normal bubble sort on {6, 2, 4, 5, 1}", bubbleSort, mixed, 5);
    runTest("Optimized bubble sort on {6, 2, 4, 5, 1}", bubbleSortOptimized, mixed, 5);
    runTest("Normal bubble sort on {1, 2, 4, 5, 6}", bubbleSort, sorted, 5);
    runTest("Optimized bubble sort on {1, 2, 4, 5, 6}", bubbleSortOptimized, sorted, 5);
    return 0;
}
