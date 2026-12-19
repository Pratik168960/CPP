/*
LECTURE 61 (PROBLEM 1): QUEUE REVERSAL

THE GOAL:
- Given a Queue of integers, reverse the order of all its
  elements and return the reversed Queue.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Using an Explicit Stack (Iterative)
  2. Approach 2: Using Recursion (Call Stack)

THE APPROACH:
- Approach 1 (Using Stack):
  1. Pop every element from the front of 'q' and push it into stack<int> s.
  2. Pop every element from the top of 's' and push it back into 'q'.
  3. Because Stack is LIFO, elements re-enter the queue in reverse order.

- Approach 2 (Using Recursion):
  1. Base Case: If (q.empty()) -> return.
  2. Save the front element: int element = q.front(); q.pop();
  3. Recursively reverse the remaining queue: revUsingRecursion(q);
  4. Push the saved element to the rear on backtrack: q.push(element);

TRACE EXAMPLE:
- Input  (Front -> Back): 4 3 1 10 2 6
- Stack  (Bottom -> Top): 4 3 1 10 2 6
- Output (Front -> Back): 6 2 10 1 3 4

COMPLEXITY:
- Approach 1 (Stack):     Time O(N) | Space O(N) (auxiliary stack)
- Approach 2 (Recursion): Time O(N) | Space O(N) (recursion call stack)
*/

#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

// Helper: Print queue elements from Front to Back without modifying original
void printQueue(queue<int> q) {
    cout << "[Front -> Back]: ";
    if (q.empty()) {
        cout << "(empty)";
    }
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;
}

// Helper: Build a queue from a vector
queue<int> buildQueue(const vector<int>& vals) {
    queue<int> q;
    for (int v : vals) {
        q.push(v);
    }
    return q;
}

// ========================================================
// APPROACH 1: USING STACK (Time: O(N), Space: O(N))
// ========================================================
queue<int> revUsingStack(queue<int> q) {
    stack<int> s;

    // Step 1: Move all elements from queue to stack
    while (!q.empty()) {
        int element = q.front();
        q.pop();
        s.push(element);
    }

    // Step 2: Move all elements back from stack to queue (reversed)
    while (!s.empty()) {
        int element = s.top();
        s.pop();
        q.push(element);
    }

    return q;
}

// ========================================================
// APPROACH 2: USING RECURSION (Time: O(N), Space: O(N))
// ========================================================
void revUsingRecursion(queue<int>& q) {
    // Base Case: Empty queue is already reversed
    if (q.empty()) {
        return;
    }

    // Hold front element aside
    int element = q.front();
    q.pop();

    // Recursively reverse remaining queue
    revUsingRecursion(q);

    // Push held element to the rear while unwinding
    q.push(element);
}

int main() {
    vector<int> values = {4, 3, 1, 10, 2, 6};

    // --- Test Case 1: Video Example ---
    queue<int> q1 = buildQueue(values);
    cout << "=== Test Case 1: Standard Queue ===" << endl;
    cout << "Original         ";
    printQueue(q1);

    queue<int> rev1 = revUsingStack(q1);
    cout << "Stack Reversal   ";
    printQueue(rev1);

    queue<int> q2 = buildQueue(values);
    revUsingRecursion(q2);
    cout << "Recur Reversal   ";
    printQueue(q2);

    // --- Test Case 2: Edge Cases (Single Element & Empty) ---
    cout << "\n=== Test Case 2: Edge Cases ===" << endl;
    queue<int> single = buildQueue({99});
    revUsingRecursion(single);
    cout << "Single element   ";
    printQueue(single);

    queue<int> emptyQ;
    cout << "Empty queue      ";
    printQueue(revUsingStack(emptyQ));

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Standard Queue ===
Original         [Front -> Back]: 4 3 1 10 2 6 
Stack Reversal   [Front -> Back]: 6 2 10 1 3 4 
Recur Reversal   [Front -> Back]: 6 2 10 1 3 4 

=== Test Case 2: Edge Cases ===
Single element   [Front -> Back]: 99 
Empty queue      [Front -> Back]: (empty)
*/