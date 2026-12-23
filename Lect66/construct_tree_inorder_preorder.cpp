/*
LECTURE 66 (PROBLEM 1): CONSTRUCT BINARY TREE FROM
INORDER & PREORDER TRAVERSAL
(LeetCode 105 - Medium)

THE GOAL:
- Given Inorder (LNR) and Preorder (NLR) traversals of a
  Binary Tree of size N, construct the tree and verify it
  by printing its Postorder (LRN) traversal.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Linear search findPosition() -> O(N^2) Time
  2. Approach 2: Optimized std::map mapping   -> O(N log N) Time

THE APPROACH:
1. Take current root element from preorder: element = pre[index++].
   ('index' MUST be passed by reference so updates persist across calls.)
2. Create root = new Node(element).
3. Find 'position' of 'element' in inorder[].
4. Recurse LEFT first, then RIGHT (since preorder is N -> L -> R):
   - root->left  = solve(..., inorderStart, position - 1, ...);
   - root->right = solve(..., position + 1, inorderEnd, ...);
5. Base Case: if (index >= n || inorderStart > inorderEnd) return NULL.

NOTE:
- Both map-based lookup and global findPosition() assume all node values
  are distinct (guaranteed on LeetCode 105).
- For LeetCode 105: parameter order is (preorder, inorder) and use
  TreeNode / val. Using unordered_map gives O(N) average time.

SAMPLE INPUT 1 (Video Dry Run 1):
- n = 4
- inorder:  1 6 8 7
- preorder: 1 6 7 8
- Postorder output: 8 7 6 1

SAMPLE INPUT 2 (Video Dry Run 2):
- n = 6
- inorder:  3 1 4 0 5 2
- preorder: 0 1 3 4 2 5
- Postorder output: 3 4 1 5 2 0

COMPLEXITY (includes Homework Space Analysis):
- Approach 1 (Linear Search): Time O(N^2)     | Space O(H) (up to O(N))
- Approach 2 (std::map):      Time O(N log N) | Space O(N) (map + O(H) stack)
*/

#include <iostream>
#include <map>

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
// APPROACH 1: LINEAR SEARCH (Time: O(N^2), Space: O(H))
// ========================================================
int findPosition(int in[], int element, int n) {
    for (int i = 0; i < n; i++) {
        if (in[i] == element) {
            return i;
        }
    }
    return -1;
}

Node* solveLinear(int in[], int pre[], int &index, int inorderStart, int inorderEnd, int n) {
    // base case
    if (index >= n || inorderStart > inorderEnd) {
        return NULL;
    }

    int element = pre[index++];
    Node* root = new Node(element);
    int position = findPosition(in, element, n);

    // recursive calls (left first, then right)
    root->left = solveLinear(in, pre, index, inorderStart, position - 1, n);
    root->right = solveLinear(in, pre, index, position + 1, inorderEnd, n);

    return root;
}

Node* buildTreeLinear(int in[], int pre[], int n) {
    int preOrderIndex = 0;
    Node* ans = solveLinear(in, pre, preOrderIndex, 0, n - 1, n);
    return ans;
}

// ========================================================
// APPROACH 2: OPTIMIZED MAP (Time: O(N log N), Space: O(N))
// ========================================================
void createMapping(int in[], map<int, int> &nodeToIndex, int n) {
    for (int i = 0; i < n; i++) {
        nodeToIndex[in[i]] = i;
    }
}

Node* solve(int in[], int pre[], int &index, int inorderStart, int inorderEnd, int n, map<int, int> &nodeToIndex) {
    // base case
    if (index >= n || inorderStart > inorderEnd) {
        return NULL;
    }

    // create a root node for element
    int element = pre[index++];
    Node* root = new Node(element);

    // find element's index in inorder using map
    int position = nodeToIndex[element];

    // recursive calls (left first, then right)
    root->left = solve(in, pre, index, inorderStart, position - 1, n, nodeToIndex);
    root->right = solve(in, pre, index, position + 1, inorderEnd, n, nodeToIndex);

    return root;
}

Node* buildTree(int in[], int pre[], int n) {
    int preOrderIndex = 0;
    map<int, int> nodeToIndex;

    // create node to index mapping
    createMapping(in, nodeToIndex, n);

    Node* ans = solve(in, pre, preOrderIndex, 0, n - 1, n, nodeToIndex);
    return ans;
}

// Helper to verify the constructed tree (GFG checks Postorder)
void postorder(Node* root) {
    if (root == NULL) {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    int* in = new int[n];
    int* pre = new int[n];

    cout << "Enter inorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> in[i];
    }

    cout << "Enter preorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> pre[i];
    }

    Node* root1 = buildTreeLinear(in, pre, n);
    cout << "Postorder (Approach 1 - Linear Search): ";
    postorder(root1);
    cout << endl;

    Node* root2 = buildTree(in, pre, n);
    cout << "Postorder (Approach 2 - Map Optimized): ";
    postorder(root2);
    cout << endl;

    delete[] in;
    delete[] pre;

    return 0;
}

/*
EXPECTED OUTPUT (n = 6, in = 3 1 4 0 5 2, pre = 0 1 3 4 2 5):
Postorder (Approach 1 - Linear Search): 3 4 1 5 2 0 
Postorder (Approach 2 - Map Optimized): 3 4 1 5 2 0 
*/