/*
LECTURE 63 (PROBLEM 1): HEIGHT OF BINARY TREE

THE GOAL:
- Given the root of a Binary Tree, find its height
  (number of nodes on the longest path from root to a leaf).

THE APPROACH:
- Base Case:
  If (node == NULL) -> return 0.
- Recursive Step:
  1. int left = height(node->left);
  2. int right = height(node->right);
  3. int ans = max(left, right) + 1;
  4. return ans;

SAMPLE INPUT:
- 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1

TREE STRUCTURE:
          1
        /   \
       3     5
      / \   /
     7  11 17

- Longest path: 1 -> 3 -> 7 (3 nodes) -> Height = 3

COMPLEXITY:
- Time Complexity:  O(N) — visits every node once
- Space Complexity: O(H) — recursion call stack (H = height; up to O(N) for skewed tree)
*/

#include <algorithm>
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

int height(Node* node) {
    // base case
    if (node == NULL) {
        return 0;
    }

    int left = height(node->left);
    int right = height(node->right);

    int ans = max(left, right) + 1;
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

    // Input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
    root = buildTree(root);

    cout << "Height of Binary Tree: " << height(root) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1):
Height of Binary Tree: 3
*/