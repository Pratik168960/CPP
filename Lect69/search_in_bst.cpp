/*
LECTURE 69 (PART 2): SEARCH IN A BST
(LeetCode 700 - Easy | CodeStudio: Search In BST)

THE GOAL:
- Given a BST and a target value 'x', return true if 'x'
  is present in the BST, otherwise return false.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Recursive -> Space O(H) (up to O(N) skewed)
  2. Approach 2: Iterative -> Space O(1)

NOTE FOR LEETCODE 700:
- Return TreeNode* instead of bool (return NULL if not found,
  and return 'root' / 'temp' on match).

SAMPLE INPUT (Video Example):
- BST: 21 10 50 5 15 40 60 55 70 -1
- Search x = 55 -> Found
- Search x = 25 -> Not Found

COMPLEXITY:
- Time Complexity:  Average O(log N) / O(H) | Worst Case (skewed) O(N)
- Space Complexity:
  * Approach 1 (Recursive): O(H) (up to O(N) skewed)
  * Approach 2 (Iterative): O(1)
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

// ========================================================
// APPROACH 1: RECURSIVE (Time: O(H)/O(N), Space: O(H))
// ========================================================
bool searchInBST(Node* root, int x) {
    // base case
    if (root == NULL) {
        return false;
    }
    if (root->data == x) {
        return true;
    }

    if (root->data > x) {
        // left part me search karo
        return searchInBST(root->left, x);
    } else {
        // right part me search karo
        return searchInBST(root->right, x);
    }
}

// ========================================================
// APPROACH 2: ITERATIVE (Time: O(H)/O(N), Space: O(1))
// ========================================================
bool searchInBSTIterative(Node* root, int x) {
    Node* temp = root;

    while (temp != NULL) {
        if (temp->data == x) {
            return true;
        }
        if (temp->data > x) {
            temp = temp->left;
        } else {
            temp = temp->right;
        }
    }

    return false;
}

int main() {
    Node* root = NULL;

    // Sample Input: 21 10 50 5 15 40 60 55 70 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int x;
    cout << "Enter value to search: ";
    cin >> x;

    cout << "Search (Recursive): "
         << (searchInBST(root, x) ? "Found" : "Not Found") << endl;
    cout << "Search (Iterative): "
         << (searchInBSTIterative(root, x) ? "Found" : "Not Found") << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 21 10 50 5 15 40 60 55 70 -1, x = 55):
Search (Recursive): Found
Search (Iterative): Found
*/