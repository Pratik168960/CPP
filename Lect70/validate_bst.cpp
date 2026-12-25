/*
LECTURE 70 (PROBLEM 1): VALIDATE BST
(LeetCode 98 - Medium | CodeStudio: Partial BST)

THE GOAL:
- Given the root of a Binary Tree, check whether it is a valid
  Binary Search Tree (strictly: left < node < right for entire
  subtrees, not just immediate children).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Inorder Traversal Sorted Check (Time O(N), Space O(N))
  2. Approach 2: Min/Max Range Checking          (Time O(N), Space O(H))

THE APPROACH (Approach 2 - Optimal Space):
- isBST(root, min, max):
  1. Base Case: if (root == NULL) -> return true.
  2. Check current node against range:
       if (root->data > min && root->data < max):
         left  = isBST(root->left,  min, root->data);
         right = isBST(root->right, root->data, max);
         return (left && right);
       else:
         return false;
- Start with range (LONG_MIN, LONG_MAX) to safely handle INT_MIN / INT_MAX
  node values on LeetCode 98.
- (Note: CodeStudio's Partial BST allows duplicates -> uses >= and <=.)

SAMPLE INPUT 1 (Valid BST via buildTree):
- 10 8 7 -1 -1 9 -1 -1 21 -1 27 -1 -1  -> Valid BST

SAMPLE INPUT 2 (Invalid BST - classic range trap):
- 10 5 2 -1 -1 12 -1 -1 20 -1 -1
          10
         /  \
        5    20
       / \
      2   12   <-- 12 > 5 locally, but 12 > 10 violates root's left bound!
  -> NOT a Valid BST

COMPLEXITY:
- Approach 1 (Inorder Vector): Time O(N) | Space O(N)
- Approach 2 (Min/Max Range):  Time O(N) | Space O(H) (up to O(N) skewed)
*/

#include <climits>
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

// ========================================================
// APPROACH 1: INORDER TRAVERSAL CHECK (Time: O(N), Space: O(N))
// ========================================================
void inorderStore(Node* root, vector<int> &in) {
    if (root == NULL) {
        return;
    }

    inorderStore(root->left, in);
    in.push_back(root->data);
    inorderStore(root->right, in);
}

bool validateBSTInorder(Node* root) {
    vector<int> in;
    inorderStore(root, in);

    for (int i = 0; i + 1 < in.size(); i++) {
        if (in[i] >= in[i + 1]) {
            return false;
        }
    }

    return true;
}

// ========================================================
// APPROACH 2: MIN/MAX RANGE (Time: O(N), Space: O(H))
// ========================================================
bool isBST(Node* root, long long minVal, long long maxVal) {
    // base case
    if (root == NULL) {
        return true;
    }

    if (root->data > minVal && root->data < maxVal) {
        bool left = isBST(root->left, minVal, root->data);
        bool right = isBST(root->right, root->data, maxVal);
        return (left && right);
    } else {
        return false;
    }
}

bool validateBST(Node* root) {
    return isBST(root, LONG_MIN, LONG_MAX);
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

    // Valid example:   10 8 7 -1 -1 9 -1 -1 21 -1 27 -1 -1
    // Invalid example: 10 5 2 -1 -1 12 -1 -1 20 -1 -1
    root = buildTree(root);

    cout << "Approach 1 (Inorder): "
         << (validateBSTInorder(root) ? "Valid BST" : "NOT a Valid BST") << endl;
    cout << "Approach 2 (Range):   "
         << (validateBST(root) ? "Valid BST" : "NOT a Valid BST") << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for invalid example: 10 5 2 -1 -1 12 -1 -1 20 -1 -1):
Approach 1 (Inorder): NOT a Valid BST
Approach 2 (Range):   NOT a Valid BST
*/