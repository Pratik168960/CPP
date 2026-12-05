/*
LECTURE 32: RECURSION - FIBONACCI NUMBER (LEETCODE 509)

THE GOAL:
- Find the nth Fibonacci number using Recursion (0-based indexing).
- Understand multi-branching Recursion Trees (2 recursive calls per step).

THE APPROACH:
- Fibonacci Series (0-indexed):
  Index: 0  1  2  3  4  5  6   7   8
  Value: 0  1  1  2  3  5  8  13  21
- Base Cases (Mandatory):
  - if (n == 0) return 0;
  - if (n == 1) return 1;
- Recurrence Relation:
  f(n) = f(n - 1) + f(n - 2)
- Recursion Tree Trace for fib(3):
            fib(3) -> returns 1 + 1 = 2
           /      \
       fib(2)    fib(1) -> returns 1
      /      \
  fib(1)    fib(0)
  (ret 1)   (ret 0)

HOMEWORK:
- Implement the iterative version using a 'for' loop in O(N) time and O(1) space.

COMPLEXITY:
- Time Complexity: O(2^N) because each call branches into 2 recursive calls.
- Space Complexity: O(N) for the maximum depth of the Call Stack.
*/

#include <iostream>

using namespace std;

int fib(int n) {
    // Base Cases
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }

    // Recursive Relation: f(n) = f(n - 1) + f(n - 2)
    int ans = fib(n - 1) + fib(n - 2);
    return ans;
}

int main() {
    int n;
    cout << "Enter n (0-based index) to find the nth Fibonacci number: ";
    cin >> n;

    cout << "Fibonacci(" << n << ") = " << fib(n) << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter n (0-based index) to find the nth Fibonacci number: 8
Fibonacci(8) = 21
*/