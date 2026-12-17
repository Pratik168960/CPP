/*
LECTURE 56 (PROBLEM 1): NEXT SMALLER ELEMENT
(& PREVIOUS SMALLER ELEMENT VARIATION)

THE GOAL:
- Given an array of non-negative integers of size N, find the
  Next Smaller Element (first strictly smaller element to the
  right) for every element. Store -1 if no smaller element exists.
- Implement ALL approaches covered in the lecture:
  1. Approach 1: Brute Force Nested Loops (O(N^2) Time | O(1) Aux Space)
  2. Approach 2: Optimized Monotonic Stack (O(N) Time | O(N) Space)
  3. Variation:  Previous Smaller Element (Left-to-Right Stack Scan)

THE APPROACH:
- Approach 1 (Brute Force):
  1. For each index i from 0 to N-1, initialize ans[i] = -1.
  2. Scan j from i+1 to N-1.
  3. As soon as arr[j] < arr[i], store ans[i] = arr[j] and break.

- Approach 2 (Monotonic Stack - Right to Left):
  1. Create stack<int> s and push -1 (default answer when none exists).
  2. Traverse from right to left (i = N-1 down to 0):
     - Let curr = arr[i].
     - Pop while (s.top() != -1 && s.top() >= curr).
       (The s.top() != -1 guard prevents popping the sentinel value.)
     - Now s.top() is guaranteed to be the first smaller element (or -1):
       ans[i] = s.top();
     - Push current value onto the stack for future elements on the left:
       s.push(curr);
  3. Return ans.
  (Note: This value-based sentinel assumes non-negative array elements.
   For arbitrary negative values, store INDICES instead of values — as
   shown in largest_rectangle_histogram.cpp.)

- Variation (Previous Smaller Element):
  Exact same stack algorithm, except the loop runs LEFT to RIGHT
  (i = 0 to N-1).

TRACE EXAMPLE (Input: [2, 1, 4, 3]):
- Next Smaller (Right -> Left):
  * i=3 (3): top=-1             -> ans[3] = -1 | push 3 -> stack: [-1, 3]
  * i=2 (4): top=3 (< 4)        -> ans[2] =  3 | push 4 -> stack: [-1, 3, 4]
  * i=1 (1): pop 4, pop 3 -> -1 -> ans[1] = -1 | push 1 -> stack: [-1, 1]
  * i=0 (2): top=1 (< 2)        -> ans[0] =  1 | push 2 -> stack: [-1, 1, 2]
  * Result: [1, -1, 3, -1]
- Previous Smaller (Left -> Right):
  * Result: [-1, -1, 1, 1]

COMPLEXITY:
- Approach 1 (Brute Force):      Time O(N^2) | Aux Space O(1)
- Approach 2 (Monotonic Stack):  Time O(N)   | Aux Space O(N)
  (Every element is pushed once and popped at most once.)
*/

#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Helper function to print a vector
void printVector(const vector<int>& v) {
    cout << "[ ";
    for (int val : v) {
        cout << val << " ";
    }
    cout << "]" << endl;
}

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2), Aux Space: O(1))
// ========================================================
vector<int> nextSmallerBruteForce(const vector<int>& arr, int n) {
    vector<int> ans(n, -1);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[i]) {
                ans[i] = arr[j];
                break; // First strictly smaller element found
            }
        }
    }

    return ans;
}

// ========================================================
// APPROACH 2: OPTIMIZED STACK (Time: O(N), Space: O(N))
// ========================================================
vector<int> nextSmallerStack(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1); // Sentinel when no smaller element exists to the right

    vector<int> ans(n);

    // Traverse from right to left
    for (int i = n - 1; i >= 0; i--) {
        int curr = arr[i];

        // Discard elements that are greater than or equal to current element
        while (s.top() != -1 && s.top() >= curr) {
            s.pop();
        }

        // Top of stack is now the nearest smaller element to the right (or -1)
        ans[i] = s.top();
        s.push(curr);
    }

    return ans;
}

// ========================================================
// VARIATION: PREVIOUS SMALLER ELEMENT (Time: O(N), Space: O(N))
// ========================================================
vector<int> prevSmallerStack(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1); // Sentinel when no smaller element exists to the left

    vector<int> ans(n);

    // Only change from Next Smaller: traverse from left to right
    for (int i = 0; i < n; i++) {
        int curr = arr[i];

        while (s.top() != -1 && s.top() >= curr) {
            s.pop();
        }

        ans[i] = s.top();
        s.push(curr);
    }

    return ans;
}

void runTestCase(const string& title, const vector<int>& arr) {
    int n = (int)arr.size();
    cout << "=== " << title << " ===" << endl;
    cout << "Input Array:                   ";
    printVector(arr);
    cout << "Next Smaller (Brute Force):    ";
    printVector(nextSmallerBruteForce(arr, n));
    cout << "Next Smaller (Stack O(N)):     ";
    printVector(nextSmallerStack(arr, n));
    cout << "Prev Smaller (Stack O(N)):     ";
    printVector(prevSmallerStack(arr, n));
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Example",      {2, 1, 4, 3});
    runTestCase("Test Case 2: Standard Case",      {1, 3, 2});
    runTestCase("Test Case 3: All Equal Elements", {3, 3, 3});

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Example ===
Input Array:                   [ 2 1 4 3 ]
Next Smaller (Brute Force):    [ 1 -1 3 -1 ]
Next Smaller (Stack O(N)):     [ 1 -1 3 -1 ]
Prev Smaller (Stack O(N)):     [ -1 -1 1 1 ]

=== Test Case 2: Standard Case ===
Input Array:                   [ 1 3 2 ]
Next Smaller (Brute Force):    [ -1 2 -1 ]
Next Smaller (Stack O(N)):     [ -1 2 -1 ]
Prev Smaller (Stack O(N)):     [ -1 1 1 ]

=== Test Case 3: All Equal Elements ===
Input Array:                   [ 3 3 3 ]
Next Smaller (Brute Force):    [ -1 -1 -1 ]
Next Smaller (Stack O(N)):     [ -1 -1 -1 ]
Prev Smaller (Stack O(N)):     [ -1 -1 -1 ]
*/