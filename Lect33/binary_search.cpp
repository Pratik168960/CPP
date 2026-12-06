/*
LECTURE 33: RECURSION - BINARY SEARCH

THE GOAL:
- Implement Binary Search on a sorted array using Recursion
  instead of a while loop.
- Visualize how the search space halves on every recursive call.

THE APPROACH:
- Base Case 1 (Element Not Found):
  if (s > e) return false;
- Calculate Mid (overflow-safe):
  int mid = s + (e - s) / 2;
- Base Case 2 (Element Found):
  if (arr[mid] == k) return true;
- Recursive Calls:
  - If arr[mid] < k -> Search in Right Half: binarySearch(arr, mid + 1, e, k)
  - Else            -> Search in Left Half:  binarySearch(arr, s, mid - 1, k)
- Note (Index-returning version for CodeStudio/LeetCode):
  Change return type to 'int', return -1 when (s > e), and return 'mid'
  when (arr[mid] == k).

HOMEWORK:
- Re-solve all Binary Search problems from Lectures 12-15 using Recursion
  (First/Last Occurrence, Peak Element, Pivot, Rotated Array Search, Sqrt, etc.).

COMPLEXITY:
- Time Complexity: O(log N) because the search space halves at every step.
- Space Complexity: O(log N) due to the recursion Call Stack depth.
*/

#include <iostream>

using namespace std;

// Helper function to visualize the active search space [s ... e]
void print(int arr[], int s, int e) {
    for (int i = s; i <= e; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

bool binarySearch(int *arr, int s, int e, int k) {
    
    print(arr, s, e);

    // Base Case 1: Element not found
    if (s > e) {
        return false;
    }

    int mid = s + (e - s) / 2;
    cout << "Mid index: " << mid << " | Value at arr[mid]: " << arr[mid] << endl;

    // Base Case 2: Element found
    if (arr[mid] == k) {
        return true;
    }

    // Recursive Calls
    if (arr[mid] < k) {
        // Go to Right Half
        return binarySearch(arr, mid + 1, e, k);
    } else {
        // Go to Left Half
        return binarySearch(arr, s, mid - 1, k);
    }
}

int main() {
    int arr[6] = {2, 4, 6, 10, 14, 18};
    int size = 6;
    int key = 18;

    bool found = binarySearch(arr, 0, size - 1, key);

    cout << "\nResult -> Key " << key << " is " << (found ? "Present" : "Absent") << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
2 4 6 10 14 18 
Mid index: 2 | Value at arr[mid]: 6
10 14 18 
Mid index: 4 | Value at arr[mid]: 14
18 
Mid index: 5 | Value at arr[mid]: 18

Result -> Key 18 is Present
*/