/*
LECTURE 61 (PROBLEM 8): SUM OF MIN & MAX ELEMENTS OF
ALL SUBARRAYS OF SIZE K

THE GOAL:
- Given an array of size N and a window size K, calculate the
  sum of (minimum element + maximum element) across every
  contiguous subarray (window) of size K.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Brute Force Nested Loops (O(N * K) Time | O(1) Space)
  2. Approach 2: Two Monotonic Deques (O(N) Time | O(K) Space)

THE APPROACH (Approach 2 - Two Monotonic Deques of Indices):
- Maintain two deques storing array indices:
  1. maxi: values in strictly decreasing order (maxi.front() = max index).
  2. mini: values in strictly increasing order (mini.front() = min index).

- Step 1 (Process first window [0 .. K-1]):
  For each index i from 0 to K - 1:
  - While (!maxi.empty() && arr[maxi.back()] <= arr[i]) -> maxi.pop_back();
  - While (!mini.empty() && arr[mini.back()] >= arr[i]) -> mini.pop_back();
  - Push 'i' into both deques.
  Record first window sum: ans += arr[maxi.front()] + arr[mini.front()];

- Step 2 (Slide over remaining windows i = K .. N-1):
  1. Removal: drop out-of-window front indices where (i - front >= K).
  2. Addition: maintain monotonic order in maxi & mini, then push 'i'.
  3. Accumulate: ans += arr[maxi.front()] + arr[mini.front()];

  (Computing 'ans' at the end of each step naturally covers the last
   window too, without needing a duplicate post-loop addition.)

TRACE EXAMPLE (arr = [2, 5, -1, 7, -3, -1, -2], K = 4):
- Window [2, 5, -1, 7]:    max = 7, min = -1 -> sum =  6
- Window [5, -1, 7, -3]:   max = 7, min = -3 -> sum =  4
- Window [-1, 7, -3, -1]:  max = 7, min = -3 -> sum =  4
- Window [7, -3, -1, -2]:  max = 7, min = -3 -> sum =  4
- Total Sum = 6 + 4 + 4 + 4 = 18

COMPLEXITY:
- Approach 1 (Brute Force): Time O(N * K) | Space O(1)
- Approach 2 (Deques):      Time O(N)     | Space O(K)
  (Each index is pushed and popped from each deque at most once.)
*/

#include <algorithm>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Helper: Print vector
void printVector(const vector<int>& v) {
    cout << "[ ";
    for (int x : v) {
        cout << x << " ";
    }
    cout << "]" << endl;
}

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N * K), Space: O(1))
// ========================================================
long long sumMinMaxBruteForce(const vector<int>& arr, int n, int k) {
    if (n == 0 || k <= 0 || k > n) {
        return 0;
    }

    long long total = 0;

    for (int i = 0; i <= n - k; i++) {
        int currMax = arr[i];
        int currMin = arr[i];

        for (int j = i + 1; j < i + k; j++) {
            currMax = max(currMax, arr[j]);
            currMin = min(currMin, arr[j]);
        }

        total += (long long)currMax + currMin;
    }

    return total;
}

// ========================================================
// APPROACH 2: TWO MONOTONIC DEQUES (Time: O(N), Space: O(K))
// ========================================================
long long sumMinMaxDeque(const vector<int>& arr, int n, int k) {
    if (n == 0 || k <= 0 || k > n) {
        return 0;
    }

    deque<int> maxi(0);
    deque<int> mini(0);

    // Step 1: Addition of first k-sized window
    for (int i = 0; i < k; i++) {
        while (!maxi.empty() && arr[maxi.back()] <= arr[i]) {
            maxi.pop_back();
        }
        while (!mini.empty() && arr[mini.back()] >= arr[i]) {
            mini.pop_back();
        }

        maxi.push_back(i);
        mini.push_back(i);
    }

    // Add answer of the first window
    long long ans = 0;
    ans += (long long)arr[maxi.front()] + arr[mini.front()];

    // Step 2: Process remaining windows
    for (int i = k; i < n; i++) {
        // Removal: remove indices that moved out of the current window
        while (!maxi.empty() && i - maxi.front() >= k) {
            maxi.pop_front();
        }
        while (!mini.empty() && i - mini.front() >= k) {
            mini.pop_front();
        }

        // Addition: maintain decreasing 'maxi' and increasing 'mini'
        while (!maxi.empty() && arr[maxi.back()] <= arr[i]) {
            maxi.pop_back();
        }
        while (!mini.empty() && arr[mini.back()] >= arr[i]) {
            mini.pop_back();
        }

        maxi.push_back(i);
        mini.push_back(i);

        // Add answer of the current window (naturally includes the last window)
        ans += (long long)arr[maxi.front()] + arr[mini.front()];
    }

    return ans;
}

void runTestCase(const string& title, const vector<int>& arr, int k) {
    int n = (int)arr.size();
    cout << "=== " << title << " (K = " << k << ") ===" << endl;
    cout << "Array:       ";
    printVector(arr);
    cout << "Brute Force: " << sumMinMaxBruteForce(arr, n, k) << endl;
    cout << "Deque O(N):  " << sumMinMaxDeque(arr, n, k) << endl;
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Video Main Example", {2, 5, -1, 7, -3, -1, -2}, 4);
    runTestCase("Test Case 2: Window Size 3",       {2, 5, -1, 7, -3, -1, -2}, 3);
    runTestCase("Test Case 3: Window Size 1",       {1, 2, 3, 4}, 1);
    runTestCase("Test Case 4: All Negatives (K=N)", {-5, -2, -9}, 3);

    return 0;
}

/*  
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Main Example (K = 4) ===
Array:       [ 2 5 -1 7 -3 -1 -2 ]
Brute Force: 18
Deque O(N):  18

=== Test Case 2: Window Size 3 (K = 3) ===
Array:       [ 2 5 -1 7 -3 -1 -2 ]
Brute Force: 14
Deque O(N):  14

=== Test Case 3: Window Size 1 (K = 1) ===
Array:       [ 1 2 3 4 ]
Brute Force: 20
Deque O(N):  20

=== Test Case 4: All Negatives (K=N) (K = 3) ===
Array:       [ -5 -2 -9 ]
Brute Force: -11
Deque O(N):  -11
*/