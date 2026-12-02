# DSA Lab 12 - Sorting Algorithms

**Name:** Muhammad Nouman Shakeel  
**CMS ID:** 546177  
**Class:** BSAI 2A, CS250 Data Structures and Algorithms  
**Instructor:** Mr. Saud Kamran, **Lab Engineer:** Hassan Mohtashim

Bubble sort (normal and optimized), selection sort, insertion sort and Lomuto quick sort in C++11.
Only functions are used (no classes) and no library sorting or partitioning function is called.
Each `.cpp` file compiles and runs on its own.

| File | What it does |
|------|--------------|
| `Task1_BubbleSort.cpp` | `bubbleSort` and `bubbleSortOptimized` (swapped flag), array after each pass, comparisons and swaps |
| `Task2_SelectionSort.cpp` | `selectionSort`, swap only when the minimum is at a different index, per-pass trace, comparisons and swaps |
| `Task3_InsertionSort.cpp` | `insertionSort` with key and shifts, trace per key, comparisons and shifts, stability demo |
| `Task4_QuickSort.cpp` | `partition` / `quickSort` (last element as pivot), step-by-step first partition, pivot marked in `[ ]`, comparison counts |
| `Testing_Comparison.cpp` | All five algorithms on six inputs (mixed, sorted, reverse, repeated/negative, single, n = 0) with PASS checks and a comparison/swap/shift table |

## Build and run

```
g++ -std=c++11 -Wall Task1_BubbleSort.cpp -o Task1_BubbleSort
./Task1_BubbleSort          # on Windows: .\Task1_BubbleSort.exe
```

The same two commands work for the other four files. To also check array accesses:
`g++ -std=c++11 -Wall -fsanitize=address,undefined Testing_Comparison.cpp -o Testing_Comparison`
