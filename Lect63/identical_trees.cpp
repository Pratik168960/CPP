/*
LECTURE 63 (PROBLEM 4): DETERMINE IF TWO TREES ARE IDENTICAL

THE GOAL:
- Given the roots 'r1' and 'r2' of two Binary Trees, check
  whether they have the exact same structure and node values.

THE APPROACH:
- Base Cases:
  1. If (r1 == NULL && r2 == NULL) -> return true.
  2. If (r1 == NULL && r2 != NULL) -> return false.
  3. If (r1 != NULL && r2 == NULL) -> return false.
- Recursive Step:
  1. bool left  = isIdentical(r1->left, r2->left);
  2. bool right = isIdentical(r1->right, r2->right);
  3. bool value = (r1->data == r2->data);
  4. Return (left && right && value).

SAMPLE INPUT:
- Tree 1: 1 2 -1 -1 3 -1 -1
- Tree 2: 1 2 -1 -1 3 -1 -1  -> Identical
- Tree 2: 1 3 -1 -1 2 -1 -1  -> Not Identical

COMPLEXITY (Homework from Video):
- Time Complexity:  O(N) — where N is the number of nodes compared
- Space Complexity: O(H) — recursion call stack (H = min height; up to O(N))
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

bool isIdentical(Node* r1, Node* r2) {
    // base cases
    if (r1 == NULL && r2 == NULL) {
        return true;
    }
    if (r1 == NULL && r2 != NULL) {
        return false;
    }
    if (r1 != NULL && r2 == NULL) {
        return false;
    }

    bool left = isIdentical(r1->left, r2->left);
    bool right = isIdentical(r1->right, r2->right);
    bool value = (r1->data == r2->data);

    if (left && right && value) {
        return true;
    } else {
        return false;
    }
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
    cout << "--- Build Tree 1 ---" << endl;
    Node* r1 = NULL;
    r1 = buildTree(r1);

    cout << "\n--- Build Tree 2 ---" << endl;
    Node* r2 = NULL;
    r2 = buildTree(r2);

    if (isIdentical(r1, r2)) {
        cout << "\nBoth trees are Identical" << endl;
    } else {
        cout << "\nTrees are NOT Identical" << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (for both trees: 1 2 -1 -1 3 -1 -1):
Both trees are Identical
*/