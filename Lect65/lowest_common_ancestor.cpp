/*
LECTURE 65 (PROBLEM 2): LOWEST COMMON ANCESTOR (LCA)
(LeetCode 236 - Medium | Free)

THE GOAL:
- Given the root of a Binary Tree and two node values n1 and n2
  (assumed present in the tree), find their Lowest Common Ancestor.

THE APPROACH (Single-Pass Recursion):
1. Base Case: if (root == NULL) -> return NULL.
2. If (root->data == n1 || root->data == n2) -> return root.
3. Recurse:
     leftAns  = lca(root->left, n1, n2);
     rightAns = lca(root->right, n1, n2);
4. Combine:
   - Both non-NULL  -> return root (this is the split point / LCA).
   - Only leftAns   -> return leftAns.
   - Only rightAns  -> return rightAns.
   - Both NULL      -> return NULL.

NOTE FOR LEETCODE 236:
- Function signature receives (TreeNode* root, TreeNode* p, TreeNode* q).
  Replace (root->data == n1 || root->data == n2) with (root == p || root == q).

SAMPLE INPUT:
- Tree: 1 2 4 -1 -1 5 -1 -1 3 -1 -1
- n1 = 4, n2 = 5

TREE STRUCTURE:
        1
      /   \
     2     3
    / \
   4   5

- LCA(4, 5) = 2

COMPLEXITY:
- Time Complexity:  O(N) — visits every node at most once
- Space Complexity: O(H) — recursion stack (up to O(N) for skewed tree)
*/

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

Node* lca(Node* root, int n1, int n2) {
    // base case
    if (root == NULL) {
        return NULL;
    }

    if (root->data == n1 || root->data == n2) {
        return root;
    }

    Node* leftAns = lca(root->left, n1, n2);
    Node* rightAns = lca(root->right, n1, n2);

    if (leftAns != NULL && rightAns != NULL) {
        return root;
    } else if (leftAns != NULL && rightAns == NULL) {
        return leftAns;
    } else if (leftAns == NULL && rightAns != NULL) {
        return rightAns;
    } else {
        return NULL;
    }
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

    // Input: 1 2 4 -1 -1 5 -1 -1 3 -1 -1
    root = buildTree(root);

    int n1, n2;
    cout << "Enter n1 and n2: ";
    cin >> n1 >> n2;

    Node* ans = lca(root, n1, n2);
    if (ans != NULL) {
        cout << "LCA of " << n1 << " and " << n2 << " is: " << ans->data << endl;
    } else {
        cout << "LCA not found" << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (for tree above with n1 = 4, n2 = 5):
LCA of 4 and 5 is: 2
*/