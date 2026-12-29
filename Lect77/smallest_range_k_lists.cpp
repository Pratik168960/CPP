/*
LECTURE 77 (PROBLEM 1): SMALLEST RANGE FROM K SORTED LIST
(CodeStudio: returns length | LeetCode 632 - Hard)

THE GOAL:
- Given K sorted lists (each of size N), find the smallest
  range [start, end] that includes at least one element from
  every list. Return its inclusive length (end - start + 1).

THE APPROACH (Min Heap of Size K):
1. Define class 'node' (data, row, col) and custom comparator
   'compare' (a->data > b->data) to build a Min Heap.
2. Step 1: Push the first element a[i][0] of every list into
           'minHeap', tracking 'mini' and 'maxi'.
           Initialize start = mini, end = maxi.
3. Step 2: While (!minHeap.empty()):
           * Pop 'temp' = minHeap.top(); mini = temp->data.
           * If (maxi - mini < end - start):
               start = mini;
               end = maxi;
           * If next element exists in same list (temp->col + 1 < n):
               maxi = max(maxi, a[temp->row][temp->col + 1]);
               push new node(a[temp->row][temp->col + 1],
                             temp->row, temp->col + 1);
             Else:
               break;  (one list exhausted -> no valid range left)
4. Return (end - start + 1).

NOTE FOR LEETCODE 632 (Smallest Range Covering Elements from K Lists):
- Lists can have different lengths -> use a[temp->row].size() instead of n.
- Return vector<int>{start, end} instead of (end - start + 1).
- On equal range length, LC 632 prefers smaller 'start' (mini < start).
- For extreme negative/positive int values, cast diff to 'long long'.

SAMPLE INPUT (Video Dry Run):
- k = 3, n = 3
- List 0: 1 10 11
- List 1: 2 3 20
- List 2: 5 6 12
- Best range: [1, 5] (contains 1, 2/3, and 5) -> Length = 5 - 1 + 1 = 5

COMPLEXITY:
- Time Complexity:  O(N * K * log K)
- Space Complexity: O(K) — minHeap stores at most K nodes
*/

#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class node {
public:
    int data;
    int row;
    int col;

    node(int d, int r, int c) {
        data = d;
        row = r;
        col = c;
    }
};

class compare {
public:
    bool operator()(node* a, node* b) {
        return a->data > b->data;
    }
};

int kSorted(vector<vector<int>> &a, int k, int n) {
    if (k == 0 || n == 0) {
        return 0;
    }

    int mini = INT_MAX;
    int maxi = INT_MIN;
    priority_queue<node*, vector<node*>, compare> minHeap;

    // step 1: create a min heap for starting element of each list
    // and track mini & maxi values
    for (int i = 0; i < k; i++) {
        int element = a[i][0];
        mini = min(mini, element);
        maxi = max(maxi, element);
        minHeap.push(new node(element, i, 0));
    }

    int start = mini;
    int end = maxi;

    // step 2: process ranges
    while (!minHeap.empty()) {
        // fetch mini
        node* temp = minHeap.top();
        minHeap.pop();

        mini = temp->data;

        // range or answer updation
        if (maxi - mini < end - start) {
            start = mini;
            end = maxi;
        }

        // check if next element exists in the same list
        if (temp->col + 1 < n) {
            maxi = max(maxi, a[temp->row][temp->col + 1]);
            minHeap.push(new node(a[temp->row][temp->col + 1], temp->row, temp->col + 1));
            delete temp;
        } else {
            // list exhausted
            delete temp;
            break;
        }
    }

    // clean up remaining heap nodes
    while (!minHeap.empty()) {
        delete minHeap.top();
        minHeap.pop();
    }

    // returning the length of the smallest range
    return (end - start + 1);
}

int main() {
    int k, n;
    cout << "Enter number of sorted lists (k): ";
    cin >> k;
    cout << "Enter size of each list (n): ";
    cin >> n;

    vector<vector<int>> a(k, vector<int>(n));
    for (int i = 0; i < k; i++) {
        cout << "Enter " << n << " sorted elements for list " << i << ": ";
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    cout << "Smallest range length: " << kSorted(a, k, n) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (k=3, n=3; [1 10 11], [2 3 20], [5 6 12]):
Smallest range length: 5
*/