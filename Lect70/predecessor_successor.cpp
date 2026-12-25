/* 
LECTURE 70 (PROBLEM 3): PREDECESSOR AND SUCCESSOR IN BST
(CodeStudio Format: returns pair<int, int> | LC 285 is Premium) 

THE GOAL:
- Given a BST and a 'key', return pair<int, int> = {pred, succ}
  where 'pred' is the inorder predecessor and 'succ' is the
  inorder successor (-1 if either does not exist).

THE APPROACH (Iterative Single Pass + Subtree Extremes):
1. Initialize temp = root, pred = -1, succ = -1.
2. Search for 'key' while (temp != NULL && temp->data != key):
   - If (temp->data > key): succ = temp->data; temp = temp->left;
   - Else:                  pred = temp->data; temp = temp->right;
3. If (temp == NULL) -> key absent -> return {pred, succ}.
4. If temp->left != NULL:  pred = max (rightmost) node in temp->left.
5. If temp->right != NULL: succ = min (leftmost) node in temp->right.
6. Return make_pair(pred, succ).

SAMPLE INPUT:
- BST: 4 2 5 1 3 -1
        4
       / \
      2   5
     / \
    1   3
- key = 3 -> Predecessor: 2, Successor: 4
- key = 1 -> Predecessor: -1, Successor: 2
- key = 6 -> Predecessor: 5, Successor: -1

COMPLEXITY:
- Time Complexity:  Average O(log N) / O(H) | Worst Case (skewed) O(N)
- Space Complexity: O(1)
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

pair<int, int> predecessorSuccessor(Node* root, int key) {
    // find key
    Node* temp = root;
    int pred = -1;
    int succ = -1;

    while (temp != NULL && temp->data != key) {
        if (temp->data > key) {
            succ = temp->data;
            temp = temp->left;
        } else {
            pred = temp->data;
            temp = temp->right;
        }
    }

    // key not present in BST
    if (temp == NULL) {
        return make_pair(pred, succ);
    }

    // pred: maximum value in left subtree
    Node* leftTree = temp->left;
    while (leftTree != NULL) {
        pred = leftTree->data;
        leftTree = leftTree->right;
    }

    // succ: minimum value in right subtree
    Node* rightTree = temp->right;
    while (rightTree != NULL) {
        succ = rightTree->data ;
        rightTree = rightTree->left;
    }

    pair<int, int> ans = make_pair(pred, succ);
    return ans;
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

    // Sample Input: 4 2 5 1 3 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int key;
    cout << "Enter key: ";
    cin >> key;

    pair<int, int> ans = predecessorSuccessor(root, key);
    cout << "Predecessor: " << ans.first << endl;
    cout << "Successor:   " << ans.second << endl;

    return 0;
}

/* 
EXPECTED OUTPUT (Input: 4 2 5 1 3 -1, key = 3): 
Predecessor: 2
Successor:   4 
*/