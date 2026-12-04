/*
LECTURE 30: GLOBAL VARIABLES VS LOCAL VARIABLES

THE GOAL:
- Understand how to share a single variable across multiple functions.
- Differentiate between Local Scope (block-level) and Global Scope.
- Understand why using Global Variables is considered a bad practice
  and why Reference Variables are preferred instead.

THE APPROACH:
- Declare a global variable 'int score = 15;' outside all functions.
- Access 'score' inside main(), a(), and b() to prove its global scope.
- Modify 'score++' inside a() to demonstrate the core danger: the change
  affects every other function (like b() and main()) unexpectedly.
- Demonstrate block-level local scope using an inner { int i = 2; } block
  that shadows the outer 'i' only within its braces.
- Demonstrate sharing a local variable cleanly using Pass by Reference (int& i).

COMPLEXITY:
- Time Complexity: O(1)
- Space Complexity: O(1)
*/

#include <iostream>

using namespace std;

// GLOBAL VARIABLE: Accessible by every function in the program
// Bad Practice : Anyone can modify it, leading to unexpected behavior
int score = 15;

void a(int& i) {
    cout << "In function a() -> score: " << score << endl;

    // DANGER: Modifying global variable affects all other functions!
    score++;

    // Local variable: dies as soon as function a() finishes
    char ch = 'a';

    cout << "In function a() -> shared reference i: " << i << endl;
}

void b(int& i) {
    // Receives updated score (16) because a() modified the global variable
    cout << "In function b() -> score: " << score << endl;
    cout << "In function b() -> shared reference i: " << i << endl;
}

int main() {
    cout << "In main() -> initial score: " << score << endl;

    // Local variable to main()
    int i = 5;

    // Recommended way to share 'i' across functions: Reference Variable (int&)
    a(i);
    b(i);

    cout << "In main() -> score after a() modified it: " << score << endl;

    // --- LOCAL BLOCK SCOPE DEMO ---
    {
        int i = 2; // Shadows outer 'i' ONLY inside this block
        cout << "\nInside inner block -> i: " << i << endl;
    }
    cout << "Back in main()     -> i: " << i << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
In main() -> initial score: 15
In function a() -> score: 15
In function a() -> shared reference i: 5
In function b() -> score: 16
In function b() -> shared reference i: 5
In main() -> score after a() modified it: 16

Inside inner block -> i: 2
Back in main()     -> i: 5
*/