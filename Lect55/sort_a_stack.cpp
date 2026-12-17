/*
LECTURE 55 (PROBLEM 6): SORT A STACK USING RECURSION

THE GOAL:
- Given a Stack of integers, sort it in-place using recursion
  so that the largest element is at the top and the smallest
  element is at the bottom.

THE APPROACH (Recursion + Sorted Insert):
- Helper function sortedInsert(s, num):
  1. Base Case:
     If (s.empty() || s.top() <= num):
     We found the exact sorted spot -> push 'num' and return.
  2. Recursive Step:
     - Save top element (which is larger than 'num'): int n = s.top(); s.pop();
     - Recursively insert 'num' deeper: sortedInsert(s, num);
     - Restore the saved larger element: s.push(n);

- Main function sortStack(s):
  1. Base Case: If s.empty() -> return.
  2. Save top element: int num = s.top(); s.pop();
  3. Recursively sort the remaining stack: sortStack(s);
  4. Insert 'num' into its correct sorted position: sortedInsert(s, num);

TRACE EXAMPLE:
- Input Stack (Top -> Bottom): [5, -2, 9, -7, 3]
- Pop down to empty, then insert while unwinding:
  * sortedInsert([], 3)                 -> [3]
  * sortedInsert([3], -7)               -> [3, -7]
  * sortedInsert([3, -7], 9)            -> [9, 3, -7]
  * sortedInsert([9, 3, -7], -2)        -> [9, 3, -2, -7]
  * sortedInsert([9, 3, -2, -7], 5)     -> [9, 5, 3, -2, -7]
- Output Stack (Top -> Bottom): [9, 5, 3, -2, -7]

COMPLEXITY:
- Time Complexity:  O(N^2) — N elements, each sortedInsert takes up to O(N).
- Space Complexity: O(N)   — recursion call stack depth up to N frames.
*/

#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Helper: Insert 'num' into an already-sorted stack (largest on top)
void sortedInsert(stack<int> &s, int num)
{
    // Base Case: Empty stack OR top element is <= num
    if (s.empty() || s.top() <= num)
    {
        s.push(num);
        return;
    }

    int n = s.top();
    s.pop();

    // Recursive call until a valid spot is found
    sortedInsert(s, num);

    // Push the larger element back on top
    s.push(n);
}

// Main function: Sort the stack using recursion
void sortStack(stack<int> &s)
{
    // Base Case: Empty stack is already sorted
    if (s.empty())
    {
        return;
    }

    int num = s.top();
    s.pop();

    // Recursively sort the remaining stack
    sortStack(s);

    // Insert the removed element in sorted order
    sortedInsert(s, num);
}

// Helper to print stack contents from Top to Bottom
void printStack(stack<int> s)
{
    cout << "[Top -> Bottom]: ";
    while (!s.empty())
    {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

int main()
{
    // --- Test Case 1: Mixed Positive and Negative Numbers (Video Example) ---
    stack<int> st1;
    vector<int> vals1 = {3, -7, 9, -2, 5}; // 5 is on top
    for (int v : vals1)
    {
        st1.push(v);
    }

    cout << "=== Test Case 1: Mixed Integers ===" << endl;
    cout << "Before sorting ";
    printStack(st1);
    sortStack(st1);
    cout << "After sorting  ";
    printStack(st1);

    // --- Test Case 2: Stack with Duplicate Elements ---
    stack<int> st2;
    vector<int> vals2 = {4, 1, 3, 1, 4, 2};
    for (int v : vals2)
    {
        st2.push(v);
    }

    cout << "\n=== Test Case 2: Duplicate Elements ===" << endl;
    cout << "Before sorting ";
    printStack(st2);
    sortStack(st2);
    cout << "After sorting  ";
    printStack(st2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Mixed Integers ===
Before sorting [Top -> Bottom]: 5 -2 9 -7 3
After sorting  [Top -> Bottom]: 9 5 3 -2 -7

=== Test Case 2: Duplicate Elements ===
Before sorting [Top -> Bottom]: 2 4 1 3 1 4
After sorting  [Top -> Bottom]: 4 4 3 2 1 1
*/