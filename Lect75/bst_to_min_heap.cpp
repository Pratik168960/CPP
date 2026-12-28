/*
LECTURE 75 (PROBLEM 5 / HOMEWORK): CONVERT BST TO MIN HEAP
(Free on GFG / CodeStudio | Not standalone on LeetCode)

THE GOAL:
- Given a BST that is ALREADY a Complete Binary Tree (CBT),
  convert it into a Min Heap WITHOUT changing its structure,
  such that for every node, all values in its left subtree are
  strictly smaller than all values in its right subtree.

THE APPROACH (Inorder + Preorder Fill):
- Required ordering at every node:
  1. Min Heap order:  N < L and N < R
  2. Extra condition: L < R
  => Combined order:  N < L < R  (which is PREORDER traversal!)

- Step 1: Collect sorted node values using Inorder traversal into 'in'.
- Step 2: Traverse the tree in Preorder (N -> L -> R) and overwrite
          root->data = in[index++] (with 'index' passed by reference).

SAMPLE INPUT (Complete BST):
- 4 2 6 1 3 5 7 -1

BST:                  Converted Min Heap:
        4                      1
      /   \                  /   \
     2     6       ==>      2     5
    / \   / \              / \   / \
   1   3 5   7            3   4 6   7

- Inorder of BST:   1 2 3 4 5 6 7
- Preorder of Heap: 1 2 3 4 5 6 7

COMPLEXITY:
- Time Complexity:  O(N) — O(N) inorder + O(N) preorder fill
- Space Complexity: O(N) — vector 'in' (+ O(log N) balanced stack)
*/

#include <iostream>
#include <queue>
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

void fillPreorder(Node* root, vector<int> &in, int &index) {
    if (root == NULL) {
        return;
    }

    // N -> L -> R
    root->data = in[index++];
    fillPreorder(root->left, in, index);
    fillPreorder(root->right, in, index);
}

Node* convertToMinHeap(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    vector<int> in;
    inorder(root, in);

    int index = 0;
    fillPreorder(root, in, index);

    return root;
}

void levelOrderTraversal(Node* root) {
    if (root == NULL) {
        return;
    }

    queue<Node*> q;
    q.push(root);
    q.push(NULL);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        if (temp == NULL) {
            cout << endl;
            if (!q.empty()) {
                q.push(NULL);
            }
        } else {
            cout << temp->data << " ";
            if (temp->left) {
                q.push(temp->left);
            }
            if (temp->right) {
                q.push(temp->right);
            }
        }
    }
}

void printPreorder(Node* root) {
    if (root == NULL) {
        return;
    }

    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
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

    // Sample Input (must be a CBT BST): 4 2 6 1 3 5 7 -1
    cout << "Enter data to create a Complete BST (-1 to stop): " << endl;
    takeInput(root);

    cout << "\nOriginal BST (Level Order):" << endl;
    levelOrderTraversal(root);

    root = convertToMinHeap(root);

    cout << "\nConverted Min Heap (Level Order):" << endl;
    levelOrderTraversal(root);

    cout << "Preorder of Min Heap: ";
    printPreorder(root);
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 4 2 6 1 3 5 7 -1):
Original BST (Level Order):
4 
2 6 
1 3 5 7 

Converted Min Heap (Level Order):
1 
2 5 
3 4 6 7 
Preorder of Min Heap: 1 2 3 4 5 6 7 
*/