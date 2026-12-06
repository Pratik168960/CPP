/*
LECTURE 33: RECURSION - CHECK IF ARRAY IS SORTED

THE GOAL:
- Check whether a given array is sorted in non-decreasing
  order using Recursion instead of loops.

THE APPROACH:
- Base Case:
  if (size == 0 || size == 1) return true;
  - An empty array or a single-element array is always sorted.
- Solve 1 Case:
  if (arr[0] > arr[1]) return false;
  - If the first two elements are out of order, the array is not sorted.
- Recursive Relation:
  bool remainingPart = isSorted(arr + 1, size - 1);
  return remainingPart;
  - 'arr + 1' shifts the base pointer forward by 1 element.
  - 'size - 1' reduces the remaining array size by 1.

COMPLEXITY:
- Time Complexity: O(N) — checks at most N - 1 adjacent pairs.
- Space Complexity: O(N) — due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

bool isSorted(int *arr, int size) {
    // Base Case: 0 or 1 element is always sorted
    if (size == 0 || size == 1) {
        return true;
    }

    // Solve 1 Case: Check first two elements
    if (arr[0] > arr[1]) {
        return false;
    } else {
        // Recursive Call: Check remaining part of the array
        bool remainingPart = isSorted(arr + 1, size - 1);
        return remainingPart;
    }
}

int main() {
    int arr[5] = {2, 4, 6, 8, 9};
    int size = 5;

    bool ans = isSorted(arr, size);

    if (ans) {
        cout << "Array is sorted" << endl;
    } else {
        cout << "Array is not sorted" << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Array is sorted
*/