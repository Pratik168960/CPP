/*
LECTURE 34: RECURSION - FAST EXPONENTIATION (a^b)

THE GOAL:
- Calculate a^b in O(log b) time using Recursive Fast Exponentiation
  instead of an O(b) loop.

THE APPROACH:
- Base Cases:
  1. if (b == 0) return 1;  // Any number to the power 0 is 1
  2. if (b == 1) return a;  // Any number to the power 1 is itself
- Recursive Call (Compute half power ONCE to avoid redundant calls):
  long long ans = power(a, b / 2);
- Combine Result:
  - If b is EVEN: return ans * ans;         // a^b = a^(b/2) * a^(b/2)
  - If b is ODD:  return a * ans * ans;     // a^b = a * a^(b/2) * a^(b/2)
- Trace for power(3, 11):
  power(3, 11) -> power(3, 5) -> power(3, 2) -> power(3, 1) [returns 3]
  Unwinding:
  - power(3, 2)  [even]: 3 * 3 = 9
  - power(3, 5)  [odd]:  3 * 9 * 9 = 243
  - power(3, 11) [odd]:  3 * 243 * 243 = 177147

COMPLEXITY:
- Time Complexity: O(log b) because the exponent 'b' halves on every recursive call.
- Space Complexity: O(log b) due to the recursion Call Stack depth.
*/

#include <iostream>

using namespace std;

long long power(int a, int b) {
    // Base Case 1: a^0 = 1
    if (b == 0) {
        return 1;
    }

    // Base Case 2: a^1 = a
    if (b == 1) {
        return a;
    }

    // Recursive Call: Compute a^(b / 2)
    long long ans = power(a, b / 2);

    // Check if exponent b is even or odd
    if (b % 2 == 0) {
        return ans * ans;
    } else {
        return a * ans * ans;
    }
}

int main() {
    int a, b;
    cout << "Enter base (a) and exponent (b): ";
    cin >> a >> b;

    long long ans = power(a, b);
    cout << a << "^" << b << " = " << ans << endl;

    return 0;
}

/* 
EXPECTED CONSOLE OUTPUT:
Enter base (a) and exponent (b): 3 11
3^11 = 177147
*/