/*
LECTURE 55 (PROBLEM 2): DELETE MIDDLE ELEMENT FROM STACK

THE GOAL:
- Given a Stack of integers and its total size 'N', remove the
  middle element (at 0-based depth N/2 from the top) while
  preserving the relative order of all remaining elements.

THE APPROACH (Recursion + Call Stack Backtracking):
- Maintain a depth counter 'count' initialized to 0.
- Helper function solve(inputStack, count, size):
  1. Base Case:
     If (count == size / 2):
     We have reached the middle element -> call inputStack.pop() and return.
  2. Recursive Step:
     - Save the current top element: int num = inputStack.top();
     - Remove it temporarily:        inputStack.pop();
     - Recurse deeper:               solve(inputStack, count + 1, size);
     - Restore saved element:        inputStack.push(num);

TRACE EXAMPLE (Odd Size N = 5):
- Stack (Top -> Bottom): [4, 8, 12, 9, 5], size = 5, target depth = 5/2 = 2
- count = 0: save 4, pop -> recurse
- count = 1: save 8, pop -> recurse
- count = 2: count == 2 -> pop 12 (middle) and return
- Backtrack: push 8, then push 4
- Final Stack (Top -> Bottom): [4, 8, 9, 5]

COMPLEXITY:
- Time Complexity:  O(N) — traverses down to the middle and backtracks.
- Space Complexity: O(N) — recursion call stack depth up to N/2 frames.
*/

#include <iostream>
#include <stack>
#include <vector>

using namespace std;

void solveDeleteMiddle(stack<int>& inputStack, int count, int size) {
    // Base Case: Reached the middle element
    if (count == size / 2) {
        inputStack.pop();
        return;
    }

    // Store top element aside before popping
    int num = inputStack.top();
    inputStack.pop();

    // Recursive Call to reach the middle element
    solveDeleteMiddle(inputStack, count + 1, size);

    // Restore the saved element on the way back
    inputStack.push(num);
}

void deleteMiddle(stack<int>& inputStack, int N) {
    int count = 0;
    solveDeleteMiddle(inputStack, count, N);
}

// Helper to print stack contents from Top to Bottom without destroying it
void printStack(stack<int> s) {
    cout << "[Top -> Bottom]: ";
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

int main() {
    // --- Test Case 1: Odd-Sized Stack (5 elements) ---
    stack<int> st1;
    vector<int> vals1 = {5, 9, 12, 8, 4}; // 4 is on top, 12 is middle
    for (int v : vals1) {
        st1.push(v);
    }

    cout << "=== Test Case 1: Odd-Sized Stack (N = 5) ===" << endl;
    cout << "Before deletion ";
    printStack(st1);
    deleteMiddle(st1, st1.size());
    cout << "After deletion  ";
    printStack(st1);

    // --- Test Case 2: Even-Sized Stack (4 elements) ---
    stack<int> st2;
    vector<int> vals2 = {5, 6, 7, 8}; // 8 is on top, 6 is at depth 4/2 = 2
    for (int v : vals2) {
        st2.push(v);
    }

    cout << "\n=== Test Case 2: Even-Sized Stack (N = 4) ===" << endl;
    cout << "Before deletion ";
    printStack(st2);
    deleteMiddle(st2, st2.size());
    cout << "After deletion  ";
    printStack(st2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Odd-Sized Stack (N = 5) ===
Before deletion [Top -> Bottom]: 4 8 12 9 5 
After deletion  [Top -> Bottom]: 4 8 9 5 

=== Test Case 2: Even-Sized Stack (N = 4) ===
Before deletion [Top -> Bottom]: 8 7 6 5 
After deletion  [Top -> Bottom]: 8 7 5 
*/