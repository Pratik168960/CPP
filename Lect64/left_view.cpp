/*
LECTURE 64 (PROBLEM 6): LEFT VIEW OF BINARY TREE
(Not standalone on LeetCode | Free on GFG / CodeStudio)

THE GOAL:
- Return the first node visible at every level when viewing
  the Binary Tree from the left side (top to bottom).

THE APPROACH (Recursion Tracking 'level'):
- solve(root, ans, level):
  1. Base Case: if (root == NULL) -> return.
  2. Entered a new level check:
     if (level == ans.size())
         ans.push_back(root->data);
  3. Recurse LEFT first, then RIGHT (with level + 1).

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1

TREE STRUCTURE:
        1
      /   \
     2     3
    / \   / \
   4   5 6   7

- Level 0 -> 1
- Level 1 -> 2
- Level 2 -> 4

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

    solve(root->left, ans, level + 1);
    solve(root->right, ans, level + 1);
}

vector<int> leftView(Node* root) {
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

    vector<int> ans = leftView(root);

    cout << "Left View: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1):
Left View: 1 2 4 
*/