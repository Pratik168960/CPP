/*
LECTURE 69 (HOMEWORK): INORDER PREDECESSOR & SUCCESSOR
IN A BST
(LC 285 - Typically Premium | Free on GFG / CodeStudio)

THE GOAL:
- Given a BST and a 'key', find its:
  1. Inorder Predecessor (largest element strictly smaller than key)
  2. Inorder Successor   (smallest element strictly greater than key)
- Print -1 if predecessor or successor does not exist.

THE APPROACH (Single-Pass Iterative):
1. Initialize Node* temp = root, Node* pred = NULL, Node* succ = NULL.
2. Search for 'key' from root:
   - If temp->data == key -> break.
   - If temp->data > key  -> succ = temp; temp = temp->left;
   - Else                 -> pred = temp; temp = temp->right;
3. If 'key' node is found (temp != NULL):
   - If temp->left != NULL  -> pred = max value (rightmost) in temp->left.
   - If temp->right != NULL -> succ = min value (leftmost) in temp->right.
   (If key is NOT in BST, pred and succ from step 2 are already the answers!)

SAMPLE INPUT (Video BST):
- BST: 50 20 70 10 30 90 110 -1
- key = 30  -> Predecessor: 20, Successor: 50
- key = 50  -> Predecessor: 30, Successor: 70
- key = 10  -> Predecessor: -1, Successor: 20
- key = 110 -> Predecessor: 90, Successor: -1
- key = 60  -> Predecessor: 50, Successor: 70 (key absent case)

COMPLEXITY:
- Time Complexity:  Average O(log N) / O(H) | Worst Case (skewed) O(N)
- Space Complexity: O(1) — iterative, no recursion stack or extra vector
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

Node* insertIntoBST(Node* root, int d) {
    // base case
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

void findPreSuc(Node* root, Node* &pred, Node* &succ, int key) {
    Node* temp = root;
    pred = NULL;
    succ = NULL;

    // Step 1: Search for key while tracking potential pred & succ ancestors
    while (temp != NULL) {
        if (temp->data == key) {
            break;
        } else if (temp->data > key) {
            succ = temp;
            temp = temp->left;
        } else {
            pred = temp;
            temp = temp->right;
        }
    }

    // If key is not found, pred and succ already hold the exact answers
    if (temp == NULL) {
        return;
    }

    // Step 2: If left subtree exists, predecessor is its rightmost (max) node
    Node* leftTree = temp->left;
    while (leftTree != NULL) {
        pred = leftTree;
        leftTree = leftTree->right;
    }

    // Step 3: If right subtree exists, successor is its leftmost (min) node
    Node* rightTree = temp->right;
    while (rightTree != NULL) {
        succ = rightTree;
        rightTree = rightTree->left;
    }
}

int main() {
    Node* root = NULL;

    // Sample Input: 50 20 70 10 30 90 110 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int key;
    cout << "Enter key: ";
    cin >> key;

    Node* pred = NULL;
    Node* succ = NULL;
    findPreSuc(root, pred, succ, key);

    cout << "Inorder Predecessor: " << (pred != NULL ? pred->data : -1) << endl;
    cout << "Inorder Successor:   " << (succ != NULL ? succ->data : -1) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 50 20 70 10 30 90 110 -1, key = 30):
Inorder Predecessor: 20
Inorder Successor:   50
*/