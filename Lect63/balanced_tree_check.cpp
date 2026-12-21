/*
LECTURE 63 (PROBLEM 3): CHECK FOR BALANCED TREE

THE GOAL:
- Given the root of a Binary Tree, check whether it is
  height-balanced: for every node, |height(left) - height(right)| <= 1.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Recursive isBalanced() calling height() -> O(N^2) Time
  2. Approach 2: Optimized isBalancedFast() using pair   -> O(N) Time

THE APPROACH:
- Approach 2 (pair<bool, int> = {isBalanced, height}):
  1. Base Case (root == NULL) -> return {true, 0}.
  2. Recursively compute 'left' and 'right' pairs.
  3. leftAns  = left.first;
     rightAns = right.first;
     diff     = abs(left.second - right.second) <= 1;
  4. ans.second = max(left.second, right.second) + 1;
     ans.first  = (leftAns && rightAns && diff);
  5. Return ans.

SAMPLE INPUTS:
- Balanced:     1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1  -> Yes
- Not Balanced: 1 2 3 -1 -1 -1 -1                    -> No

COMPLEXITY:
- Approach 1 (Naive):     Time O(N^2) | Space O(H)
- Approach 2 (Optimized): Time O(N)   | Space O(H)
*/

#include <algorithm>
#include <cstdlib>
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

// ========================================================
// APPROACH 1: NAIVE SOLUTION (Time: O(N^2), Space: O(H))
// ========================================================
bool isBalanced(Node* root) {
    // base case
    if (root == NULL) {
        return true;
    }

    bool left = isBalanced(root->left);
    bool right = isBalanced(root->right);

    bool diff = abs(height(root->left) - height(root->right)) <= 1;

    if (left && right && diff) {
        return true;
    } else {
        return false;
    }
}

// ========================================================
// APPROACH 2: OPTIMIZED USING PAIR (Time: O(N), Space: O(H))
// first  -> isBalanced
// second -> height
// ========================================================
pair<bool, int> isBalancedFast(Node* root) {
    // base case
    if (root == NULL) {
        pair<bool, int> p = make_pair(true, 0);
        return p;
    }

    pair<bool, int> left = isBalancedFast(root->left);
    pair<bool, int> right = isBalancedFast(root->right);

    bool leftAns = left.first;
    bool rightAns = right.first;
    bool diff = abs(left.second - right.second) <= 1;

    pair<bool, int> ans;
    ans.second = max(left.second, right.second) + 1;

    if (leftAns && rightAns && diff) {
        ans.first = true;
    } else {
        ans.first = false;
    }

    return ans;
}

bool isBalancedOptimized(Node* root) {
    return isBalancedFast(root).first;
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

    cout << "Is Balanced (Approach 1 - O(N^2)): "
         << (isBalanced(root) ? "Yes" : "No") << endl;
    cout << "Is Balanced (Approach 2 - O(N)):   "
         << (isBalancedOptimized(root) ? "Yes" : "No") << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1):
Is Balanced (Approach 1 - O(N^2)): Yes
Is Balanced (Approach 2 - O(N)):   Yes
*/