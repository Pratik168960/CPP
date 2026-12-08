/*
LECTURE 34: RECURSION - BUBBLE SORT

THE GOAL:
- Sort an integer array in ascending order by converting
  the outer loop of Bubble Sort into Recursion.

THE APPROACH:
- Base Case (Already Sorted):
  if (n == 0 || n == 1) return;
- Solve 1 Case (Place the largest element at the end):
  Run a single pass from i = 0 to n - 2:
  if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
  - After 1 pass, the largest element bubbles up to index (n - 1).
- Recursive Call:
  sortArray(arr, n - 1);
  - Exclude the last sorted element and let recursion sort the remaining (n - 1) elements.
- Trace for arr = {2, 5, 1, 6, 9} (n = 5):
  Call 1 (n=5): {2, 1, 5, 6, 9} -> 9 placed at index 4
  Call 2 (n=4): {1, 2, 5, 6, 9} -> 6 placed at index 3
  Call 3 (n=3): {1, 2, 5, 6, 9} -> 5 placed at index 2
  Call 4 (n=2): {1, 2, 5, 6, 9} -> 2 placed at index 1
  Call 5 (n=1): Base Case hit -> returns!

HOMEWORK:
- Implement Selection Sort and Insertion Sort using Recursion.

COMPLEXITY:
- Time Complexity: O(N^2) in the worst and average case (N-1 + N-2 + ... + 1 comparisons).
- Space Complexity: O(N) due to N recursive frames on the Call Stack.
*/

#include <iostream>

using namespace std;

void sortArray(int *arr, int n) {
    // Base Case: Array of size 0 or 1 is already sorted
    if (n == 0 || n == 1) {
        return;
    }

    // Solve 1 Case: Move the largest element to the end (index n - 1)
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            swap(arr[i], arr[i + 1]);
        }
    }

    // Recursive Call: Sort the remaining (n - 1) elements
    sortArray(arr, n - 1);
}

int main() {
    int arr[5] = {2, 5, 1, 6, 9};
    int size = 5;

    cout << "Original Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    sortArray(arr, size);

    cout << "Sorted Array:   ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Array: 2 5 1 6 9 
Sorted Array:   1 2 5 6 9 
*/