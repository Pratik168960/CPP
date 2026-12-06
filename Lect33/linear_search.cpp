/*
LECTURE 33: RECURSION - LINEAR SEARCH

THE GOAL:
- Search for a target 'key' inside an integer array using
  Recursion instead of a loop.
- Visualize how the array shrinks (arr + 1, size - 1) on
  each recursive call using a helper print() function.

THE APPROACH:
- Base Case:
  if (size == 0) return false;
  - Array is exhausted and key was not found.
- Solve 1 Case:
  if (arr[0] == k) return true;
  - Found the key at the current starting index.
- Recursive Relation:
  bool remainingPart = linearSearch(arr + 1, size - 1, k);
  return remainingPart;
  - Shift base pointer forward (arr + 1) and reduce size (size - 1).
- Trace for arr = {3, 5, 1, 2, 6}, key = 2:
  Call 1: [3, 5, 1, 2, 6] (size 5) -> 3 != 2
  Call 2: [5, 1, 2, 6]    (size 4) -> 5 != 2
  Call 3: [1, 2, 6]       (size 3) -> 1 != 2
  Call 4: [2, 6]          (size 2) -> 2 == 2 -> returns true!

COMPLEXITY:
- Time Complexity: O(N) in the worst case (key at the end or absent).
- Space Complexity: O(N) due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

// Helper function to visualize the shrinking array on each recursive call
void print(int arr[], int n) {
    cout << "Size of array is " << n << " -> ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

bool linearSearch(int arr[], int size, int key) {
    print(arr, size);

    // Base Case: Array exhausted, key not found
    if (size == 0) {
        return false;
    }

    // Solve 1 Case: Check current first element
    if (arr[0] == key) {
        return true;
    } else {
        // Recursive Call: Search in the remaining part
        bool remainingPart = linearSearch(arr + 1, size - 1, key);
        return remainingPart;
    }
}

int main() {
    int arr[5] = {3, 5, 1, 2, 6};
    int size = 5;
    int key = 2;

    bool ans = linearSearch(arr, size, key);

    cout << endl;
    if (ans) {
        cout << "Key " << key << " is Present" << endl;
    } else {
        cout << "Key " << key << " is Absent" << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Size of array is 5 -> 3 5 1 2 6 
Size of array is 4 -> 5 1 2 6 
Size of array is 3 -> 1 2 6 
Size of array is 2 -> 2 6 

Key 2 is Present
*/