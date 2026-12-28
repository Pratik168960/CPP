/*
LECTURE 75 (PROBLEM 2): IS BINARY TREE HEAP
(Free on GFG | isCBT sub-problem = LC 958 - Medium)

THE GOAL:
- Given the root of a Binary Tree, check whether it is a valid
  Max Heap (must be BOTH a Complete Binary Tree AND follow
  Max Heap Order property).

THE APPROACH:
- Step 1: totalCount = countNodes(tree);
- Step 2: isCBT(tree, index = 0, totalCount) [0-based indexing]:
          * If root == NULL  -> return true.
          * If index >= cnt  -> gap detected -> return false.
          * Recurse left (2*index + 1) && right (2*index + 2).
- Step 3: isMaxOrder(tree) [called only after isCBT succeeds]:
          * Leaf node (left == NULL && right == NULL) -> return true.
          * Only left child (right == NULL) -> return (root->data > root->left->data).
            (Since CBT is already confirmed, left child must be a leaf.)
          * Both children -> isMaxOrder(left) && isMaxOrder(right) &&
            (root->data > root->left->data && root->data > root->right->data).
- (Note: Uses strict '>' like the lecture. Switch to '>=' if duplicates exist.)

SAMPLE INPUT 1 (Valid Max Heap):
- 10 9 7 -1 -1 6 -1 -1 8 5 -1 -1 -1
          10
        /    \
       9      8
      / \    /
     7   6  5
  -> Output: It is a Max Heap

SAMPLE INPUT 2 (Not a CBT - missing left child under 9? / gap before 5):
- 10 9 -1 -1 8 5 -1 -1 -1
  -> Output: It is NOT a Max Heap

COMPLEXITY:
- Time Complexity:  O(N) — O(N) countNodes + O(N) isCBT + O(N) isMaxOrder
- Space Complexity: O(H) — recursion call stack (up to O(N) before CBT check)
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

int countNodes(Node* root) {
    // base case
    if (root == NULL) {
        return 0;
    }

    int ans = 1 + countNodes(root->left) + countNodes(root->right);
    return ans;
}

bool isCBT(Node* root, int index, int cnt) {
    if (root == NULL) {
        return true;
    }

    if (index >= cnt) {
        return false;
    } else {
        bool left = isCBT(root->left, 2 * index + 1, cnt);
        bool right = isCBT(root->right, 2 * index + 2, cnt);
        return (left && right);
    }
}

bool isMaxOrder(Node* root) {
    // leaf node
    if (root->left == NULL && root->right == NULL) {
        return true;
    }

    // only left child exists
    if (root->right == NULL) {
        return (root->data > root->left->data);
    } else {
        // both children exist
        bool left = isMaxOrder(root->left);
        bool right = isMaxOrder(root->right);

        return (left && right &&
                (root->data > root->left->data && root->data > root->right->data));
    }
}

bool isHeap(Node* tree) {
    int index = 0;
    int totalCount = countNodes(tree);

    if (isCBT(tree, index, totalCount) && isMaxOrder(tree)) {
        return true;
    } else {
        return false;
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

    // Valid Max Heap: 10 9 7 -1 -1 6 -1 -1 8 5 -1 -1 -1
    // Not a CBT:      10 9 -1 -1 8 5 -1 -1 -1
    root = buildTree(root);

    if (isHeap(root)) {
        cout << "It is a Max Heap" << endl;
    } else {
        cout << "It is NOT a Max Heap" << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (Input: 10 9 7 -1 -1 6 -1 -1 8 5 -1 -1 -1):
It is a Max Heap
*/