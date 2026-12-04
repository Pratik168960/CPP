/*
LECTURE 28: REFERENCE VARIABLES & PASS BY REFERENCE

THE GOAL:
- Understand what a Reference Variable is (same memory, different names).
- Differentiate between Pass by Value and Pass by Reference in functions.
- Understand why Returning a Reference (or Pointer) to a local variable is a bad practice.

THE APPROACH:
- Declare an integer 'i' and create a reference variable 'int& j = i'.
- Increment both 'i' and 'j' to verify they modify the exact same memory block.
- Call update1(int n) [Pass by Value] -> creates a copy, no change in main().
- Call update2(int& n) [Pass by Reference] -> uses same memory, updates original value in main().
- Document func(int a) returning a reference to a local variable as a bad practice
  because local memory is destroyed once the function block ends.

COMPLEXITY:
- Time Complexity: O(1) for reference binding and updates.
- Space Complexity: O(1) auxiliary space (Pass by Reference avoids creating extra copies).
*/

#include <iostream>

using namespace std;

// Pass by Value: Creates a separate copy in memory
void update1(int n) {
    n++;
}

// Pass by Reference: Uses the exact same memory block with a new name
void update2(int& n) {
    n++;
}

/*
// BAD PRACTICE: Returning Reference to a Local Variable
// Warning: 'num' and 'ans' are local to func() and die after the block ends.
int& func(int a) {
    int num = a;
    int& ans = num;
    return ans;
}

// SAME BAD PRACTICE WITH POINTERS:
int* fun(int n) {
    int* ptr = &n;
    return ptr;
}
*/

int main() {
    // --- 1. CREATING A REFERENCE VARIABLE ---
    int i = 5;
    int& j = i; // 'j' is a reference variable pointing to 'i'

    cout << "--- REFERENCE VARIABLE BASICS ---" << endl;
    cout << "Initial i: " << i << " | j: " << j << endl;

    i++;
    cout << "After i++ -> i: " << i << " | j: " << j << endl;

    j++;
    cout << "After j++ -> i: " << i << " | j: " << j << endl;

    // --- 2. PASS BY VALUE VS PASS BY REFERENCE ---
    int n = 5;

    cout << "\n--- PASS BY VALUE (update1) ---" << endl;
    cout << "Before update1: " << n << endl;
    update1(n);
    cout << "After update1:  " << n << " (No change because a copy was modified)" << endl;

    cout << "\n--- PASS BY REFERENCE (update2) ---" << endl;
    cout << "Before update2: " << n << endl;
    update2(n);
    cout << "After update2:  " << n << " (Updated directly in same memory!)" << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- REFERENCE VARIABLE BASICS ---
Initial i: 5 | j: 5
After i++ -> i: 6 | j: 6
After j++ -> i: 7 | j: 7

--- PASS BY VALUE (update1) ---
Before update1: 5
After update1:  5 (No change because a copy was modified)

--- PASS BY REFERENCE (update2) ---
Before update2: 5
After update2:  6 (Updated directly in same memory!)
*/