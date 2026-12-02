// Lab 12 - Task 3: Insertion Sort
// Name: Muhammad Nouman Shakeel   CMS ID: 546177   Class: BSAI 2A
// Course: CS250 Data Structures and Algorithms
//
// Acknowledgement: The insertion sort idea (take a key, shift larger values of the
// sorted prefix to the right, drop the key in the gap) follows our class lectures and
// the Lab 12 handout. The code itself was written by me. No library sort is used.

#include <iostream>
using namespace std;

int comparisons = 0;    // counts arr[j] > key checks (value comparisons only)
int shifts = 0;         // counts copies arr[j + 1] = arr[j] (placing the key is no shift)
bool showTrace = true;  // print the array after every key or not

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

// Insertion sort: arr[0..i-1] is the sorted prefix. Save arr[i] as the key, shift every
// larger value one place to the right, then put the key in the gap.
// j >= 0 is checked before arr[j] is read, so arr[-1] is never accessed.
// Time: O(n) best case (sorted), O(n^2) worst case (reverse). Extra space: O(1).
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        int shiftsBefore = shifts, compBefore = comparisons;

        while (j >= 0) {                         // index check first
            comparisons++;                       // one value comparison: arr[j] > key
            if (arr[j] > key) {                  // strict > keeps equal keys in order
                arr[j + 1] = arr[j];             // shift right
                shifts++;
                j--;
            } else {
                break;                           // failed comparison stops the loop
            }
        }
        arr[j + 1] = key;                        // place the key in the gap

        if (showTrace) {
            int moved = shifts - shiftsBefore;
            cout << "Key = " << key << " (index " << i << "): shifted ";
            if (moved == 0) {
                cout << "nothing";
            } else {
                for (int k = 0; k < moved; k++) {    // shifted values now sit at j+2..i
                    if (k > 0) cout << ", ";
                    cout << arr[j + 2 + k];
                }
            }
            cout << " -> ";
            printArray(arr, n);
            cout << "  comparisons = " << comparisons - compBefore
                 << "  shifts = " << moved << endl;
        }
    }
}

// Same algorithm on two parallel arrays (value + tag letter) to show stability.
// strict = true uses arr[j] > key, strict = false uses arr[j] >= key.
void insertionSortTagged(int arr[], char tag[], int n, bool strict) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        char keyTag = tag[i];
        int j = i - 1;
        while (j >= 0 && (strict ? arr[j] > key : arr[j] >= key)) {
            arr[j + 1] = arr[j];
            tag[j + 1] = tag[j];
            j--;
        }
        arr[j + 1] = key;
        tag[j + 1] = keyTag;
    }
}

// Run insertion sort on a fresh copy of the input and print the trace and the totals.
void runTest(const char* title, const int input[], int n) {
    int arr[10];
    copyArray(input, arr, n);
    comparisons = 0;
    shifts = 0;

    cout << "=== " << title << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;
    insertionSort(arr, n);
    cout << "After:  ";
    printArray(arr, n);
    cout << endl;
    cout << "Total comparisons = " << comparisons
         << ", total shifts = " << shifts << endl << endl;
}

// Print the tagged array like 3a 1 3b 2.
void printTagged(int arr[], char tag[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << tag[i] << (i < n - 1 ? " " : "");
}

// Sort {3a, 1b, 3c, 2d} with > and with >= and print both results.
void stabilityDemo(bool strict) {
    int arr[4] = {3, 1, 3, 2};
    char tag[4] = {'a', 'b', 'c', 'd'};
    insertionSortTagged(arr, tag, 4, strict);
    cout << (strict ? "Using arr[j] >  key: " : "Using arr[j] >= key: ");
    printTagged(arr, tag, 4);
    cout << endl;
}

int main() {
    const int mixed[5] = {6, 2, 4, 5, 1};
    const int sorted[5] = {1, 2, 4, 5, 6};
    const int reversed[5] = {6, 5, 4, 2, 1};
    const int nearly[5] = {1, 2, 4, 3, 5};

    runTest("Insertion sort on {6, 2, 4, 5, 1}", mixed, 5);

    runTest("Sorted input {1, 2, 4, 5, 6}", sorted, 5);
    runTest("Reverse sorted input {6, 5, 4, 2, 1}", reversed, 5);
    runTest("Nearly sorted input {1, 2, 4, 3, 5}", nearly, 5);

    cout << "=== Stability demo on {3a, 1b, 3c, 2d} ===" << endl;
    cout << "Before:              3a 1b 3c 2d" << endl;
    stabilityDemo(true);
    stabilityDemo(false);
    return 0;
}
