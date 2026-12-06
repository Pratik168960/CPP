/*
LECTURE 33: RECURSION - SUM OF ARRAY ELEMENTS

THE GOAL:
- Calculate the sum of all elements in an integer array
  using Recursion instead of loops.

THE APPROACH:
- Base Cases:
  1. if (size == 0) return 0;      // Empty array has sum 0
  2. if (size == 1) return arr[0]; // Single element is the sum itself
- Recursive Relation (Solve 1 Case):
  - Get the sum of the remaining array:
    int remainingPart = getSum(arr + 1, size - 1);
  - Add the current first element to it:
    int sum = arr[0] + remainingPart;
  - Return 'sum'.
- Pointer Shift:
  - 'arr + 1' advances the starting address to the next element.
  - 'size - 1' decreases the remaining element count by 1.

COMPLEXITY:
- Time Complexity: O(N) — visits each of the N elements once.
- Space Complexity: O(N) — due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

int getSum(int *arr, int size) {
    // Base Case 1: Empty array
    if (size == 0) {
        return 0;
    }

    // Base Case 2: Single element left
    if (size == 1) {
        return arr[0];
    }

    // Recursive Call: Sum of remaining part of the array
   int sum = arr[0] + getSum(arr + 1, size - 1);
    return sum;
}

int main() {
    int arr[5] = {3, 2, 5, 1, 6};
    int size = 5;

    int sum = getSum(arr, size);
    cout << "Sum of array elements is: " << sum << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Sum of array elements is: 17
*/