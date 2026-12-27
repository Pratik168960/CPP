/*
LECTURE 73: LARGEST BST IN A BINARY TREE
(LC 333 - Typically Premium | Free on CodeStudio & GFG)
(Related Free Hard: LC 1373 - Maximum Sum BST in Binary Tree)

THE GOAL:
- Given the root of a Binary Tree, find and return the size
  (number of nodes) of the largest subtree that is a valid BST.
- Implement BOTH approaches discussed in the lecture:
  1. Approach 1: Brute Force (call isBST at every node) -> O(N^2) Time
  2. Approach 2: Optimized Bottom-Up using 'info' class -> O(N) Time

THE APPROACH (Approach 2 - Optimal Bottom-Up):
- Define class 'info' holding 4 fields per subtree:
  1. maxi  -> maximum node value in the subtree
  2. mini  -> minimum node value in the subtree
  3. isBST -> whether the subtree is a valid BST
  4. size  -> total number of nodes in the subtree

- solve(root, ans) [ans passed by reference]:
  1. Base Case (root == NULL):
     return {INT_MIN, INT_MAX, true, 0};
  2. Postorder calls:
     info left  = solve(root->left, ans);
     info right = solve(root->right, ans);
  3. Compute currNode:
     currNode.size = left.size + right.size + 1;
     currNode.maxi = max(root->data, right.maxi);
     currNode.mini = min(root->data, left.mini);
     if (left.isBST && right.isBST &&
         (root->data > left.maxi && root->data < right.mini)) {
         currNode.isBST = true;
     } else {
         currNode.isBST = false;
     }
  4. Update answer:
     if (currNode.isBST) {
         ans = max(ans, currNode.size);
     }
  5. Return currNode.

NOTE:
- Uses strict (<, >) BST ordering. If node data can equal INT_MIN
  or INT_MAX, switch maxi/mini to 'long long' (LLONG_MIN / LLONG_MAX).
- For LC 1373 (Maximum Sum BST): track subtree 'sum' instead of 'size'
  and initialize maxSum = 0.

SAMPLE INPUT 1 (Video Example):
- Tree: 5 2 1 -1 -1 3 -1 -1 4 -1 -1
          5
        /   \
       2     4
      / \
     1   3

DRY RUN (Approach 2):
- Node 1: returns {1, 1, true, 1}   | maxSize = 1
- Node 3: returns {3, 3, true, 1}   | maxSize = 1
- Node 2: 2 > 1 && 2 < 3 -> valid!
          returns {3, 1, true, 3}   | maxSize = 3
- Node 4: returns {4, 4, true, 1}   | maxSize = 3
- Node 5: 5 > 3 && 5 < 4 -> FALSE!
          returns {5, 1, false, 5}  | maxSize = 3
- Output: 3

SAMPLE INPUT 2 (Entire Tree is a Valid BST):
- Tree: 4 2 1 -1 -1 3 -1 -1 6 5 -1 -1 7 -1 -1 -> Output: 7

COMPLEXITY:
- Approach 1 (Brute Force): Time O(N^2) | Space O(H) (up to O(N) skewed)
- Approach 2 (Optimized):   Time O(N)   | Space O(H) (up to O(N) skewed)
*/

#include <algorithm>
#include <climits>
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

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2), Space: O(H))
// ========================================================
bool isBST(Node* root, long long minVal, long long maxVal) {
    if (root == NULL) {
        return true;
    }

    if (root->data > minVal && root->data < maxVal) {
        return isBST(root->left, minVal, root->data) &&
               isBST(root->right, root->data, maxVal);
    }

    return false;
}

int countNodes(Node* root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int largestBSTBrute(Node* root) {
    if (root == NULL) {
        return 0;
    }

    if (isBST(root, LONG_MIN, LONG_MAX)) {
        return countNodes(root);
    }

    return max(largestBSTBrute(root->left), largestBSTBrute(root->right));
}

// ========================================================
// APPROACH 2: OPTIMIZED BOTTOM-UP (Time: O(N), Space: O(H))
// ========================================================
class info {
public:
    int maxi;
    int mini;
    bool isBST;
    int size;
};

info solve(Node* root, int &ans) {
    // base case
    if (root == NULL) {
        return {INT_MIN, INT_MAX, true, 0};
    }

    info left = solve(root->left, ans);
    info right = solve(root->right, ans);

    info currNode;

    currNode.size = left.size + right.size + 1;
    currNode.maxi = max(root->data, right.maxi);
    currNode.mini = min(root->data, left.mini);

    if (left.isBST && right.isBST &&
        (root->data > left.maxi && root->data < right.mini)) {
        currNode.isBST = true;
    } else {
        currNode.isBST = false;
    }

    // answer update
    if (currNode.isBST) {
        ans = max(ans, currNode.size);
    }

    return currNode;
}

int largestBST(Node* root) {
    int maxSize = 0;
    info temp = solve(root, maxSize);
    return maxSize;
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

    // Input: 5 2 1 -1 -1 3 -1 -1 4 -1 -1
    root = buildTree(root);

    cout << "Largest BST size (Approach 1 - Brute Force O(N^2)): "
         << largestBSTBrute(root) << endl;
    cout << "Largest BST size (Approach 2 - Optimized O(N)):     "
         << largestBST(root) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 5 2 1 -1 -1 3 -1 -1 4 -1 -1):
Largest BST size (Approach 1 - Brute Force O(N^2)): 3
Largest BST size (Approach 2 - Optimized O(N)):     3
*/