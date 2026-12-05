/*
LECTURE 31: RECURSION INTRO & FACTORIAL

THE GOAL:
- Understand what Recursion is (a big problem solved via a smaller subproblem).
- Learn the 2 mandatory components: Base Case and Recursive Relation.
- Understand Call Stack execution, Recursion Tree, and why missing a Base Case
  causes Stack Overflow (Segmentation Fault).

THE APPROACH:
- Mathematical relation:
  n! = n * (n - 1)!
  f(n) = n * f(n - 1)   --> Recursive Relation (Mandatory)
- Stopping condition:
  0! = 1
  if (n == 0) return 1; --> Base Case (Mandatory; 'return' is required)
- Breakdown:
  - smallerProblem = factorial(n - 1)
  - biggerProblem  = n * smallerProblem
  - Compact form: return n * factorial(n - 1);
- Call Stack Flow (for n = 3):
  main() -> fact(3) -> fact(2) -> fact(1) -> fact(0) [returns 1]
  Unwinding: fact(1)=1 -> fact(2)=2 -> fact(3)=6 -> printed in main().
- Without Base Case:
  Calls go 3 -> 2 -> 1 -> 0 -> -1 -> -2 ... until Call Stack overflows
  and crashes with a Segmentation Fault.

COMPLEXITY:
- Time Complexity: O(N) because N recursive calls are made from n down to 0.
- Space Complexity: O(N) due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

int factorial(int n) {
    // Base Case (Mandatory: stops recursion & prevents Segmentation Fault)
    if (n == 0) {
        return 1;
    }

    // Recursive Relation: f(n) = n * f(n - 1)
    int smallerProblem = factorial(n - 1);
    int biggerProblem = n * smallerProblem;

    return biggerProblem;

    // Compact one-liner alternative:
    // return n * factorial(n - 1);
}

int main() {
    int n;
    cout << "Enter a number to find its factorial: ";
    cin >> n;

    int ans = factorial(n);
    cout << "Factorial of " << n << " is: " << ans << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter a number to find its factorial: 5
Factorial of 5 is: 120
*/