/*
LECTURE 62: COUNT LEAF NODES (BINARY TREE)

THE GOAL:
- Given the root of a Binary Tree, count and return the
  total number of leaf nodes (nodes where left == NULL
  and right == NULL).

THE APPROACH (Inorder Traversal):
1. Initialize cnt = 0.
2. Traverse the tree using inorder(root, count) with
   'count' passed by reference.
3. Whenever (root->left == NULL && root->right == NULL),
   increment count.
4. Return cnt.

SAMPLE INPUT (from video):
- 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1

TREE STRUCTURE:
          1
        /   \
       3     5
      / \   /
     7  11 17

- Leaf nodes: 7, 11, 17 -> Total = 3

COMPLEXITY:
- Time Complexity:  O(N) — har node ek baar visit hoti hai
- Space Complexity: O(H) — recursion stack (H = height of tree)
*/

#include <iostream>

using namespace std;

template <typename T>
class BinaryTreeNode {
public:
    T data;
    BinaryTreeNode<T>* left;
    BinaryTreeNode<T>* right;

    BinaryTreeNode(T data) {
        this->data = data;
        left = NULL;
        right = NULL;
    }
};

void inorder(BinaryTreeNode<int>* root, int &count) {
    // base case
    if (root == NULL) {
        return;
    }

    inorder(root->left, count);

    // leaf node
    if (root->left == NULL && root->right == NULL) {
        count++;
    }

    inorder(root->right, count);
}

int noOfLeafNodes(BinaryTreeNode<int>* root) {
    int cnt = 0;
    inorder(root, cnt);
    return cnt;
}

BinaryTreeNode<int>* buildTree(BinaryTreeNode<int>* root) {
    cout << "Enter the data: " << endl;
    int data;
    cin >> data;

    if (data == -1) {
        return NULL;
    }

    root = new BinaryTreeNode<int>(data);

    cout << "Enter data for inserting in left of " << data << endl;
    root->left = buildTree(root->left);

    cout << "Enter data for inserting in right of " << data << endl;
    root->right = buildTree(root->right);

    return root;
}

int main() {
    BinaryTreeNode<int>* root = NULL;

    // Input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
    root = buildTree(root);

    cout << "Number of leaf nodes: " << noOfLeafNodes(root) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1):
Number of leaf nodes: 3
*/