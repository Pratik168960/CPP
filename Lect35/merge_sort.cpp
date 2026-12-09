/*
LECTURE 35: RECURSION - MERGE SORT (DIVIDE & CONQUER)

THE GOAL:
- Sort an integer array in O(N log N) time using Recursive
  Merge Sort (Divide and Conquer).

THE APPROACH:
- Base Case:
  if (s >= e) return;  // Single element (s == e) or empty range is already sorted.
- Divide:
  1. Find mid = s + (e - s) / 2.
  2. Recursively sort the left half:  mergeSort(arr, s, mid).
  3. Recursively sort the right half: mergeSort(arr, mid + 1, e).
- Conquer (merge function):
  1. Compute lengths: len1 = mid - s + 1, len2 = e - mid.
  2. Dynamically allocate two temporary arrays: first[len1] and second[len2].
  3. Copy left and right halves from 'arr' into 'first' and 'second'.
  4. Merge both sorted arrays back into 'arr' starting at index 's'
     (using <= preserves stability for duplicate elements).
  5. Free heap memory with delete[] first and delete[] second.

PROPERTIES:
- Stable Sort: YES (preserves relative order of equal elements).
- In-Place Sort: NO (requires O(N) auxiliary space for temporary arrays).

HOMEWORK:
- Solve the "Count Inversions" problem using Merge Sort.

COMPLEXITY:
- Time Complexity:  O(N log N) in Best, Average, and Worst cases.
- Space Complexity: O(N) for temporary arrays + O(log N) Call Stack -> O(N).
*/

#include <iostream>

using namespace std;

void merge(int *arr, int s, int e) {
    int mid = s + (e - s) / 2;

    int len1 = mid - s + 1;
    int len2 = e - mid;

    // Create temporary arrays in Heap memory
    int *first = new int[len1];
    int *second = new int[len2];

    // Copy left half values into 'first'
    int mainArrayIndex = s;
    for (int i = 0; i < len1; i++) {
        first[i] = arr[mainArrayIndex++];
    }

    // Copy right half values into 'second'
    mainArrayIndex = mid + 1;
    for (int i = 0; i < len2; i++) {
        second[i] = arr[mainArrayIndex++];
    }

    // Merge 2 sorted arrays back into original array
    int index1 = 0;
    int index2 = 0;
    mainArrayIndex = s;

    while (index1 < len1 && index2 < len2) {
        if (first[index1] <= second[index2]) {
            arr[mainArrayIndex++] = first[index1++];
        } else {
            arr[mainArrayIndex++] = second[index2++];
        }
    }

    // Copy any remaining elements from 'first'
    while (index1 < len1) {
        arr[mainArrayIndex++] = first[index1++];
    }

    // Copy any remaining elements from 'second'
    while (index2 < len2) {
        arr[mainArrayIndex++] = second[index2++];
    }

    // Free dynamically allocated memory to avoid memory leaks
    delete[] first;
    delete[] second;
}

void mergeSort(int *arr, int s, int e) {
    // Base Case: 0 or 1 element left
    if (s >= e) {
        return;
    }

    int mid = s + (e - s) / 2;

    // Sort Left Part
    mergeSort(arr, s, mid);

    // Sort Right Part
    mergeSort(arr, mid + 1, e);

    // Merge both sorted halves
    merge(arr, s, e);
}

int main() {
    int arr[7] = {38, 27, 43, 3, 9, 82, 10};
    int n = 7;

    cout << "Original Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    mergeSort(arr, 0, n - 1);

    cout << "Sorted Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Array: 38 27 43 3 9 82 10 
Sorted Array: 3 9 10 27 38 43 82 
*/