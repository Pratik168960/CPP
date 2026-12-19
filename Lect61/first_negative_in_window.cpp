/*
LECTURE 61 (PROBLEM 2): FIRST NEGATIVE INTEGER IN EVERY
WINDOW OF SIZE K

THE GOAL:
- Given an array A of size N and a window size K, find the
  first negative integer for every contiguous window of size K.
- If a window contains no negative integer, output 0 for it.

THE APPROACH (Sliding Window Using Deque of Indices):
- Why Store Indices in the Deque?
  Storing indices lets us instantly detect when the front element
  slides out of the current window: (currentIndex - dq.front() >= K).
- Step 1 (Process the first window [0 .. K-1]):
  - Push index 'i' to dq.back() whenever A[i] < 0.
  - Record answer: if !dq.empty() -> A[dq.front()], else -> 0.
- Step 2 (Slide the window for i = K .. N-1):
  1. Removal:  If (!dq.empty() && (i - dq.front()) >= K),
               call dq.pop_front().
  2. Addition: If (A[i] < 0), call dq.push_back(i).
  3. Answer:   If (!dq.empty()) push A[dq.front()], else push 0.

TRACE EXAMPLE (A = [-8, 2, 3, -6, 10], N = 5, K = 2):
- Window [-8, 2]  (i=0,1): dq = [0] -> ans = -8
- Window [2, 3]   (i=2):   2-0 >= 2 (pop 0), dq = [] -> ans = 0
- Window [3, -6]  (i=3):   push 3, dq = [3] -> ans = -6
- Window [-6, 10] (i=4):   4-3 < 2, dq = [3] -> ans = -6
- Output: [-8, 0, -6, -6]

COMPLEXITY:
- Time Complexity:  O(N) — each index is pushed and popped at most once.
- Space Complexity: O(K) — deque stores at most K indices from one window.
  (Note: As highlighted in the lecture, a two-pointer scan can reduce
   auxiliary space further to O(1); this version demonstrates deque usage.)
*/

#include <deque>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Helper: Print a vector of long long integers
void printVector(const vector<long long>& v) {
    cout << "[ ";
    for (long long val : v) {
        cout << val << " ";
    }
    cout << "]" << endl;
}

vector<long long> printFirstNegativeInteger(const vector<long long>& A, long long N, long long K) {
    vector<long long> ans;
    if (K <= 0 || K > N) {
        return ans;
    }

    deque<long long> dq;

    // Step 1: Process first window of size K
    for (long long i = 0; i < K; i++) {
        if (A[i] < 0) {
            dq.push_back(i);
        }
    }

    // Store answer for the first window
    if (!dq.empty()) {
        ans.push_back(A[dq.front()]);
    } else {
        ans.push_back(0);
    }

    // Step 2: Process remaining windows
    for (long long i = K; i < N; i++) {
        // Removal: drop front index if it is outside the current window
        if (!dq.empty() && (i - dq.front()) >= K) {
            dq.pop_front();
        }

        // Addition: push current index if element is negative
        if (A[i] < 0) {
            dq.push_back(i);
        }

        // Record answer for the current window
        if (!dq.empty()) {
            ans.push_back(A[dq.front()]);
        } else {
            ans.push_back(0);
        }
    }

    return ans;
}

void runTestCase(const string& title, const vector<long long>& A, long long K) {
    long long N = (long long)A.size();
    cout << "=== " << title << " (K = " << K << ") ===" << endl;
    cout << "Input:  ";
    printVector(A);
    cout << "Output: ";
    printVector(printFirstNegativeInteger(A, N, K));
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Example", {-8, 2, 3, -6, 10}, 2);
    runTestCase("Test Case 2: Larger Window", {12, -1, -7, 8, -15, 30, 16, 28}, 3);
    runTestCase("Test Case 3: No Negatives",  {1, 2, 3, 4}, 2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Example (K = 2) ===
Input:  [ -8 2 3 -6 10 ]
Output: [ -8 0 -6 -6 ]

=== Test Case 2: Larger Window (K = 3) ===
Input:  [ 12 -1 -7 8 -15 30 16 28 ]
Output: [ -1 -1 -7 -15 -15 0 ]

=== Test Case 3: No Negatives (K = 2) ===
Input:  [ 1 2 3 4 ]
Output: [ 0 0 0 ]
*/