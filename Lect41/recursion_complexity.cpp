/*
LECTURE 41: TIME & SPACE COMPLEXITY OF RECURSIVE ALGOS

THE GOAL:
- Derive Time Complexity of recursive algorithms using
  Recurrence Relations and Recursion Trees.
- Derive Space Complexity using Maximum Call Stack Depth
  at any single point in time (+ auxiliary heap memory).

KEY FORMULAS & DERIVATIONS:

1. FACTORIAL -> factorial(n)
   - Recurrence: T(n) = T(n - 1) + k
   - Expansion:  T(n) = k + k + ... (n times) -> O(N)
   - Space:      Max N frames waiting on Call Stack -> O(N)

2. BINARY SEARCH -> binarySearch(arr, s, e, key)
   - Recurrence: T(n) = T(n / 2) + k
   - Expansion:  Runs until n / 2^a = 1 -> a = log2(n) -> O(log N)
   - Space:      Max log2(N) frames on Call Stack -> O(log N)

3. MERGE SORT -> mergeSort(arr, s, e)
   - Recurrence: T(n) = 2 * T(n / 2) + k * n
   - Expansion:  log2(n) levels, each doing O(n) merge work -> O(N log N)
   - Space:      Temp arrays O(N) + Call Stack O(log N) -> O(N)

4. FIBONACCI -> fib(n)
   - Recurrence: T(n) = T(n - 1) + T(n - 2) + k
   - Expansion:  Binary recursion tree with ~2^n nodes -> O(2^N)
   - Space:      Left subtree unwinds & frees stack frames BEFORE
                 right subtree executes -> Max depth = N -> O(N)
                 (COMMON INTERVIEW TRAP: Space is O(N), NOT O(2^N)!)

HOMEWORK (LECTURE 41):
- Calculate the Time & Space Complexity for every problem solved
  in the 10-Day Recursion Challenge (Lectures 31 to 40).
*/

#include <iostream>

using namespace std;

// 1. Time: O(N) | Space: O(N)
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);
}

// 2. Time: O(log N) | Space: O(log N)
bool binarySearch(int arr[], int s, int e, int key) {
    if (s > e) return false;
    int mid = s + (e - s) / 2;
    if (arr[mid] == key) return true;
    if (arr[mid] < key) return binarySearch(arr, mid + 1, e, key);
    return binarySearch(arr, s, mid - 1, key);
}

// 3. Time: O(2^N) | Space: O(N)
int fibonacci(int n) {
    if (n == 0 || n == 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    cout << "Factorial(5)   [Time: O(N),     Space: O(N)]     = " << factorial(5) << endl;

    int arr[5] = {2, 4, 6, 8, 10};
    cout << "BinarySearch   [Time: O(log N), Space: O(log N)] = "
         << (binarySearch(arr, 0, 4, 8) ? "Found" : "Not Found") << endl;

    cout << "Fibonacci(6)   [Time: O(2^N),   Space: O(N)]     = " << fibonacci(6) << endl;
    cout << "MergeSort      [Time: O(NlogN), Space: O(N)]   " << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Factorial(5)   [Time: O(N),     Space: O(N)]     = 120
BinarySearch   [Time: O(log N), Space: O(log N)] = Found
Fibonacci(6)   [Time: O(2^N),   Space: O(N)]     = 8
MergeSort      [Time: O(NlogN), Space: O(N)]    
*/