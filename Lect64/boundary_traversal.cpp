/*
LECTURE 64 (PROBLEM 2): BOUNDARY TRAVERSAL OF BINARY TREE
(LeetCode 545 - Medium [Premium] | Free on GFG)

THE GOAL:
- Return the anticlockwise boundary of a Binary Tree:
  1. Root node
  2. Left boundary (top to bottom, excluding leaf nodes)
  3. All leaf nodes (left to right)
  4. Right boundary (bottom to top, excluding leaf nodes)

THE APPROACH (3 Separate Helper Functions):
1. Push root->data first (return empty if root == NULL).
2. traverseLeft(root->left, ans):
   - Return if node is NULL or a leaf node.
   - Push node->data BEFORE recursing.
   - Prefer left child; if absent, go to right child.
3. traverseLeaf(root->left, ans) and traverseLeaf(root->right, ans):
   - Calling on left & right separately prevents duplicating 'root'
     when the tree has only 1 node.
   - Standard inorder scan pushing only leaf nodes.
4. traverseRight(root->right, ans):
   - Return if node is NULL or a leaf node.
   - Prefer right child; if absent, go to left child.
   - Push node->data AFTER recursing (reverses order naturally).

SAMPLE INPUT:
- 1 2 4 -1 -1 5 8 -1 -1 9 -1 -1 3 -1 6 10 -1 -1 11 -1 -1

TREE STRUCTURE:
          1
        /   \
       2     3
      / \     \
     4   5     6
        / \   / \
       8   9 10 11

- Root:  1
- Left:  2
- Leafs: 4 8 9 10 11
- Right: 6 3

COMPLEXITY:
- Time Complexity:  O(N)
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

void traverseLeft(Node* root, vector<int> &ans) {
    // base case: NULL or leaf node
    if ((root == NULL) || (root->left == NULL && root->right == NULL)) {
        return;
    }

    ans.push_back(root->data);

    if (root->left) {
        traverseLeft(root->left, ans);
    } else {
        traverseLeft(root->right, ans);
    }
}

void traverseLeaf(Node* root, vector<int> &ans) {
    // base case
    if (root == NULL) {
        return;
    }

    if (root->left == NULL && root->right == NULL) {
        ans.push_back(root->data);
        return;
    }

    traverseLeaf(root->left, ans);
    traverseLeaf(root->right, ans);
}

void traverseRight(Node* root, vector<int> &ans) {
    // base case: NULL or leaf node
    if ((root == NULL) || (root->left == NULL && root->right == NULL)) {
        return;
    }

    if (root->right) {
        traverseRight(root->right, ans);
    } else {
        traverseRight(root->left, ans);
    }

    // store (reverse order)
    ans.push_back(root->data);
}

vector<int> boundary(Node* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }

    ans.push_back(root->data);

    // 1. Left part store
    traverseLeft(root->left, ans);

    // 2. Leaf nodes store (left subtree & right subtree separately)
    traverseLeaf(root->left, ans);
    traverseLeaf(root->right, ans);

    // 3. Right part store (reverse order)
    traverseRight(root->right, ans);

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

    // Input: 1 2 4 -1 -1 5 8 -1 -1 9 -1 -1 3 -1 6 10 -1 -1 11 -1 -1
    root = buildTree(root);

    vector<int> ans = boundary(root);

    cout << "Boundary Traversal: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
Boundary Traversal: 1 2 4 8 9 10 11 6 3 
*/