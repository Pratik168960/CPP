/*
LECTURE 71 (PROBLEM 3): NORMAL BST TO BALANCED BST
(LeetCode 1382: Balance a Binary Search Tree - Medium)

THE GOAL:
- Convert a normal (possibly unbalanced/skewed) BST into a
  height-balanced BST where |height(left) - height(right)| <= 1
  for every node.

THE APPROACH (Inorder + Build from Middle):
- Step 1: Store sorted inorder traversal in vector<int> inorderVal.
- Step 2: Recursively construct the balanced BST via inorderToBST(s, e, in):
          * Base Case: if (s > e) -> return NULL.
          * int mid = (s + e) / 2;
          * Node* root = new Node(in[mid]);
          * root->left  = inorderToBST(s, mid - 1, in);
          * root->right = inorderToBST(mid + 1, e, in);
          * return root;

SAMPLE INPUT (Video Example):
- BST: 50 30 60 20 70 10 80 -1
- Inorder: 10 20 30 50 60 70 80

BALANCED BST OUTPUT (Level Order):
        50
      /    \
    20      70
   /  \    /  \
  10  30  60  80

COMPLEXITY:
- Time Complexity:  O(N) — O(N) inorder + O(N) tree construction
- Space Complexity: O(N) — inorderVal vector (+ O(log N) balanced stack)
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

Node* inorderToBST(int s, int e, vector<int> &in) {
    // base case
    if (s > e) {
        return NULL;
    }

    int mid = (s + e) / 2;
    Node* root = new Node(in[mid]);
    root->left = inorderToBST(s, mid - 1, in);
    root->right = inorderToBST(mid + 1, e, in);

    return root;
}

Node* balancedBst(Node* root) {
    vector<int> inorderVal;
    // store inorder -> sorted values
    inorder(root, inorderVal);

    return inorderToBST(0, (int)inorderVal.size() - 1, inorderVal);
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

    // Sample Input: 50 30 60 20 70 10 80 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    cout << "\nOriginal BST (Level Order):" << endl;
    levelOrderTraversal(root);

    Node* balRoot = balancedBst(root);

    cout << "\nBalanced BST (Level Order):" << endl;
    levelOrderTraversal(balRoot);

    return 0;
}

/*
EXPECTED OUTPUT (Input: 50 30 60 20 70 10 80 -1):
Original BST (Level Order):
50 
30 60 
20 70 
10 80 

Balanced BST (Level Order):
50 
20 70 
10 30 60 80 
*/