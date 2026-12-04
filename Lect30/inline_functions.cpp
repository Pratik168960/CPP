/*
LECTURE 30: INLINE FUNCTIONS & TERNARY OPERATOR

THE GOAL:
- Understand how Inline Functions reduce function call overhead.
- Use the Ternary Operator (? :) to write concise single-line logic.
- Learn the compiler's rules for accepting or rejecting inline requests.

THE APPROACH:
- Normal function calls push stack frames and create variable copies.
- Declaring 'inline int getMax(int& a, int& b)' requests the compiler to
  replace every call to getMax(a, b) with its body ((a > b) ? a : b)
  before compilation.
- Benefits:
  1. No extra memory usage (no stack frame overhead, plus Pass by Reference).
  2. No function call overhead (faster execution).
  3. High code readability without duplicating logic manually.
- Compiler Rules for Inline Functions:
  - 1 line body      -> Compiler accepts and makes it inline.
  - 2-3 lines body   -> Compiler's discretion (may or may not inline).
  - > 3 lines body   -> Compiler rejects the inline request.

COMPLEXITY:
- Time Complexity: O(1)
- Space Complexity: O(1) (Zero extra call-stack overhead when inlined).
*/

#include <iostream>

using namespace std;

// Inline function with a single-line body using the Ternary Operator
inline int getMax(int& a, int& b) {
    return (a > b) ? a : b;
}

int main() {
    int a = 1, b = 2;
    int ans = 0;

    // Before compilation, getMax(a, b) is replaced by: (a > b) ? a : b
    ans = getMax(a, b);
    cout << "Max of (" << a << ", " << b << "): " << ans << endl;

    a = a + 3; // a becomes 4
    b = b + 1; // b becomes 3

    ans = getMax(a, b);
    cout << "Max of (" << a << ", " << b << "): " << ans << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Max of (1, 2): 2
Max of (4, 3): 4
*/