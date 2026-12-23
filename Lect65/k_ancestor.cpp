/*
LECTURE 65 (PROBLEM 4): KTH ANCESTOR IN A TREE
(Free on GeeksforGeeks | Generalized: LC 1483 - Hard)

THE GOAL:
- Given the root of a Binary Tree, an integer k (k >= 1), and a
  target node value 'node', return the k-th ancestor of 'node',
  or -1 if no k-th ancestor exists.

THE APPROACH (Recursion + INT_MAX Locking Trick):
- solve(root, k, node):
  1. Base Case: if (root == NULL) -> return NULL.
  2. Target found: if (root->data == node) -> return root.
  3. Search leftAns and rightAns recursively.
  4. On backtrack, if exactly one side returned non-NULL:
     - Decrement k (we just stepped 1 level above 'node').
     - If (k <= 0):
         k = INT_MAX;  // lock answer so higher ancestors won't overwrite it
         return root;
     - Else:
         return the non-NULL child answer upward.
  5. Otherwise return NULL.
- Crucial Edge Case in kthAncestor():
  If (ans == NULL || ans->data == node) -> return -1.
  (Covers both "node not present" AND "k exceeds height above node".)

SAMPLE INPUT:
- Tree: 1 2 4 -1 -1 5 -1 -1 3 -1 -1
- k = 2, node = 4 -> Answer = 1
- k = 3, node = 4 -> Answer = -1

TREE STRUCTURE:
        1
      /   \
     2     3
    / \
   4   5

COMPLEXITY:
- Time Complexity:  O(N) — visits every node at most once
- Space Complexity: O(H) — recursion stack (up to O(N) for skewed tree)
*/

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

Node* solve(Node* root, int &k, int node) {
    // base case
    if (root == NULL) {
        return NULL;
    }

    if (root->data == node) {
        return root;
    }

    Node* leftAns = solve(root->left, k, node);
    Node* rightAns = solve(root->right, k, node);

    // while returning  
    if (leftAns != NULL && rightAns == NULL) {
        k--;
        if (k <= 0) {
            // answer lock
            k = INT_MAX;
            return root;
        }
        return leftAns;
    }

    if (leftAns == NULL && rightAns != NULL) {
        k--;
        if (k <= 0) {
            // answer lock
            k = INT_MAX;
            return root;
        }
        return rightAns;
    }

    return NULL;
}

int kthAncestor(Node* root, int k, int node) {
    Node* ans = solve(root, k, node);

    if (ans == NULL || ans->data == node) {
        return -1;
    } else {
        return ans->data;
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

    int k, node;
    cout << "Enter k and target node: ";
    cin >> k >> node;

    cout << "Kth Ancestor: " << kthAncestor(root, k, node) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for tree above with k = 2, node = 4):
Kth Ancestor: 1
*/