/*
LECTURE 71 (PROBLEM 2): FLATTEN BST TO A SORTED LIST
(LeetCode 897: Increasing Order Search Tree - Easy)

THE GOAL:
- Convert a BST into a sorted right-skewed linked list where:
  * Every node's 'left' pointer is NULL.
  * Every node's 'right' pointer points to the next greater node.
  * The last node has both left = NULL and right = NULL.

THE APPROACH (Inorder Values + Linked Chain Construction):
- Step 1: Store sorted node values using Inorder traversal into inorderVal.
          (If root == NULL -> return NULL.)
- Step 2: Create newRoot = new Node(inorderVal[0]) and set curr = newRoot.
          For i = 1 to n - 1:
            * temp = new Node(inorderVal[i]);
            * curr->left  = NULL;
            * curr->right = temp;
            * curr = temp;
- Step 3: Set last node's pointers:
            * curr->left  = NULL;
            * curr->right = NULL;
          Return newRoot.

(Note: The lecture also discusses storing Node* pointers directly in the
 vector and rewiring them in-place to avoid allocating new nodes.)

SAMPLE INPUT:
- BST: 4 2 6 1 3 5 7 -1

TREE STRUCTURE:
          4
        /   \
       2     6
      / \   / \
     1   3 5   7

- Output: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> NULL

COMPLEXITY:
- Time Complexity:  O(N) — O(N) inorder + O(N) list linking
- Space Complexity: O(N) — inorderVal vector (+ newly built nodes)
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

void inorder(Node* root, vector<int> &in) {
    if (root == NULL) {
        return;
    }

    inorder(root->left, in);
    in.push_back(root->data);
    inorder(root->right, in);
}

Node* flatten(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    vector<int> inorderVal;
    // store inorder -> sorted values
    inorder(root, inorderVal);
    int n = inorderVal.size();

    Node* newRoot = new Node(inorderVal[0]);
    Node* curr = newRoot;

    // 2nd step: link nodes via right pointer, set left to NULL
    for (int i = 1; i < n; i++) {
        Node* temp = new Node(inorderVal[i]);
        curr->left = NULL;
        curr->right = temp;
        curr = temp;
    }

    // 3rd step: terminate last node
    curr->left = NULL;
    curr->right = NULL;

    return newRoot;
}

void printFlattened(Node* root) {
    Node* curr = root;
    while (curr != NULL) {
        cout << curr->data << " -> ";
        curr = curr->right;
    }
    cout << "NULL" << endl;
}

Node* insertIntoBST(Node* root, int d) {
    if (root == NULL) {
        root = new Node(d);
        return root;
    }

    if (d > root->data) {
        root->right = insertIntoBST(root->right, d);
    } else {
        root->left = insertIntoBST(root->left, d);
    }

    return root;
}

void takeInput(Node* &root) {
    int data;
    cin >> data;

    while (data != -1) {
        root = insertIntoBST(root, data);
        cin >> data;
    }
}

int main() {
    Node* root = NULL;

    // Sample Input: 4 2 6 1 3 5 7 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    Node* flatRoot = flatten(root);

    cout << "Flattened Sorted List: ";
    printFlattened(flatRoot);

    return 0;
}

/*
EXPECTED OUTPUT (Input: 4 2 6 1 3 5 7 -1):
Flattened Sorted List: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> NULL
*/