/*
LECTURE 65 (PROBLEM 5): MAXIMUM SUM OF NON-ADJACENT NODES
(LeetCode 337: House Robber III - Medium | Free)

THE GOAL:
- Return the maximum sum of nodes in a Binary Tree such that no
  two selected nodes are directly connected (parent & child).

THE APPROACH (Tree DP Using pair<int, int>):
- For each node, return pair<int, int>:
  * first  = max sum INCLUDING the current node
  * second = max sum EXCLUDING the current node
- solve(root):
  1. Base Case (root == NULL) -> return {0, 0}.
  2. left  = solve(root->left);
     right = solve(root->right);
  3. res.first  = root->data + left.second + right.second;
     res.second = max(left.first, left.second) + max(right.first, right.second);
  4. Return res.
- Final Answer = max(ans.first, ans.second).

NOTE FOR LEETCODE 337:
- Rename Node -> TreeNode, data -> val, and getMaxSum -> rob.

SAMPLE INPUT (Video Example):
- 1 2 4 -1 -1 -1 3 5 -1 -1 6 -1 -1

TREE STRUCTURE:
        1
      /   \
     2     3
    /     / \
   4     5   6

- Include root (1): 1 + 4 + 5 + 6 = 16  <-- Maximum
- Exclude root (1): 4 + 11        = 15

COMPLEXITY:
- Time Complexity:  O(N) — visits every node once
- Space Complexity: O(H) — recursion stack (up to O(N) for skewed tree)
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

// first  -> max sum including current node
// second -> max sum excluding current node
pair<int, int> solve(Node* root) {
    // base case
    if (root == NULL) {
        pair<int, int> p = make_pair(0, 0);
        return p;
    }

    pair<int, int> left = solve(root->left);
    pair<int, int> right = solve(root->right);

    pair<int, int> res;
    res.first = root->data + left.second + right.second;
    res.second = max(left.first, left.second) + max(right.first, right.second);

    return res;
}

int getMaxSum(Node* root) {
    pair<int, int> ans = solve(root);
    return max(ans.first, ans.second);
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

    // Input: 1 2 4 -1 -1 -1 3 5 -1 -1 6 -1 -1
    root = buildTree(root);

    cout << "Max sum of non-adjacent nodes: " << getMaxSum(root) << endl;

    return 0;
}

/* 
EXPECTED OUTPUT (for sample input above):
Max sum of non-adjacent nodes: 16
*/