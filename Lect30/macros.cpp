/*
LECTURE 30: MACROS (#define PREPROCESSOR DIRECTIVE)

THE GOAL:
- Understand what a Macro is and how #define works before compilation.
- Compare Macros with normal variables in terms of memory and immutability.

THE APPROACH:
- Define a macro using '#define PI 3.14' (no semicolon at the end).
- Before compilation, the preprocessor replaces every occurrence of 'PI'
  in the source code with '3.14'.
- Benefits:
  1. Zero extra storage/memory used (unlike 'double pi = 3.14' which takes 8 bytes).
  2. Immutable: Attempting 'PI = PI + 1' throws a compile-time error.
  3. Easy to maintain across large codebases by editing one line.

HOMEWORK TOPIC:
- Macros and its Types (Object-like, Chain, Multi-line, Function-like) on GFG.

COMPLEXITY:
- Time Complexity: O(1)
- Space Complexity: O(1) (Macro itself consumes 0 bytes at runtime).
*/

#include <iostream>

using namespace std;

// Defining a Macro (No semicolon at the end)
// Macro : a piece of code in a program that is replaced by value of macro before compilation
#define PI 3.14

int main() {
    int r = 5;

    // Using a normal variable would take 8 bytes of memory and could be modified:
    // double pi = 3.14;
    // pi = pi + 1; // Allowed for variables, risky for constants

    // PI = PI + 1; // COMPILE ERROR: Macros cannot be modified!

    double area = PI * r * r;

    cout << "Radius: " << r << endl;
    cout << "Area of circle: " << area << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Radius: 5
Area of circle: 78.5
*/