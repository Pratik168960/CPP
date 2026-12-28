/*
LECTURE 75 (PROBLEM 1): KTH SMALLEST ELEMENT
(Free on GFG | Closest LC Equivalent: LC 215 - Kth Largest)

THE GOAL:
- Given an array arr[] of size N and an integer k (1 <= k <= N),
  return the k-th smallest element in the array.

THE APPROACH (Max Heap of Size K):
- Step 1: Push the first k elements (index 0 .. k-1) into a Max Heap 'pq'.
- Step 2: For every remaining element (index k .. r):
          * If (arr[i] < pq.top()):
              pq.pop();
              pq.push(arr[i]);
- Step 3: Now 'pq' holds the k smallest elements overall;
          return pq.top() (the largest among them = k-th smallest).

NOTE FOR LEETCODE 215 (Kth Largest Element):
- Switch to Min Heap:
    priority_queue<int, vector<int>, greater<int>> pq;
- Flip the comparison to: if (nums[i] > pq.top()).

SAMPLE INPUT 1 (Video Example):
- n = 6, arr = 7 10 4 3 20 15, k = 3 -> Output: 7

SAMPLE INPUT 2 (Video Dry Run):
- n = 5, arr = 7 10 4 20 15, k = 4   -> Output: 15

COMPLEXITY (includes Homework from Video):
- Time Complexity:  O(N log K) — better than sorting O(N log N) when K << N
- Space Complexity: O(K)       — heap holds at most K elements
*/

#include <iostream>
#include <queue>

using namespace std;

int kthSmallest(int arr[], int l, int r, int k) {
    if (k <= 0 || k > (r - l + 1)) {
        return -1;
    }

    priority_queue<int> pq;

    // step 1: push first k elements into max heap
    for (int i = 0; i < k; i++) {
        pq.push(arr[i]);
    }

    // step 2: process remaining elements
    for (int i = k; i <= r; i++) {
        if (arr[i] < pq.top()) {
            pq.pop();
            pq.push(arr[i]);
        }
    }

    // step 3: top of max heap is the k-th smallest element
    int ans = pq.top();
    return ans;
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int k;
    cout << "Enter k: ";
    cin >> k;

    cout << k << "-th Smallest element: " << kthSmallest(arr, 0, n - 1, k) << endl;

    delete[] arr;
    return 0;
}

/*
EXPECTED OUTPUT (n = 5, arr = 7 10 4 20 15, k = 4):
4-th Smallest element: 15
*/