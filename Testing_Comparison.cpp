// Lab 12 - Testing and Comparison of Bubble, Selection, Insertion and Quick Sort
// Name: Muhammad Nouman Shakeel   CMS ID: 546177   Class: BSAI 2A
// Course: CS250 Data Structures and Algorithms
//
// Acknowledgement: The algorithms follow our class lectures and the Lab 12 handout.
// The code itself was written by me. No std::sort or std::partition is used.
// Every sorting function counts only comparisons between data values (not index
// checks or loop conditions). Swaps and insertion-sort shifts are separate counters.

#include <iostream>
#include <iomanip>
using namespace std;

long comparisons = 0;   // value comparisons
long swaps = 0;         // real exchanges of two different positions
long shifts = 0;        // insertion sort right shifts

// ---------------------------------------------------------------- helpers
void printArray(const int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "}";
}

void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

void swapAt(int arr[], int a, int b) {      // exchange two positions and count it
    int t = arr[a];
    arr[a] = arr[b];
    arr[b] = t;
    swaps++;
}

// ---------------------------------------------------------------- sorting algorithms
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) swapAt(arr, j, j + 1);
        }
    }
}

void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapAt(arr, j, j + 1);
                swapped = true;
            }
        }
        if (!swapped) break;                    // no swap in a full pass -> sorted
    }
}

void selectionSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        int minIndex = pass;
        for (int j = pass + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        if (minIndex != pass) swapAt(arr, pass, minIndex);   // swap only if different
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {                        // index check before reading arr[j]
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;                          // failed comparison stops the loop
            }
        }
        arr[j + 1] = key;
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            if (i != j) swapAt(arr, i, j);      // self-swap is not counted
        }
    }
    if (i + 1 != high) swapAt(arr, i + 1, high);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// Wrapper so all five algorithms have the same signature (quick sort needs 0 and n - 1).
void quickSortWrapper(int arr[], int n) {
    quickSort(arr, 0, n - 1);
}

// ---------------------------------------------------------------- verification
// True if arr[0..n-1] is in ascending order (equal neighbours are allowed).
bool isAscending(const int arr[], int n) {
    for (int i = 1; i < n; i++)
        if (arr[i - 1] > arr[i]) return false;
    return true;
}

// How many times does value v appear in arr[0..n-1]?
int countValue(const int arr[], int n, int v) {
    int c = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] == v) c++;
    return c;
}

// True if both arrays hold exactly the same values with the same frequencies.
bool sameFrequencies(const int original[], const int result[], int n) {
    for (int i = 0; i < n; i++) {
        int v = original[i], w = result[i];     // check a value of each array in both
        if (countValue(original, n, v) != countValue(result, n, v)) return false;
        if (countValue(original, n, w) != countValue(result, n, w)) return false;
    }
    return true;
}

// ---------------------------------------------------------------- test data
struct Algo {
    const char* name;
    void (*func)(int[], int);
};

struct TestCase {
    const char* name;
    int data[5];
    int n;
};

const int NUM_ALGOS = 5;
const int NUM_TESTS = 6;

Algo algos[NUM_ALGOS] = {
    {"Bubble (normal)", bubbleSort},
    {"Bubble (optimized)", bubbleSortOptimized},
    {"Selection", selectionSort},
    {"Insertion", insertionSort},
    {"Quick (Lomuto)", quickSortWrapper}
};

TestCase tests[NUM_TESTS] = {
    {"Mixed order", {6, 2, 4, 5, 1}, 5},
    {"Already sorted", {1, 2, 4, 5, 6}, 5},
    {"Reverse sorted", {6, 5, 4, 2, 1}, 5},
    {"Repeated and negative", {4, -1, 4, 2, -1}, 5},
    {"Single element", {7}, 1},
    {"Empty (n = 0)", {0}, 0}
};

// Run one algorithm on a fresh copy of one test. Returns true if every check passes.
// Counters are left in comparisons / swaps / shifts for the caller.
bool runOne(const Algo& a, const TestCase& t, bool print) {
    // The array is allocated with one spare cell, so even for n = 0 it is a valid
    // array. The spare cell holds a marker that must still be there afterwards.
    int* arr = new int[t.n + 1];
    copyArray(t.data, arr, t.n);
    arr[t.n] = 99999;                           // guard value just after the data

    comparisons = 0;
    swaps = 0;
    shifts = 0;
    a.func(arr, t.n);

    bool ascending = isAscending(arr, t.n);
    bool sameValues = sameFrequencies(t.data, arr, t.n);
    bool guardOk = (arr[t.n] == 99999);         // nothing was written outside arr[0..n-1]
    bool ok = ascending && sameValues && guardOk;

    if (print) {
        cout << (ok ? "PASS  " : "FAIL  ") << left << setw(20) << a.name << " "
             << setw(23) << t.name;
        printArray(arr, t.n);
        cout << endl;
    }
    delete[] arr;
    return ok;
}

int main() {
    int passed = 0, total = 0;

    cout << "===== Correctness tests (ascending, same frequencies, guard intact) ====="
         << endl;
    for (int t = 0; t < NUM_TESTS; t++) {
        for (int a = 0; a < NUM_ALGOS; a++) {
            total++;
            if (runOne(algos[a], tests[t], true)) passed++;
        }
        cout << endl;
    }
    cout << "Result: " << passed << " of " << total << " tests passed." << endl << endl;

    // Special check required by the handout: quickSort(arr, 0, -1) on an allocated array.
    int* empty = new int[1];
    empty[0] = 12345;
    quickSort(empty, 0, -1);
    cout << (empty[0] == 12345 ? "PASS  " : "FAIL  ")
         << "quickSort(arr, 0, -1) returned without touching the array" << endl << endl;
    delete[] empty;

    cout << "===== Element comparisons, swaps and shifts =====" << endl;
    for (int t = 0; t < 3; t++) {               // mixed, sorted, reverse sorted
        cout << tests[t].name << " ";
        printArray(tests[t].data, tests[t].n);
        cout << endl;
        cout << left << setw(20) << "Algorithm" << right << setw(13) << "Comparisons"
             << setw(8) << "Swaps" << setw(8) << "Shifts" << endl;
        for (int a = 0; a < NUM_ALGOS; a++) {
            runOne(algos[a], tests[t], false);
            cout << left << setw(20) << algos[a].name << right << setw(13) << comparisons
                 << setw(8) << swaps << setw(8) << shifts << endl;
        }
        cout << endl;
    }
    return 0;
}
