/*
LECTURE 33 (HW): FIRST & LAST POSITION USING RECURSION

THE GOAL:
- Given a sorted array with duplicate elements, find the very first
  and very last occurrence index of a target 'key' using Recursive Binary Search.
- Also calculate the total number of occurrences using: (last - first) + 1.

THE APPROACH:
- Carry 'start', 'end', and 'ans' (default = -1) across recursive calls.
- Base Case:
  if (start > end) return ans;
  - Search space is exhausted; return the best index stored in 'ans' (-1 if not found).
- Calculate Mid (overflow-safe):
  int mid = start + (end - start) / 2;
- FIRST OCCURRENCE:
  - If arr[mid] == key -> store ans = mid, and recurse LEFT: (start, mid - 1).
  - If key > arr[mid]  -> recurse RIGHT: (mid + 1, end).
  - Else               -> recurse LEFT:  (start, mid - 1).
- LAST OCCURRENCE:
  - If arr[mid] == key -> store ans = mid, and recurse RIGHT: (mid + 1, end).
  - If key > arr[mid]  -> recurse RIGHT: (mid + 1, end).
  - Else               -> recurse LEFT:  (start, mid - 1).

COMPLEXITY:
- Time Complexity: O(log N) for each recursive Binary Search call.
- Space Complexity: O(log N) due to the recursion Call Stack depth.
*/

#include <iostream>

using namespace std;

// Recursive function to find the very first occurrence of a key
int firstOccurrence(int arr[], int start, int end, int key, int ans = -1) {
    // Base Case: Search space exhausted
    if (start > end) {
        return ans;
    }

    int mid = start + (end - start) / 2;

    if (arr[mid] == key) {
        // Store potential answer and keep searching in the LEFT half
        return firstOccurrence(arr, start, mid - 1, key, mid);
    } else if (key > arr[mid]) {
        // Go to the RIGHT half
        return firstOccurrence(arr, mid + 1, end, key, ans);
    } else {
        // Go to the LEFT half
        return firstOccurrence(arr, start, mid - 1, key, ans);
    }
}

// Recursive function to find the very last occurrence of a key
int lastOccurrence(int arr[], int start, int end, int key, int ans = -1) {
    // Base Case: Search space exhausted
    if (start > end) {
        return ans;
    }

    int mid = start + (end - start) / 2;

    if (arr[mid] == key) {
        // Store potential answer and keep searching in the RIGHT half
        return lastOccurrence(arr, mid + 1, end, key, mid);
    } else if (key > arr[mid]) {
        // Go to the RIGHT half
        return lastOccurrence(arr, mid + 1, end, key, ans);
    } else {
        // Go to the LEFT half
        return lastOccurrence(arr, start, mid - 1, key, ans);
    }
}

int main() {
    // The array MUST be sorted for Binary Search
    int evenArray[11] = {1, 2, 3, 3, 3, 3, 3, 3, 3, 3, 5};
    int size = 11;
    int key = 3;

    cout << "Array elements: 1 2 3 3 3 3 3 3 3 3 5" << endl;
    cout << "Target Key: " << key << endl << endl;

    // Find occurrences using Recursion
    int first = firstOccurrence(evenArray, 0, size - 1, key);
    int last = lastOccurrence(evenArray, 0, size - 1, key);

    cout << "First occurrence of " << key << " is at index " << first << endl;
    cout << "Last occurrence of " << key << " is at index " << last << endl;

    

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Array elements: 1 2 3 3 3 3 3 3 3 3 5
Target Key: 3

First occurrence of 3 is at index 2
Last occurrence of 3 is at index 9
*/