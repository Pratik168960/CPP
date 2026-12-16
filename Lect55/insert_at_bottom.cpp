/*
LECTURE 55 (PROBLEM 4): INSERT ELEMENT AT BOTTOM OF STACK

THE GOAL:
- Given a Stack of integers 'myStack' and an integer 'x',
  insert 'x' at the very bottom of the stack while keeping
  all existing elements in their exact original order.

THE APPROACH (Recursion):
- Helper function solve(s, x):
  1. Base Case:
     If (s.empty()):
     The stack is now empty, so the top IS the bottom -> call s.push(x) and return.
  2. Recursive Step:
     - Save top element: int num = s.top();
     - Pop top element:  s.pop();
     - Recurse:          solve(s, x);
     - Restore element:  s.push(num);

TRACE EXAMPLE:
- Input Stack (Top -> Bottom): [7, 1, 4, 5], x = 9
- Pop 5 -> Pop 4 -> Pop 1 -> Pop 7 -> Stack is empty!
- Base Case: push 9 -> [9]
- Backtrack: push 7 -> push 1 -> push 4 -> push 5
- Output Stack (Top -> Bottom): [7, 1, 4, 5, 9]

COMPLEXITY:
- Time Complexity:  O(N) — pops all N elements once and pushes them back.
- Space Complexity: O(N) — recursion call stack uses N frames.
*/

#include <iostream>
#include <stack>
#include <vector>

using namespace std;

void solveInsertAtBottom(stack<int>& s, int x) {
    // Base Case: Stack is empty -> push 'x' at the bottom
    if (s.empty()) {
        s.push(x);
        return;
    }

    // Store top element aside
    int num = s.top();
    s.pop();

    // Recursive Call
    solveInsertAtBottom(s, x);

    // Push the saved element back on top
    s.push(num);
}

stack<int> pushAtBottom(stack<int>& myStack, int x) {
    solveInsertAtBottom(myStack, x);
    return myStack;
}

// Helper to print stack from Top to Bottom
void printStack(stack<int> s) {
    cout << "[Top -> Bottom]: ";
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

int main() {
    stack<int> st;
    // Bottom -> Top: 5, 4, 1, 7 (so 7 is on top)
    vector<int> vals = {5, 4, 1, 7};
    for (int v : vals) {
        st.push(v);
    }

    int x = 9;
    cout << "Before inserting " << x << " at bottom ";
    printStack(st);

    st = pushAtBottom(st, x);

    cout << "After inserting  " << x << " at bottom ";
    printStack(st);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Before inserting 9 at bottom [Top -> Bottom]: 7 1 4 5 
After inserting  9 at bottom [Top -> Bottom]: 7 1 4 5 9 
*/