/*
LECTURE 70 (PROBLEM 2): K-TH SMALLEST (AND LARGEST)
ELEMENT IN A BST
(LeetCode 230 - Medium | GFG: Kth largest element in BST)

THE GOAL:
- Given a BST and an integer k (1-based), return the k-th
  smallest element (and k-th largest as the bonus variation).
  Return -1 if k exceeds the number of nodes in the BST.

THE APPROACH (Inorder Counter 'i' Passed by Reference):
- solve(root, i, k) for K-th Smallest (L -> N -> R):
  1. Base Case: if (root == NULL) -> return -1.
  2. Left:  int left = solve(root->left, i, k);
            if (left != -1) return left;
  3. Node:  i++;
            if (i == k) return root->data;
  4. Right: return solve(root->right, i, k);

- Variation (K-th Largest):
  Same logic using Reverse Inorder (R -> N -> L) — visit
  right subtree first, then current node, then left subtree.

HOMEWORK FROM VIDEO:
- Optimize auxiliary space from O(H) to O(1) using Morris Traversal
  (Lecture 68) while counting visited nodes until count == k.

SAMPLE INPUT (Video Example):
- BST: 5 4 8 2 6 10 3 7 -1
          5
        /   \
       4     8
      /     / \
     2     6  10
      \     \
       3     7
- Inorder (sorted): 2 3 4 5 6 7 8 10
- k = 3 -> 3rd smallest = 4, 3rd largest = 7

COMPLEXITY:
- Time Complexity:  O(N) worst case (stops early once k-th node is found)
- Space Complexity: O(H) — recursion call stack (up to O(N) skewed)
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

// K-th Smallest (L -> N -> R)
int solve(Node* root, int &i, int k) {
    // base case
    if (root == NULL) {
        return -1;
    }

    // L
    int left = solve(root->left, i, k);
    if (left != -1) {
        return left;
    }

    // N
    i++;
    if (i == k) {
        return root->data;
    }

    // R
    return solve(root->right, i, k);
}

int kthSmallest(Node* root, int k) {
    int i = 0;
    int ans = solve(root, i, k);
    return ans;
}

// Variation: K-th Largest (Reverse Inorder: R -> N -> L)
int solveLargest(Node* root, int &i, int k) {
    if (root == NULL) {
        return -1;
    }

    // R
    int right = solveLargest(root->right, i, k);
    if (right != -1) {
        return right;
    }

    // N
    i++;
    if (i == k) {
        return root->data;
    }

    // L
    return solveLargest(root->left, i, k);
}

int kthLargest(Node* root, int k) {
    int i = 0;
    return solveLargest(root, i, k);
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

int main() {
    Node* root = NULL;

    // Sample Input: 5 4 8 2 6 10 3 7 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int k;
    cout << "Enter k: ";
    cin >> k;

    cout << k << "-th Smallest element: " << kthSmallest(root, k) << endl;
    cout << k << "-th Largest element:  " << kthLargest(root, k) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 5 4 8 2 6 10 3 7 -1, k = 3):
3-th Smallest element: 4
3-th Largest element:  7
*/