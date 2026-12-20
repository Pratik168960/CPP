/*
LECTURE 61 (PROBLEM 6): INTERLEAVE FIRST HALF OF QUEUE
WITH SECOND HALF

THE GOAL:
- Given a Queue of EVEN length N, rearrange its elements by
  interleaving the first half with the second half:
  [a1, a2, ..., a(n/2), b1, b2, ..., b(n/2)]
  -> [a1, b1, a2, b2, ..., a(n/2), b(n/2)]
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Using an Auxiliary Queue
  2. Approach 2: Using Only a Stack (Double-Reversal Technique)

THE APPROACH:
- Approach 1 (Using Auxiliary Queue):
  1. Move the first N/2 elements from 'q' into 'newQ'.
  2. While (!newQ.empty()):
     - Pop from 'newQ' and push to back of 'q'.
     - Pop from front of 'q' and push to back of 'q'.

- Approach 2 (Using Only a Stack - 5 Steps):
  1. Move first N/2 elements from 'q' to stack 's'. (Order reversed in 's'.)
  2. Pop all elements from 's' and push to back of 'q'.
  3. Rotate the first N/2 elements (second half) from front to back of 'q'.
  4. Move first N/2 elements (first half, now reversed) back into 's'.
     (Double reversal puts a1 right on top of 's'!)
  5. While (!s.empty()):
     - Pop s.top() and push to back of 'q'.
     - Pop q.front() and push to back of 'q'.

TRACE EXAMPLE (q = [11, 12, 13, 14, 15, 16, 17, 18], half = 4):
- Step 1: q = [15,16,17,18]             | s (B->T) = [11,12,13,14]
- Step 2: q = [15,16,17,18,14,13,12,11] | s = []
- Step 3: q = [14,13,12,11,15,16,17,18] | s = []
- Step 4: q = [15,16,17,18]             | s (B->T) = [14,13,12,11] (top = 11)
- Step 5: q = [11,15,12,16,13,17,14,18]

COMPLEXITY:
- Approach 1 (Queue): Time O(N) | Space O(N) (auxiliary queue of size N/2)
- Approach 2 (Stack): Time O(N) | Space O(N) (auxiliary stack of size N/2)
*/

#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

// Helper: Build a queue from a vector
queue<int> buildQueue(const vector<int>& vals) {
    queue<int> q;
    for (int v : vals) {
        q.push(v);
    }
    return q;
}

// Helper: Print queue from Front to Back
void printQueue(queue<int> q) {
    cout << "[Front -> Back]: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;
}

// ========================================================
// APPROACH 1: USING AUXILIARY QUEUE (Time: O(N), Space: O(N))
// ========================================================
void interleaveUsingQueue(queue<int>& q) {
    int n = (int)q.size();
    if (n == 0 || n % 2 != 0) {
        return; // Requires even number of elements
    }

    int half = n / 2;
    queue<int> newQ;

    // Step 1: Fetch first half into newQ
    for (int i = 0; i < half; i++) {
        newQ.push(q.front());
        q.pop();
    }

    // Step 2: Interleave newQ (first half) and remaining q (second half)
    while (!newQ.empty()) {
        int val = newQ.front();
        newQ.pop();
        q.push(val);

        val = q.front();
        q.pop();
        q.push(val);
    }
}

// ========================================================
// APPROACH 2: USING ONLY A STACK (Time: O(N), Space: O(N))
// ========================================================
void interleaveUsingStack(queue<int>& q) {
    int n = (int)q.size();
    if (n == 0 || n % 2 != 0) {
        return; // Requires even number of elements
    }

    int half = n / 2;
    stack<int> s;

    // Step 1: Push first half into stack
    for (int i = 0; i < half; i++) {
        s.push(q.front());
        q.pop();
    }

    // Step 2: Push stack elements back to rear of queue
    while (!s.empty()) {
        q.push(s.top());
        s.pop();
    }

    // Step 3: Rotate second half from front to rear
    for (int i = 0; i < half; i++) {
        q.push(q.front());
        q.pop();
    }

    // Step 4: Push reversed first half into stack (restores original order on top)
    for (int i = 0; i < half; i++) {
        s.push(q.front());
        q.pop();
    }

    // Step 5: Interleave stack top (first half) with queue front (second half)
    while (!s.empty()) {
        q.push(s.top());
        s.pop();

        q.push(q.front());
        q.pop();
    }
}

int main() {
    // --- Test Case 1: Video Example (8 elements) ---
    vector<int> vals1 = {11, 12, 13, 14, 15, 16, 17, 18};
    queue<int> q1 = buildQueue(vals1);
    queue<int> q2 = buildQueue(vals1);

    cout << "=== Test Case 1: Video Example (N = 8) ===" << endl;
    cout << "Original         ";
    printQueue(q1);

    interleaveUsingQueue(q1);
    cout << "Using Queue      ";
    printQueue(q1);

    interleaveUsingStack(q2);
    cout << "Using Stack      ";
    printQueue(q2);

    // --- Test Case 2: Small Even Queue (4 elements) ---
    vector<int> vals2 = {1, 2, 3, 4};
    queue<int> q3 = buildQueue(vals2);
    cout << "\n=== Test Case 2: Small Queue (N = 4) ===" << endl;
    cout << "Original         ";
    printQueue(q3);
    interleaveUsingStack(q3);
    cout << "Using Stack      ";
    printQueue(q3);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Example (N = 8) ===
Original         [Front -> Back]: 11 12 13 14 15 16 17 18 
Using Queue      [Front -> Back]: 11 15 12 16 13 17 14 18 
Using Stack      [Front -> Back]: 11 15 12 16 13 17 14 18 

=== Test Case 2: Small Queue (N = 4) ===
Original         [Front -> Back]: 1 2 3 4 
Using Stack      [Front -> Back]: 1 3 2 4 
*/