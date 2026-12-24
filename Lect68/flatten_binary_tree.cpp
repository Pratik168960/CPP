/*
LECTURE 68 (PART 2): FLATTEN A BINARY TREE TO LINKED LIST
(LeetCode 114 - Medium | GFG: Flatten Binary Tree to LL)

THE GOAL:
- Flatten a Binary Tree into a Linked List IN-PLACE following
  Preorder traversal order (N -> L -> R):
  * Every node's 'left' pointer must be NULL.
  * Every node's 'right' pointer must point to the next node
    in preorder sequence.
  * Constraints: O(N) Time and O(1) Extra Space.

THE APPROACH (Morris Traversal Style - Single Pass):
1. Initialize Node* curr = root.
2. While (curr != NULL):
   - If (curr->left != NULL):
     * Find inorder predecessor 'pred' of curr:
         Node* pred = curr->left;
         while (pred->right != NULL) pred = pred->right;
     * Step A: Link predecessor's right to current's right subtree
         pred->right = curr->right;
       (MUST happen before overwriting curr->right!)
     * Step B: Shift left subtree to the right
         curr->right = curr->left;
     * Step C: Null out left pointer in the same pass
         curr->left = NULL;
   - Move forward: curr = curr->right.

NOTE FOR LEETCODE 114:
- Rename Node -> TreeNode and data -> val. Exact same flatten() works!

SAMPLE INPUT 1 (Video Example 1):
- 1 2 3 -1 -1 4 -1 -1 5 -1 6 -1 -1

TREE STRUCTURE:
        1                 1
      /   \                \
     2     5      ==>       2
    / \     \                \
   3   4     6                3
                               \
                                4
                                 \
                                  5
                                   \
                                    6 -> NULL

SAMPLE INPUT 2 (Video Example 2):
- 1 3 -1 -1 4 2 -1 -1 5 -1 -1
- Flattened Output: 1 -> 3 -> 4 -> 2 -> 5 -> NULL

COMPLEXITY:
- Time Complexity:  O(N) — each node is visited a constant number of times
- Space Complexity: O(1) — in-place pointer rewiring, no recursion/stack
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

void flatten(Node* root) {
    Node* curr = root;

    while (curr != NULL) {
        if (curr->left) {
            Node* pred = curr->left;
            while (pred->right) {
                pred = pred->right;
            }

            pred->right = curr->right;
            curr->right = curr->left;
            curr->left = NULL;
        }
        curr = curr->right;
    }
}

void printFlattened(Node* root) {
    Node* curr = root;
    while (curr != NULL) {
        cout << curr->data << " -> ";
        curr = curr->right;
    }
    cout << "NULL" << endl;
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

    // Input: 1 2 3 -1 -1 4 -1 -1 5 -1 6 -1 -1
    root = buildTree(root);

    flatten(root);

    cout << "Flattened Linked List (via right pointers): ";
    printFlattened(root);

    return 0;
}

/*
EXPECTED OUTPUT (for sample input 1 above):
Flattened Linked List (via right pointers): 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL
*/