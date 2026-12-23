/*
LECTURE 65 (PROBLEM 3): K SUM PATHS
(LeetCode 437: Path Sum III - Medium | Free)

THE GOAL:
- Count the total number of downward paths in a Binary Tree
  whose node values sum to 'k'. A path can start at ANY node
  and end at ANY descendant node (must go parent -> child).

THE APPROACH (Path Vector + Backtracking):
- solve(root, k, count, path):
  1. Base Case: if (root == NULL) -> return.
  2. Push current node onto 'path': path.push_back(root->data).
  3. Recurse left and right subtrees.
  4. Walk 'path' BACKWARD from (size - 1) down to 0, accumulating 'sum':
     - Every time (sum == k), increment 'count'.
     (Backward walk counts every downward path ending at current node.)
  5. Backtrack: path.pop_back() before returning.

NOTE FOR INPUT SENTINEL & LEETCODE 437:
- buildTree() uses -1 as NULL sentinel. If your test tree contains -1
  as actual node data, replace (data == -1) with e.g. (data == -999).
- Uses 'long long sum' to avoid signed integer overflow on LC 437.
  For strict O(N) time on LC 437, use a prefix-sum unordered_map.

SAMPLE INPUT (no -1 node values):
- Tree: 1 3 2 -1 -1 1 1 -1 -1 -1 4 1 -1 -1 2 -1 -1
- k = 5

TREE STRUCTURE:
          1
        /   \
       3     4
      / \   / \
     2   1 1   2
        /
       1

- Valid paths summing to 5:
  1. 3 -> 2
  2. 1 -> 3 -> 1
  3. 3 -> 1 -> 1
  4. 1 -> 4
  5. 4 -> 1
- Total Count = 5

COMPLEXITY (Homework from Video):
- Time Complexity:  O(N * H) — worst case O(N^2) on a skewed tree
- Space Complexity: O(H) — path vector + recursion stack (up to O(N))
*/

#include <iostream>
#include <vector>

using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int d) {
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};

void solve(Node* root, int k, int &count, vector<int> &path) {
    // base case
    if (root == NULL) {
        return;
    }

    path.push_back(root->data);

    // left
    solve(root->left, k, count, path);
    // right
    solve(root->right, k, count, path);

    // check for k sum ending at the current node
    int size = path.size();
    long long sum = 0;
    for (int i = size - 1; i >= 0; i--) {
        sum += path[i];
        if (sum == k) {
            count++;
        }
    }

    // backtrack
    path.pop_back();
}

int sumK(Node* root, int k) {
    vector<int> path;
    int count = 0;
    solve(root, k, count, path);
    return count;
}

Node* buildTree(Node* root) {
    cout << "Enter the data: " << endl;
    int data;
    cin >> data;

    if (data == -1) {
        return NULL;
    }

    root = new Node(data);

    cout << "Enter data for inserting in left of " << data << endl;
    root->left = buildTree(root->left);

    cout << "Enter data for inserting in right of " << data << endl;
    root->right = buildTree(root->right);

    return root;
}

int main() {
    Node* root = NULL;

    // Input: 1 3 2 -1 -1 1 1 -1 -1 -1 4 1 -1 -1 2 -1 -1
    root = buildTree(root);

    int k;
    cout << "Enter k: ";
    cin >> k;

    cout << "Number of paths with sum " << k << ": " << sumK(root, k) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for tree above with k = 5):
Number of paths with sum 5: 5
*/