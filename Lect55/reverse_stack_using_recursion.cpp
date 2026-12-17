/*
LECTURE 55 (PROBLEM 5): REVERSE A STACK USING RECURSION

THE GOAL:
- Given a Stack of integers, reverse the order of its elements
  in-place using recursion (without allocating another explicit stack).

THE APPROACH (Recursion + Insert at Bottom):
- Helper function insertAtBottom(s, element):
  1. Base Case: If s.empty() -> s.push(element) and return.
  2. Save top element in 'num', pop it, recurse insertAtBottom(s, element),
     then push 'num' back on top.
- Main function reverseStack(s):
  1. Base Case: If s.empty() -> return.
  2. Save the current top element: int num = s.top(); s.pop();
  3. Recursively reverse the remaining stack: reverseStack(s);
  4. Place the saved top element at the bottom: insertAtBottom(s, num);

TRACE EXAMPLE:
- Input Stack (Top -> Bottom): [9, 7, 4, 3]
- Pop 9 -> Pop 7 -> Pop 4 -> Pop 3 -> Empty (Base Case)
- Unwind with insertAtBottom():
  * insertAtBottom([], 3)        -> [3]
  * insertAtBottom([3], 4)       -> [3, 4]
  * insertAtBottom([3, 4], 7)    -> [3, 4, 7]
  * insertAtBottom([3, 4, 7], 9) -> [3, 4, 7, 9]
- Output Stack (Top -> Bottom): [3, 4, 7, 9]

COMPLEXITY (includes homework analysis):
- Time Complexity:  O(N^2) — N calls to insertAtBottom(), each taking up to O(N).
- Space Complexity: O(N)   — maximum recursion call stack depth is N frames.
*/

#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Helper: Insert an element at the bottom of the stack
void insertAtBottom(stack<int>& s, int element) {
    // Base Case: Stack is empty -> current position is the bottom
    if (s.empty()) {
        s.push(element);
        return;
    }

    int num = s.top();
    s.pop();

    // Recursive call to reach the bottom
    insertAtBottom(s, element);

    // Restore saved element on top
    s.push(num);
}

// Main function: Reverse the stack using recursion
void reverseStack(stack<int>& s) {
    // Base Case: Empty stack needs no reversal
    if (s.empty()) {
        return;
    }

    int num = s.top();
    s.pop();

    // Recursively reverse the remaining stack
    reverseStack(s);

    // Insert the previously popped top element at the bottom
    insertAtBottom(s, num);
}

// Helper to print stack contents from Top to Bottom
void printStack(stack<int> s) {
    cout << "[Top -> Bottom]: ";
    if (s.empty()) {
        cout << "(empty)";
    }
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

int main() {
    // --- Test Case 1: Standard Stack ---
    stack<int> st1;
    vector<int> vals = {3, 4, 7, 9}; // 9 is on top
    for (int v : vals) {
        st1.push(v);
    }

    cout << "=== Test Case 1: Standard Stack ===" << endl;
    cout << "Before reverse ";
    printStack(st1);
    reverseStack(st1);
    cout << "After reverse  ";
    printStack(st1);

    // --- Test Case 2: Edge Cases (Single Element & Empty Stack) ---
    stack<int> st2;
    st2.push(42);
    cout << "\n=== Test Case 2: Single-Element Stack ===" << endl;
    cout << "Before reverse ";
    printStack(st2);
    reverseStack(st2);
    cout << "After reverse  ";
    printStack(st2);

    stack<int> st3;
    cout << "\n=== Test Case 3: Empty Stack ===" << endl;
    reverseStack(st3);
    cout << "After reverse  ";
    printStack(st3);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Standard Stack ===
Before reverse [Top -> Bottom]: 9 7 4 3 
After reverse  [Top -> Bottom]: 3 4 7 9 

=== Test Case 2: Single-Element Stack ===
Before reverse [Top -> Bottom]: 42 
After reverse  [Top -> Bottom]: 42 

=== Test Case 3: Empty Stack ===
After reverse  [Top -> Bottom]: (empty)
*/