/*
LECTURE 31: RECURSION - POWER OF 2 (2^n)

THE GOAL:
- Calculate 2^n using Recursion by identifying the Base Case
  and Recurrence Relation.

THE APPROACH:
- Mathematical breakdown:
  2^4 = 2 * 2^3
  2^n = 2 * 2^(n - 1)
- Recursive Relation (Mandatory):
  f(n) = 2 * f(n - 1)
  - smallerProblem = power(n - 1)
  - biggerProblem  = 2 * smallerProblem
- Base Case (Mandatory):
  2^0 = 1  -->  if (n == 0) return 1;
- Compact one-liner:
  return 2 * power(n - 1);

COMPLEXITY:
- Time Complexity: O(N) because N recursive calls are made from n down to 0.
- Space Complexity: O(N) due to N stack frames on the Call Stack.
*/

#include <iostream>

using namespace std;

int power(int n) {
    // Base Case: 2^0 = 1
    if (n == 0) {
        return 1;
    }

    // Recursive Relation: f(n) = 2 * f(n - 1)
    int smallerProblem = power(n - 1);
    int biggerProblem = 2 * smallerProblem;

    return biggerProblem;

    // Compact alternative:
    // return 2 * power(n - 1);
}

int main() {
    int n;
    cout << "Enter the exponent n to calculate 2^n: ";
    cin >> n;

    int ans = power(n);
    cout << "2^" << n << " = " << ans << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter the exponent n to calculate 2^n: 5
2^5 = 32
*/