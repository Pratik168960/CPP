/*
LECTURE 76 (PROBLEM 2): MERGE K SORTED ARRAYS
(CodeStudio / GFG - Medium | Closest LC: LC 23 - Hard)

THE GOAL:
- Given K sorted arrays (possibly of varying lengths), merge
  them into a single sorted array.

THE APPROACH (Min Heap + Custom Node & Comparator):
1. Define class 'node' storing: data, i (row index), j (col index).
2. Define custom comparator 'compare' for Min Heap:
       bool operator()(node* a, node* b) {
           return a->data > b->data;
       }
3. Step 1: Push the first element (index 0) of every non-empty array
           into priority_queue<node*, vector<node*>, compare> minHeap.
4. Step 2: While (minHeap.size() > 0):
           * Pop 'tmp' = minHeap.top() and push tmp->data to 'ans'.
           * If (tmp->j + 1 < kArrays[tmp->i].size()):
               push new node(kArrays[i][j + 1], i, j + 1) into minHeap.
5. Return 'ans'.

SAMPLE INPUT:
- k = 3
- Array 0 (size 3): 3 5 9
- Array 1 (size 3): 1 2 3
- Array 2 (size 2): 4 8
- Output: 1 2 3 3 4 5 8 9

COMPLEXITY (for K arrays of length N each):
- Time Complexity:  O(N * K * log K)
- Space Complexity: O(K) for heap | O(N * K) including output array 'ans'
*/

#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class node {
public:
    int data;
    int i;
    int j;

    node(int data, int row, int col) {
        this->data = data;
        i = row;
        j = col;
    }
};

class compare {
public:
    bool operator()(node* a, node* b) {
        return a->data > b->data;
    }
};

vector<int> mergeKSortedArrays(vector<vector<int>> &kArrays, int k) {
    priority_queue<node*, vector<node*>, compare> minHeap;

    // step 1: insertion of first element of each array
    for (int i = 0; i < k; i++) {
        if (!kArrays[i].empty()) {
            node* tmp = new node(kArrays[i][0], i, 0);
            minHeap.push(tmp);
        }
    }

    vector<int> ans;

    // step 2: pop minimum and push next element from the same array
    while (minHeap.size() > 0) {
        node* tmp = minHeap.top();
        ans.push_back(tmp->data);
        minHeap.pop();

        int i = tmp->i;
        int j = tmp->j;

        if (j + 1 < kArrays[i].size()) {
            node* next = new node(kArrays[i][j + 1], i, j + 1);
            minHeap.push(next);
        }

        delete tmp;
    }

    return ans;
}

int main() {
    int k;
    cout << "Enter number of sorted arrays (k): ";
    cin >> k;

    vector<vector<int>> kArrays(k);
    for (int i = 0; i < k; i++) {
        int m;
        cout << "Enter size of array " << i << ": ";
        cin >> m;

        kArrays[i].resize(m);
        cout << "Enter " << m << " sorted elements: ";
        for (int j = 0; j < m; j++) {
            cin >> kArrays[i][j];
        }
    }

    vector<int> ans = mergeKSortedArrays(kArrays, k);

    cout << "Merged Sorted Array: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (k=3; [3 5 9], [1 2 3], [4 8]):
Merged Sorted Array: 1 2 3 3 4 5 8 9 
*/