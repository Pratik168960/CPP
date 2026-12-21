/*
LECTURE 63 (PROBLEM 5): SUM TREE

THE GOAL:
- Given a Binary Tree, return true if for EVERY non-leaf node:
      node->data == sum(left subtree) + sum(right subtree)
- An empty tree and leaf nodes are considered Sum Trees.

THE APPROACH (Optimized pair<bool, int> = {isSumTree, subtreeSum}):
1. Base Case 1 (root == NULL) -> return {true, 0}.
2. Base Case 2 (leaf node: left == NULL && right == NULL)
   -> return {true, root->data}.
3. Recursively compute 'leftAns' and 'rightAns' pairs:
   - isLeftSumTree  = leftAns.first
   - isRightSumTree = rightAns.first
   - leftSum        = leftAns.second
   - rightSum       = rightAns.second
   - condn          = (root->data == leftSum + rightSum)
4. If (isLeftSumTree && isRightSumTree && condn):
   - ans.first  = true;
   - ans.second = root->data + leftSum + rightSum; (same as 2 * root->data)
   Else:
   - ans.first  = false;
   - ans.second = 0;
5. Return ans.

SAMPLE INPUTS:
- Sum Tree:     3 1 -1 -1 2 -1 -1                       -> Yes
- Sum Tree:     26 10 4 -1 -1 6 -1 -1 3 -1 3 -1 -1      -> Yes
- Not Sum Tree: 10 20 10 -1 -1 10 -1 -1 30 -1 -1        -> No

COMPLEXITY:
- Time Complexity:  O(N) — visits every node once
- Space Complexity: O(H) — recursion call stack (up to O(N) for skewed tree)
*/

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

// first  -> isSumTree
// second -> total sum of subtree
pair<bool, int> isSumTreeFast(Node* root) {
    // base case 1: empty tree
    if (root == NULL) {
        pair<bool, int> p = make_pair(true, 0);
        return p;
    }

    // base case 2: leaf node
    if (root->left == NULL && root->right == NULL) {
        pair<bool, int> p = make_pair(true, root->data);
        return p;
    }

    pair<bool, int> leftAns = isSumTreeFast(root->left);
    pair<bool, int> rightAns = isSumTreeFast(root->right);

    bool isLeftSumTree = leftAns.first;
    bool isRightSumTree = rightAns.first;

    int leftSum = leftAns.second;
    int rightSum = rightAns.second;

    bool condn = (root->data == leftSum + rightSum);

    pair<bool, int> ans;

    if (isLeftSumTree && isRightSumTree && condn) {
        ans.first = true;
        ans.second = 2 * root->data; // root->data + leftSum + rightSum 
    } else {
        ans.first = false;
        ans.second = 0;
    }

    return ans;
}

bool isSumTree(Node* root) {
    return isSumTreeFast(root).first;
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

    // Input: 3 1 -1 -1 2 -1 -1
    root = buildTree(root);

    if (isSumTree(root)) {
        cout << "It is a Sum Tree" << endl;
    } else {
        cout << "It is NOT a Sum Tree" << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (for input: 3 1 -1 -1 2 -1 -1):
It is a Sum Tree
*/