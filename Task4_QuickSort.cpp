// Lab 12 - Task 4: Quick Sort with Lomuto Partitioning (last element as pivot)
// Name: Muhammad Nouman Shakeel   CMS ID: 546177   Class: BSAI 2A
// Course: CS250 Data Structures and Algorithms
//
// Acknowledgement: The Lomuto partition scheme follows our class lectures and the
// step-by-step guide in the Lab 12 handout. The code itself was written by me.
// No std::sort or std::partition is used.

#include <iostream>
using namespace std;

int totalSize = 0;          // size of the whole array (used when printing traces)
int comparisons = 0;        // counts arr[j] <= pivot checks (value comparisons only)
bool showTrace = true;      // print one line per partition and per base case
bool showBaseCases = true;  // also print the calls that stop at the base case
bool showFirstSteps = false; // print every step of the next partition call (hand trace)

// Print arr[0..n-1] inside curly braces.
void printArray(int arr[], int n) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "}";
}

// Same as printArray but the element at index mark is shown inside [ ].
void printMarked(int arr[], int n, int mark) {
    cout << "{";
    for (int i = 0; i < n; i++) {
        if (i > 0) cout << ", ";
        if (i == mark) cout << "[" << arr[i] << "]";
        else cout << arr[i];
    }
    cout << "}";
}

// Copy src[0..n-1] into dst so every test starts from a fresh array.
void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}

// Lomuto partition of arr[low..high] (both inclusive) around the pivot arr[high].
// Afterwards the pivot is at its final sorted index, which is returned. Values to its
// left are <= pivot and values to its right are > pivot.
// Time: O(high - low) comparisons. Extra space: O(1).
int partition(int arr[], int low, int high) {
    int pivot = arr[high];   // step 1: save the pivot
    int i = low - 1;         // arr[low..i] holds values <= pivot (empty at the start)
    bool steps = showFirstSteps;
    showFirstSteps = false;  // only the first call is traced step by step

    if (steps) {
        cout << "low = " << low << ", high = " << high << ", pivot = arr[" << high << "] = "
             << pivot << ", i = " << i << endl;
    }

    for (int j = low; j <= high - 1; j++) {    // step 2: scan j from low to high - 1
        comparisons++;
        bool small = arr[j] <= pivot;
        if (small) {
            i++;
            int t = arr[i];                    // swap arr[i] and arr[j]
            arr[i] = arr[j];
            arr[j] = t;
        }
        if (steps) {
            cout << "j = " << j << ": arr[j] <= " << pivot << " ? ";
            cout << (small ? "yes, i = " : "no,  i = ") << i;
            cout << (small ? ", swap arr[i], arr[j]" : ", no swap");
            cout << " -> ";
            printArray(arr, totalSize);
            cout << endl;
        }
    }

    int t = arr[i + 1];                        // step 3: put the pivot in its final place
    arr[i + 1] = arr[high];
    arr[high] = t;

    if (steps) {
        cout << "end: swap arr[i + 1] = arr[" << i + 1 << "] with arr[" << high << "] -> ";
        printArray(arr, totalSize);
        cout << ", return " << i + 1 << endl;
    }
    return i + 1;
}

// Print a range as [lo..hi] and say if it is empty or has a single element.
void printRange(int lo, int hi) {
    cout << "[" << lo << ".." << hi << "]";
    if (lo > hi) cout << " empty";
    else if (lo == hi) cout << " 1 elem";
}

// Recursive quick sort of arr[low..high] using signed indices. When n = 0 the call
// is quickSort(arr, 0, -1): low < high is false, so the array is never touched.
void quickSort(int arr[], int low, int high) {
    if (low < high) {                          // base case: 0 or 1 element -> nothing to do
        int p = partition(arr, low, high);
        if (showTrace) {
            cout << "partition [" << low << ".." << high << "] pivot = " << arr[p]
                 << ", index = " << p << " -> ";
            printMarked(arr, totalSize, p);
            cout << endl << "    left  ";
            printRange(low, p - 1);
            cout << "   right ";
            printRange(p + 1, high);
            cout << endl;
        }
        quickSort(arr, low, p - 1);         // left side, pivot excluded
        quickSort(arr, p + 1, high);        // right side, pivot excluded
    } else if (showTrace && showBaseCases) {
        cout << "base case [" << low << ".." << high << "]: low >= high, return" << endl;
    }
}

// Run quick sort on a fresh copy of the input and print the trace and the total.
void runTest(const char* title, const int input[], int n, bool traceSteps) {
    int arr[10];
    copyArray(input, arr, n);
    comparisons = 0;
    totalSize = n;

    cout << "=== " << title << " ===" << endl;
    cout << "Before: ";
    printArray(arr, n);
    cout << endl;
    if (traceSteps) {
        cout << "--- first partition, step by step ---" << endl;
        showFirstSteps = true;
    }
    quickSort(arr, 0, n - 1);
    cout << "After:  ";
    printArray(arr, n);
    cout << endl;
    cout << "Total comparisons = " << comparisons << endl << endl;
}

int main() {
    const int mixed[5] = {6, 2, 4, 5, 3};
    const int sorted[5] = {1, 2, 3, 4, 5};
    const int reversed[5] = {5, 4, 3, 2, 1};
    const int equal[5] = {3, 3, 3, 3, 3};

    runTest("Quick sort on {6, 2, 4, 5, 3}", mixed, 5, true);
    showBaseCases = false;   // the other tests only need the partition lines
    runTest("Sorted input {1, 2, 3, 4, 5}", sorted, 5, false);
    runTest("Reverse sorted input {5, 4, 3, 2, 1}", reversed, 5, false);
    runTest("All equal input {3, 3, 3, 3, 3}", equal, 5, false);
    return 0;
}
