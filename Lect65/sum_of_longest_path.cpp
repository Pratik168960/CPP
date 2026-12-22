/*
LECTURE 65 (PROBLEM 1): SUM OF THE LONGEST BLOODLINE
OF A TREE (Sum of Nodes on Longest Root-to-Leaf Path)
(Not standalone on LeetCode | Free on GeeksforGeeks)

THE GOAL:
- Find the sum of nodes on the longest path from the root to any
  leaf node. If two or more paths share the maximum length, return
  the maximum sum among them.

THE APPROACH:
- solve(root, sum, maxSum, len, maxLen):
  1. Base Case (root == NULL):
     - If (len > maxLen) -> update maxLen = len and maxSum = sum.
     - Else if (len == maxLen) -> maxSum = max(sum, maxSum).
     - Return.
  2. Add current node: sum = sum + root->data.
  3. Recurse left & right with (len + 1).
- Edge Case: Return 0 if root == NULL. Initialize maxSum = INT_MIN
  so negative node values are handled correctly.

SAMPLE INPUT (Video Example):
- 4 2 7 -1 -1 1 6 -1 -1 -1 5 2 -1 -1 3 -1 -1

TREE STRUCTURE:
          4
        /   \
       2     5
      / \   / \
     7   1 2   3
        /
       6

- Longest path: 4 -> 2 -> 1 -> 6 (length 4, sum = 13)

COMPLEXITY:
- Time Complexity:  O(N) — visits every node once
- Space Complexity: O(H) — recursion stack (up to O(N) for skewed tree)
*/

#include <algorithm>
#include <climits>
#include <iostream>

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

void solve(Node* root, int sum, int &maxSum, int len, int &maxLen) {
    // base case
    if (root == NULL) {
        if (len > maxLen) {
            maxLen = len;
            maxSum = sum;
        } else if (len == maxLen) {
            maxSum = max(sum, maxSum);
        }
        return;
    }

    sum = sum + root->data;

    solve(root->left, sum, maxSum, len + 1, maxLen);
    solve(root->right, sum, maxSum, len + 1, maxLen);
}

int sumOfLongRootToLeafPath(Node* root) {
    if (root == NULL) {
        return 0;
    }

    int len = 0;
    int maxLen = 0;

    int sum = 0;
    int maxSum = INT_MIN;

    solve(root, sum, maxSum, len, maxLen);
    return maxSum;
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

    // Input: 4 2 7 -1 -1 1 6 -1 -1 -1 5 2 -1 -1 3 -1 -1
    root = buildTree(root);

    cout << "Sum of longest root-to-leaf path: " << sumOfLongRootToLeafPath(root) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
Sum of longest root-to-leaf path: 13
*/