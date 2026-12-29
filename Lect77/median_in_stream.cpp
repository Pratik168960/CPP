/*
LECTURE 77 (PROBLEM 2): MEDIAN IN A STREAM
(CodeStudio: integer median | LeetCode 295 - Hard)

THE GOAL:
- Given an incoming stream of N integers in arbitrary order,
  compute the running median after every new element arrives.
  (CodeStudio returns floor integer median for even counts.)

THE APPROACH (Max Heap + Min Heap + signum Helper):
- Partition the seen elements into two balanced halves:
  * maxHeap ('maxi'): smaller half (top = largest of left half)
  * minHeap ('mini'): larger half  (top = smallest of right half)
  * Invariant: |maxi.size() - mini.size()| <= 1

- signum(a, b): returns 0 if (a == b), 1 if (a > b), -1 if (a < b).
- callMedian(element, maxi, mini, median):
  * case 0  (sizes n, n):
      - If element > median -> push to mini; median = mini.top().
      - Else                -> push to maxi; median = maxi.top().
  * case 1  (sizes n, n-1):
      - If element > median -> push to mini.
      - Else                -> move maxi.top() to mini, push element to maxi.
      - median = (mini.top() + maxi.top()) / 2.
  * case -1 (sizes n-1, n):
      - If element > median -> move mini.top() to maxi, push element to mini.
      - Else                -> push to maxi.
      - median = (mini.top() + maxi.top()) / 2.

NOTE FOR LEETCODE 295 (Find Median from Data Stream):
- Wrap maxi & mini inside class MedianFinder with addNum(int num) and
  double findMedian(). Use '/ 2.0' instead of '/ 2' for floating-point median.

SAMPLE INPUT 1 (Video Example):
- n = 3, arr = 1 2 3       -> Output: 1 1 2

SAMPLE INPUT 2:
- n = 4, arr = 5 15 1 3    -> Output: 5 10 5 4
  Trace:
  * 5  -> mini={5}               -> median = 5
  * 15 -> maxi={5}, mini={15}    -> median = (5+15)/2 = 10
  * 1  -> maxi={5,1}, mini={15}  -> median = 5
  * 3  -> maxi={3,1}, mini={5,15}-> median = (3+5)/2 = 4

COMPLEXITY:
- Time Complexity:  O(N log N) — each of N insertions takes O(log N)
- Space Complexity: O(N)       — heaps store all N elements
*/

#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int signum(int a, int b) {
    if (a == b) {
        return 0;
    } else if (a > b) {
        return 1;
    } else {
        return -1;
    }
}

void callMedian(int element,
                priority_queue<int> &maxi,
                priority_queue<int, vector<int>, greater<int>> &mini,
                int &median) {
    switch (signum(maxi.size(), mini.size())) {
        case 0:
            if (element > median) {
                mini.push(element);
                median = mini.top();
            } else {
                maxi.push(element);
                median = maxi.top();
            }
            break;

        case 1:
            if (element > median) {
                mini.push(element);
                median = (mini.top() + maxi.top()) / 2;
            } else {
                mini.push(maxi.top());
                maxi.pop();
                maxi.push(element);
                median = (mini.top() + maxi.top()) / 2;
            }
            break;

        case -1:
            if (element > median) {
                maxi.push(mini.top());
                mini.pop();
                mini.push(element);
                median = (mini.top() + maxi.top()) / 2;
            } else {
                maxi.push(element);
                median = (mini.top() + maxi.top()) / 2;
            }
            break;
    }
}

vector<int> findMedian(vector<int> &arr, int n) {
    vector<int> ans;
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int>> minHeap;
    int median = -1;

    for (int i = 0; i < n; i++) {
        callMedian(arr[i], maxHeap, minHeap, median);
        ans.push_back(median);
    }

    return ans;
}

int main() {
    int n;
    cout << "Enter number of elements in stream: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter stream elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<int> ans = findMedian(arr, n);

    cout << "Running Medians: ";
    for (int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/* 
EXPECTED OUTPUT (n = 4, arr = 5 15 1 3):
Running Medians: 5 10 5 4 
*/