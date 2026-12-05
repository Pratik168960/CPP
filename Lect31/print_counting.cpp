/*
LECTURE 31: RECURSION - PRINT COUNTING (TAIL VS HEAD)

THE GOAL:
- Print counting from n down to 1 (Tail Recursion) and 1 up to n (Head Recursion).
- Understand how simply moving the recursive call above or below the processing
  step completely reverses the output via the Call Stack.

THE APPROACH:
- Base Case (Mandatory):
  if (n == 0) return;  --> Stops recursion when n reaches 0.
- Tail Recursion (Processing -> Recursive Relation):
  1. Print n
  2. Call printTail(n - 1)
  - Output for n = 5: 5 4 3 2 1
- Head Recursion (Recursive Relation -> Processing):
  1. Call printHead(n - 1)
  2. Print n (executes while the Call Stack unwinds)
  - Call Stack trace for n = 3:
    Calls:     printHead(3) -> printHead(2) -> printHead(1) -> printHead(0) [returns]
    Unwinding: prints 1 -> prints 2 -> prints 3
  - Output for n = 5: 1 2 3 4 5

COMPLEXITY:
- Time Complexity: O(N) because N recursive calls are made from n down to 0.
- Space Complexity: O(N) due to N function frames on the Call Stack.
*/

#include <iostream>

using namespace std;

// TAIL RECURSION: Prints n, n-1, ..., 1
void printTail(int n) {
    // Base Case
    if (n == 0) {
        return;
    }

    // Processing
    cout << n << " ";

    // Recursive Relation (at the end -> Tail Recursion)
    printTail(n - 1);
}

// HEAD RECURSION: Prints 1, 2, ..., n
void printHead(int n) {
    // Base Case
    if (n == 0) {
        return;
    }

    // Recursive Relation (before processing -> Head Recursion)
    printHead(n - 1);

    // Processing (runs while returning from base case)
    cout << n << " ";
}

int main() {
    int n;
    cout << "Enter n: ";
    cin >> n;

    cout << "\n--- TAIL RECURSION (n to 1) ---" << endl;
    printTail(n);
    cout << endl;

    cout << "\n--- HEAD RECURSION (1 to n) ---" << endl;
    printHead(n);
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter n: 5

--- TAIL RECURSION (n to 1) ---
5 4 3 2 1

--- HEAD RECURSION (1 to n) ---
1 2 3 4 5
*/