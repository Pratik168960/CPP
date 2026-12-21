/*
LECTURE 63 (PROBLEM 2): DIAMETER OF BINARY TREE

THE GOAL:
- Given the root of a Binary Tree, find its diameter
  (number of nodes on the longest path between any two end nodes).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Recursive diameter() calling height()  -> O(N^2) Time
  2. Approach 2: Optimized diameterFast() using pair     -> O(N) Time

THE APPROACH:
- Three possibilities for the longest path:
  * op1: Diameter lies completely in the left subtree.
  * op2: Diameter lies completely in the right subtree.
  * op3: Diameter passes through root = leftHeight + rightHeight + 1.
  * Final answer = max(op1, max(op2, op3)).

- Approach 2 (pair<int, int> = {diameter, height}):
  1. Base Case (root == NULL) -> return {0, 0}.
  2. Recursively compute 'left' and 'right' pairs.
  3. op1 = left.first, op2 = right.first,
     op3 = left.second + right.second + 1.
  4. ans.first  = max(op1, max(op2, op3));
     ans.second = max(left.second, right.second) + 1;
  5. Return ans.

SAMPLE INPUT:
- 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1

TREE STRUCTURE:
          1
        /   \
       3     5
      / \   /
     7  11 17

- Longest path: 7 -> 3 -> 1 -> 5 -> 17 (5 nodes) -> Diameter = 5

COMPLEXITY:
- Approach 1 (Naive):     Time O(N^2) | Space O(H)
- Approach 2 (Optimized): Time O(N)   | Space O(H) (up to O(N) for skewed tree)
*/

#include <algorithm>
#include <iostream>
#include <utility>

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

// Helper for Approach 1
int height(Node* node) {
    if (node == NULL) {
        return 0;
    }

    int left = height(node->left);
    int right = height(node->right);

    return max(left, right) + 1;
}

//
// APPROACH 1: NAIVE SOLUTION (Time: O(N^2), Space: O(H))
//
int diameter(Node* root) {
    // base case
    if (root == NULL) {
        return 0;
    }

    int op1 = diameter(root->left);
    int op2 = diameter(root->right);
    int op3 = height(root->left) + height(root->right) + 1;

    int ans = max(op1, max(op2, op3));
    return ans;
}

//
// APPROACH 2: OPTIMIZED USING PAIR (Time: O(N), Space: O(H))
// first  -> diameter
// second -> height
//
pair<int, int> diameterFast(Node* root) {
    // base case
    if (root == NULL) {
        pair<int, int> p = make_pair(0, 0);
        return p;
    }

    pair<int, int> left = diameterFast(root->left);
    pair<int, int> right = diameterFast(root->right);

    int op1 = left.first;
    int op2 = right.first;
    int op3 = left.second + right.second + 1;

    pair<int, int> ans;
    ans.first = max(op1, max(op2, op3));
    ans.second = max(left.second, right.second) + 1;

    return ans;
}

int diameterOptimized(Node* root) {
    return diameterFast(root).first;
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

    cout << "Diameter (Approach 1 - O(N^2)): " << diameter(root) << endl;
    cout << "Diameter (Approach 2 - O(N)):   " << diameterOptimized(root) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1):
Diameter (Approach 1 - O(N^2)): 5
Diameter (Approach 2 - O(N)):   5
*/