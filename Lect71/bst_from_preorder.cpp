/*
LECTURE 71 (PROBLEM 4): CONSTRUCT BST FROM PREORDER
(LeetCode 1008 - Medium)

THE GOAL:
- Given the Preorder traversal array of a BST, construct
  and return the BST.

ALL 3 APPROACHES DISCUSSED:
1. Insert elements one by one using insertIntoBST() -> O(N^2) worst case
2. Sort preorder to get inorder, then reuse Lect 66  -> O(N log N)
3. Min/Max Range Bound Recursion (implemented below) -> O(N) Time

THE APPROACH (Approach 3 - Optimal Range Bound):
- solve(preorder, mini, maxi, i) with 'i' passed by reference:
  1. If (i >= preorder.size()) -> return NULL.
  2. If (preorder[i] < mini || preorder[i] > maxi) -> return NULL.
  3. Node* root = new Node(preorder[i++]);
  4. root->left  = solve(preorder, mini, root->data, i);
  5. root->right = solve(preorder, root->data, maxi, i);
  6. return root;

HOMEWORK NOTE FROM VIDEO:
- You can drop 'mini' and solve using ONLY the upper bound 'maxi'
  (left call passes root->data; right call passes ancestor's maxi).

SAMPLE INPUT (Video Example):
- n = 8
- preorder: 20 10 5 15 13 35 30 42

CONSTRUCTED BST:
          20
        /    \
      10      35
     /  \    /  \
    5   15  30  42
       /
      13

COMPLEXITY:
- Time Complexity:  O(N) — total recursive calls = 2N + 1
- Space Complexity: O(H) — recursion call stack (up to O(N) skewed)
*/

#include <climits>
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

Node* solve(vector<int> &preorder, int mini, int maxi, int &i) {
    // base case: all elements used
    if (i >= (int)preorder.size()) {
        return NULL;
    }

    // element falls outside valid BST range for this subtree
    if (preorder[i] < mini || preorder[i] > maxi) {
        return NULL;
    }

    Node* root = new Node(preorder[i++]);
    root->left = solve(preorder, mini, root->data, i);
    root->right = solve(preorder, root->data, maxi, i);

    return root;
}

Node* preorderToBST(vector<int> &preorder) {
    int mini = INT_MIN;
    int maxi = INT_MAX;
    int i = 0;

    return solve(preorder, mini, maxi, i);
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

void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    vector<int> preorder(n);
    cout << "Enter preorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> preorder[i];
    }

    Node* root = preorderToBST(preorder);

    cout << "\nConstructed BST (Level Order):" << endl;
    levelOrderTraversal(root);

    cout << "Inorder traversal (verify sorted): ";
    inorder(root);
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (n = 8, preorder = 20 10 5 15 13 35 30 42):
Constructed BST (Level Order):
20 
10 35 
5 15 30 42 
13 
Inorder traversal (verify sorted): 5 10 13 15 20 30 35 42 
*/