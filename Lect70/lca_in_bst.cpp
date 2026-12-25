/*
LECTURE 70 (PROBLEM 4): LCA IN A BST
(LeetCode 235 - Medium | CodeStudio: LCA of Two Nodes In A BST)

THE GOAL:
- Given a BST and two nodes P and Q (assumed present in the BST),
  find their Lowest Common Ancestor (LCA).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Recursive (Time O(H), Space O(H))
  2. Approach 2: Iterative (Time O(H), Space O(1))

THE APPROACH:
- At current node 'root':
  1. If (root->data < P->data && root->data < Q->data):
     Both P and Q lie in the RIGHT subtree -> move right.
  2. Else if (root->data > P->data && root->data > Q->data):
     Both P and Q lie in the LEFT subtree -> move left.
  3. Else:
     Split point reached (or root equals P or Q) -> return root!
    

NOTE FOR LEETCODE 235:
- Exact same signature & logic — just rename Node -> TreeNode and data -> val.

SAMPLE INPUT (Classic LC 235 Tree):
- BST: 6 2 8 0 4 7 9 3 5 -1
          6
        /   \
       2     8
      / \   / \
     0   4 7   9
        / \
       3   5
- P = 2, Q = 8 -> LCA = 6
- P = 2, Q = 4 -> LCA = 2
- P = 3, Q = 5 -> LCA = 4

COMPLEXITY:
- Time Complexity:  Average O(log N) / O(H) | Worst Case (skewed) O(N)
- Space Complexity:
  * Approach 1 (Recursive): O(H) (up to O(N) skewed)
  * Approach 2 (Iterative): O(1)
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

// ========================================================
// APPROACH 1: RECURSIVE (Time: O(H)/O(N), Space: O(H))
// ========================================================
Node* LCAinaBSTRecursive(Node* root, Node* P, Node* Q) {
    // base case
    if (root == NULL) {
        return NULL;
    }

    if (root->data < P->data && root->data < Q->data) {
        return LCAinaBSTRecursive(root->right, P, Q);
    }

    if (root->data > P->data && root->data > Q->data) {
        return LCAinaBSTRecursive(root->left, P, Q);
    }

    return root;
}

// ========================================================
// APPROACH 2: ITERATIVE (Time: O(H)/O(N), Space: O(1))
// ========================================================
Node* LCAinaBSTIterative(Node* root, Node* P, Node* Q) {
    while (root != NULL) {
        if (root->data < P->data && root->data < Q->data) {
            root = root->right;
        } else if (root->data > P->data && root->data > Q->data) {
            root = root->left;
        } else {
            return root;
        }
    }

    return NULL;
}

Node* insertIntoBST(Node* root, int d) {
    if (root == NULL) {
        root = new Node(d);
        return root;
    }

    if (d > root->data) {
        root->right = insertIntoBST(root->right, d);
    } else {
        root->left = insertIntoBST(root->left, d);
    }

    return root;
}

void takeInput(Node* &root) {
    int data;
    cin >> data;

    while (data != -1) {
        root = insertIntoBST(root, data);
        cin >> data;
    }
}

// Helper to get Node* pointers for P and Q from integer inputs
Node* findNode(Node* root, int target) {
    while (root != NULL) {
        if (root->data == target) {
            return root;
        } else if (target < root->data) {
            root = root->left;
        } else {
            root = root->right;
        }
    }
    return NULL;
}

int main() {
    Node* root = NULL;

    // Sample Input: 6 2 8 0 4 7 9 3 5 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int pVal, qVal;
    cout << "Enter values of P and Q: ";
    cin >> pVal >> qVal;

    Node* P = findNode(root, pVal);
    Node* Q = findNode(root, qVal);

    if (P == NULL || Q == NULL) {
        cout << "One or both nodes not found in BST." << endl;
        return 0;
    }

    Node* ans1 = LCAinaBSTRecursive(root, P, Q);
    Node* ans2 = LCAinaBSTIterative(root, P, Q);

    cout << "LCA (Recursive): " << (ans1 != NULL ? ans1->data : -1) << endl;
    cout << "LCA (Iterative): " << (ans2 != NULL ? ans2->data : -1) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 6 2 8 0 4 7 9 3 5 -1, P = 2, Q = 4):
LCA (Recursive): 2
LCA (Iterative): 2
*/