/*
LECTURE 76 (PROBLEM 1): K-TH LARGEST SUM SUBARRAY
(CodeStudio / GFG - Easy/Medium | Not standalone on LC)

THE GOAL:
- Given an array arr[] of size N and an integer K, find the
  K-th largest sum among all contiguous subarrays.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Store all subarray sums + sort -> Time O(N^2 log N), Space O(N^2)
  2. Approach 2: Min Heap of size K             -> Time O(N^2 log K), Space O(K)

THE APPROACH (Approach 2 - Space Optimized):
- Create a Min Heap: priority_queue<int, vector<int>, greater<int>> mini;
- For every subarray (i = 0..n-1, j = i..n-1), compute running 'sum':
  * If (mini.size() < k)       -> mini.push(sum);
  * Else if (sum > mini.top()) -> mini.pop(); mini.push(sum);
- Return mini.top().

SAMPLE INPUT:
- n = 4, arr = 1 2 3 4, k = 3
- All 10 subarray sums: 1, 3, 6, 10, 2, 5, 9, 3, 7, 4
- Sorted:               1, 2, 3, 3, 4, 5, 6, 7, 9, 10
- 3rd largest sum:      7

SAMPLE INPUT 2 (with negative numbers):
- n = 3, arr = 3 -2 5, k = 2
- Subarray sums sorted: -2, 1, 3, 3, 5, 6 -> 2nd largest = 5

COMPLEXITY (includes Homework Comparison from Video):
- Approach 1 (Brute Force): Time O(N^2 log N) | Space O(N^2)
- Approach 2 (Min Heap):    Time O(N^2 log K) | Space O(K)
*/

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2 log N), Space: O(N^2))
// ========================================================
int getKthLargestBrute(vector<int> &arr, int k) {
    vector<int> sumStore;
    int n = arr.size();

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];
            sumStore.push_back(sum);
        }
    }

    if (k <= 0 || k > (int)sumStore.size()) {
        return -1;
    }

    sort(sumStore.begin(), sumStore.end());
    return sumStore[sumStore.size() - k];
}

// ========================================================
// APPROACH 2: MIN HEAP OF SIZE K (Time: O(N^2 log K), Space: O(K))
// ========================================================
int getKthLargest(vector<int> &arr, int k) {
    int n = arr.size();
    long long totalSubarrays = 1LL * n * (n + 1) / 2;
    if (k <= 0 || k > totalSubarrays) {
        return -1;
    }

    priority_queue<int, vector<int>, greater<int>> mini;

    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];

            if ((int)mini.size() < k) {
                mini.push(sum);
            } else {
                if (sum > mini.top()) {
                    mini.pop();
                    mini.push(sum);
                }
            }
        }
    }

    return mini.top();
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int k;
    cout << "Enter k: ";
    cin >> k;

    cout << k << "-th Largest Subarray Sum (Approach 1 - Brute): "
         << getKthLargestBrute(arr, k) << endl;
    cout << k << "-th Largest Subarray Sum (Approach 2 - Heap):  "
         << getKthLargest(arr, k) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (n = 4, arr = 1 2 3 4, k = 3):
3-th Largest Subarray Sum (Approach 1 - Brute): 7
3-th Largest Subarray Sum (Approach 2 - Heap):  7
*/