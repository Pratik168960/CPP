/*
LECTURE 27: DOUBLE POINTERS & FUNCTIONS

THE GOAL:
- Understand why pointers require a specific data type (int*, char*, etc.).
- Create and dereference double pointers (int**) and trace their memory map.
- Understand how passing a double pointer to a function behaves under
  three different update operations.

THE APPROACH:
- Why not a generic 'pointer' keyword?
  1. Tells us what type of data the pointer points to.
  2. Tells the compiler how many bytes to consider in memory (e.g., 4 bytes for int).
- Memory Map Example:
  - i  (addr: 710) -> stores 5
  - p  (addr: 820) -> stores 710  (points to i)
  - p2 (addr: 940) -> stores 820  (points to p)
- In update(int **p2):
  - Case 1 (p2 = p2 + 1):   Modifies local copy only -> NO change in main().
  - Case 2 (*p2 = *p2 + 1): Modifies value at p2 (which is p) -> p changes in main().
  - Case 3 (**p2 = **p2 + 1): Modifies value at *p2 (which is i) -> i changes in main().

COMPLEXITY:
- Time Complexity: O(1) for all pointer creations, dereferencing, and updates.
- Space Complexity: O(1) auxiliary space (8 bytes per pointer on 64-bit systems).
*/

#include <iostream>

using namespace std;

void update(int **p2) {
    // CASE 1: No change in main() (only local copy of p2 changes)
    // p2 = p2 + 1;

    // CASE 2: Changes 'p' in main() (address stored in p increments by 4 bytes)
    // *p2 = *p2 + 1;

    // CASE 3: Changes 'i' in main() (value of i increments from 5 to 6)
    **p2 = **p2 + 1;
}

int main() {
    int i = 5;
    int* p = &i; // just add a star to the previous variable's data type for pointer
    int** p2 = &p;

    cout << "--- PRINTING VALUE OF i (5) ---" << endl;
    cout << "i: " << i << endl;
    cout << "*p: " << *p << endl;
    cout << "**p2: " << **p2 << endl;

    cout << "\n--- PRINTING ADDRESS OF i ---" << endl;
    cout << "&i: " << &i << endl;
    cout << "p: " << p << endl;
    cout << "*p2: " << *p2 << endl;

    cout << "\n--- PRINTING ADDRESS OF p ---" << endl;
    cout << "&p: " << &p << endl;
    cout << "p2: " << p2 << endl;

    cout << "\n--- DOUBLE POINTER WITH FUNCTION ---" << endl;
    cout << "Before update -> i: " << i << " | p: " << p << " | p2: " << p2 << endl;
    
    update(p2);
    
    cout << "After update  -> i: " << i << " | p: " << p << " | p2: " << p2 << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT (Addresses will vary):
--- PRINTING VALUE OF i (5) ---
i: 5
*p: 5
**p2: 5

--- PRINTING ADDRESS OF i ---
&i: 0x7ffee4b5c9ac
p: 0x7ffee4b5c9ac
*p2: 0x7ffee4b5c9ac

--- PRINTING ADDRESS OF p ---
&p: 0x7ffee4b5c9a0
p2: 0x7ffee4b5c9a0

--- DOUBLE POINTER WITH FUNCTION ---
Before update -> i: 5 | p: 0x7ffee4b5c9ac | p2: 0x7ffee4b5c9a0
After update  -> i: 6 | p: 0x7ffee4b5c9ac | p2: 0x7ffee4b5c9a0
*/