/*
LECTURE 71 (PROBLEM 1): TWO SUM IN A BST
(LeetCode 653: Two Sum IV - Input is a BST - Easy)

THE GOAL:
- Given a BST and a 'target' integer, return true if there exist
  two distinct nodes in the BST whose values sum to 'target'.

THE APPROACH (Inorder + Two-Pointer Technique):
- Step 1: Store the BST's Inorder traversal in vector<int> inorderVal.
          (BST inorder is always sorted in ascending order.)
- Step 2: Run two pointers i = 0, j = inorderVal.size() - 1:
          * sum = inorderVal[i] + inorderVal[j];
          * If (sum == target) -> return true.
          * If (sum > target)  -> j-- (need a smaller sum).
          * Else               -> i++ (need a larger sum).
- Step 3: If loop ends without a match, return false.

NOTE FOR LEETCODE 653:
- Rename Node -> TreeNode, data -> val, and target -> k.

SAMPLE INPUT (Video Example):
- BST:    10 6 12 2 8 11 15 -1
- Target: 20

TREE STRUCTURE:
          10
        /    \
       6      12
      / \    /  \
     2   8  11  15

- Inorder: 2 6 8 10 11 12 15
- Pair found: 8 + 12 = 20 -> Pair Exists

COMPLEXITY:
- Time Complexity:  O(N) — O(N) inorder + O(N) two-pointer scan
- Space Complexity: O(N) — stores N values in inorderVal (+ O(H) stack)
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

bool twoSumInBST(Node* root, int target) {
    vector<int> inorderVal;
    // store inorder -> sorted values
    inorder(root, inorderVal);

    // use 2 pointer approach to check if pair exists
    int i = 0;
    int j = (int)inorderVal.size() - 1;

    while (i < j) {
        int sum = inorderVal[i] + inorderVal[j];
        if (sum == target) {
            return true;
        } else if (sum > target) {
            j--;
        } else {
            i++;
        }
    }

    return false;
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

    // Sample Input: 10 6 12 2 8 11 15 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    int target;
    cout << "Enter target sum: ";
    cin >> target;

    if (twoSumInBST(root, target)) {
        cout << "Pair exists for target " << target << endl;
    } else {
        cout << "No pair found for target " << target << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (Input: 10 6 12 2 8 11 15 -1, target = 20):
Pair exists for target 20
*/