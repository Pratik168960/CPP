/*
LECTURE 36: RECURSION - QUICK SORT (PARTITION & CONQUER)

THE GOAL:
- Sort an integer array in-place using Recursive Quick Sort.

THE APPROACH:
- Base Case:
  if (s >= e) return;  // 0 or 1 element is already sorted.
- Step 1 — Partition (partition function):
  1. Pick pivot = arr[s].
  2. Count elements <= pivot in range [s + 1 ... e] -> 'cnt'.
  3. Place pivot at its exact sorted index: pivotIndex = s + cnt
     by swapping arr[pivotIndex] and arr[s].
  4. Use two pointers (i = s, j = e) to ensure:
     - All elements to the left of pivotIndex are <= pivot.
     - All elements to the right of pivotIndex are > pivot.
     Whenever arr[i] > pivot and arr[j] <= pivot, swap them.
  5. Return pivotIndex.
- Step 2 — Recursive Calls:
  - Sort Left Part:  quickSort(arr, s, p - 1);
  - Sort Right Part: quickSort(arr, p + 1, e);

PROPERTIES:
- In-Place Sort: YES (no auxiliary arrays needed; only Call Stack space).
- Stable Sort:   NO  (long-distance swaps across pivot disrupt duplicate order).

COMPLEXITY:
- Time Complexity:
  - Best / Average Case: O(N log N)
  - Worst Case:          O(N^2) (already sorted / reverse sorted with first element as pivot)
- Space Complexity:
  - Average Case: O(log N) Call Stack
  - Worst Case:   O(N) Call Stack
*/

#include <iostream>

using namespace std;

int partition(int arr[], int s, int e) {
    int pivot = arr[s];

    // Step 1: Count elements <= pivot
    int cnt = 0;
    for (int i = s + 1; i <= e; i++) {
        if (arr[i] <= pivot) {
            cnt++;
        }
    }

    // Step 2: Place pivot at its right position
    int pivotIndex = s + cnt;
    swap(arr[pivotIndex], arr[s]);

    // Step 3: Balance Left (<= pivot) and Right (> pivot) parts
    int i = s, j = e;

    while (i < pivotIndex && j > pivotIndex) {
        while (i < pivotIndex && arr[i] <= pivot) {
            i++;
        }
        while (j > pivotIndex && arr[j] > pivot) {
            j--;
        }
        if (i < pivotIndex && j > pivotIndex) {
            swap(arr[i++], arr[j--]);
        }
    }

    return pivotIndex;
}

void quickSort(int arr[], int s, int e) {
    // Base Case: 0 or 1 element left
    if (s >= e) {
        return;
    }

    // Partition the array and get the pivot's final index
    int p = partition(arr, s, e);

    // Recursively sort the left half
    quickSort(arr, s, p - 1);

    // Recursively sort the right half
    quickSort(arr, p + 1, e);
}

int main() {
    int arr[10] = {2, 4, 1, 6, 9, 9, 9, 9, 9, 9};
    int n = 10;

    cout << "Original Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    quickSort(arr, 0, n - 1);

    cout << "Sorted Array:   ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Array: 2 4 1 6 9 9 9 9 9 9 
Sorted Array:   1 2 4 6 9 9 9 9 9 9 
*/