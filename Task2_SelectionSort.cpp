// Lab 12 - Task 2: Selection Sort
// Name: Muhammad Nouman Shakeel   CMS ID: 546177   Class: BSAI 2A
// Course: CS250 Data Structures and Algorithms
//
// Acknowledgement: The selection sort idea (find the minimum of the unsorted part and
// put it at the next position) follows our class lectures and the Lab 12 handout.
// The code itself was written by me. No std::sort or any other library sort is used.

#include <iostream>
using namespace std;

int comparisons = 0;    // counts arr[j] < arr[minIndex] checks (value comparisons only)
int swaps = 0;          // counts real swaps (only when minIndex != pass)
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

// Selection sort: in pass k, find the smallest value in arr[k..n-1] and put it at
// index k. The swap is done only when the minimum is at a different index.
// Time: O(n^2) in every case (n(n-1)/2 comparisons). Extra space: O(1).
void selectionSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int minIndex = pass;                     // assume arr[pass] is the minimum
        for (int j = pass + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }

        if (minIndex != pass) {                  // swap only if the minimum is elsewhere
            int t = arr[pass];
            arr[pass] = arr[minIndex];
            arr[minIndex] = t;
            swaps++;
            if (showTrace) {
                cout << "Pass " << pass + 1 << ": min = " << arr[pass]
                     << " found at index " << minIndex << ", swap arr[" << pass
                     << "] and arr[" << minIndex << "] -> ";
                printArray(arr, n);
                cout << endl;
            }
        } else if (showTrace) {
            cout << "Pass " << pass + 1 << ": min = " << arr[pass]
                 << " is already at index " << pass << ", no swap -> ";
            printArray(arr, n);
            cout << endl;
        }
    }
}

// Run selection sort on a fresh copy of the input and print the trace and the totals.
void runTest(const char* title, const int input[], int n) {
    int arr[10];
    copyArray(input, arr, n);
    comparisons = 0;
    swaps = 0;

    cout << "=== " << title << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;
    selectionSort(arr, n);
    cout << "After:  ";
    printArray(arr, n);
    cout << endl;
    cout << "Total comparisons = " << comparisons
         << ", total swaps = " << swaps << endl << endl;
}

int main() {
    const int mixed[5] = {6, 2, 4, 5, 1};
    const int sorted[5] = {1, 2, 4, 5, 6};

    runTest("Selection sort on {6, 2, 4, 5, 1}", mixed, 5);
    runTest("Selection sort on {1, 2, 4, 5, 6}", sorted, 5);
    return 0;
}
