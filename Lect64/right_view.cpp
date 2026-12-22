/*
LECTURE 64 (PROBLEM 7): RIGHT VIEW OF BINARY TREE
(LeetCode 199 - Medium | Free)

THE GOAL:
- Return the first node visible at every level when viewing
  the Binary Tree from the right side (top to bottom).

THE APPROACH (Identical to Left View, RIGHT Call First):
- solve(root, ans, level):
  1. Base Case: if (root == NULL) -> return.
  2. Entered a new level check:
     if (level == ans.size())
         ans.push_back(root->data);
  3. Recurse RIGHT first, then LEFT (with level + 1).

NOTE FOR LEETCODE 199:
- Simply rename Node -> TreeNode, data -> val, and rightView -> rightSideView.

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1

TREE STRUCTURE:
        1
      /   \
     2     3
    / \   / \
   4   5 6   7

- Level 0 -> 1
- Level 1 -> 3
- Level 2 -> 7

COMPLEXITY:
- Time Complexity:  O(N) — visits every node once
- Space Complexity: O(H) — recursion call stack (up to O(N) for skewed tree)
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

void solve(Node* root, vector<int> &ans, int level) {
    // base case
    if (root == NULL) {
        return;
    }

    // we entered into a new level
    if (level == ans.size()) {
        ans.push_back(root->data);
    }

    // right call first for Right View
    solve(root->right, ans, level + 1);
    solve(root->left, ans, level + 1);
}

vector<int> rightView(Node* root) {
    vector<int> ans;
    solve(root, ans, 0);
    return ans;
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

    // Input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1
    root = buildTree(root);

    vector<int> ans = rightView(root);

    cout << "Right View: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1):
Right View: 1 3 7 
*/