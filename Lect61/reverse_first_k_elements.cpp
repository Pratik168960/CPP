/*
LECTURE 61 (PROBLEM 3): REVERSE FIRST K ELEMENTS OF QUEUE

THE GOAL:
- Given a Queue of N integers and an integer K, reverse the order
  of the first K elements while leaving the remaining (N - K)
  elements in their original relative order.

THE APPROACH (3-Step Stack + Queue Rotation):
- Edge Case: If (K <= 0 || K > q.size()), return 'q' unchanged.
- Step 1: Pop the first K elements from 'q' and push them into stack<int> s.
- Step 2: Pop all elements from 's' and push them to the back of 'q'.
          (Now the reversed K elements sit at the rear of 'q'.)
- Step 3: Fetch the remaining (N - K) elements from the front of 'q'
          and push them to the back of 'q' so the reversed K elements
          rotate back to the front.

TRACE EXAMPLE (q = [1, 2, 3, 4, 5], K = 3):
- Step 1: q = [4, 5]          | s (Bottom -> Top) = [1, 2, 3]
- Step 2: q = [4, 5, 3, 2, 1] | s = []
- Step 3 (rotate t = 5 - 3 = 2 elements):
          * move 4 -> [5, 3, 2, 1, 4]
          * move 5 -> [3, 2, 1, 4, 5]
- Output: 3 2 1 4 5

COMPLEXITY:
- Time Complexity:  O(N) — O(K) + O(K) + O(N - K) = O(N + K) -> O(N).
- Space Complexity: O(K) — stack holds exactly K elements.
*/

#include <iostream>
#include <queue>
#include <stack>
#include <vector>

using namespace std;

// Helper: Print queue elements from Front to Back
void printQueue(queue<int> q) {
    cout << "[Front -> Back]: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << endl;
}

queue<int> modifyQueue(queue<int> q, int k) {
    int n = (int)q.size();

    // Edge Case: invalid or out-of-range k
    if (k <= 0 || k > n) {
        return q;
    }

    stack<int> s;

    // Step 1: Pop first k elements from queue and put into stack
    for (int i = 0; i < k; i++) {
        int val = q.front();
        q.pop();
        s.push(val);
    }

    // Step 2: Pop elements from stack and push back into queue
    while (!s.empty()) {
        int val = s.top();
        s.pop();
        q.push(val);
    }

    // Step 3: Fetch first (n - k) elements from queue and push to back
    int t = n - k;
    while (t--) {
        int val = q.front();
        q.pop();
        q.push(val);
    }

    return q;
}

void runTestCase(const string& title, const vector<int>& vals, int k) {
    queue<int> q;
    for (int v : vals) {
        q.push(v);
    }
    cout << "=== " << title << " (K = " << k << ") ===" << endl;
    cout << "Before ";
    printQueue(q);
    cout << "After  ";
    printQueue(modifyQueue(q, k));
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Example", {1, 2, 3, 4, 5}, 3);
    runTestCase("Test Case 2: K = 1",           {1, 2, 3, 4, 5}, 1);
    runTestCase("Test Case 3: K = N",           {1, 2, 3, 4, 5}, 5);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Example (K = 3) ===
Before [Front -> Back]: 1 2 3 4 5 
After  [Front -> Back]: 3 2 1 4 5 

=== Test Case 2: K = 1 (K = 1) ===
Before [Front -> Back]: 1 2 3 4 5 
After  [Front -> Back]: 1 2 3 4 5 

=== Test Case 3: K = N (K = 5) ===
Before [Front -> Back]: 1 2 3 4 5 
After  [Front -> Back]: 5 4 3 2 1 
*/