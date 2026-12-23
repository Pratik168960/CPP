/*
LECTURE 66 (PROBLEM 2): CONSTRUCT BINARY TREE FROM
INORDER & POSTORDER TRAVERSAL
(LeetCode 106 - Medium)

THE GOAL:
- Given Inorder (LNR) and Postorder (LRN) traversals of a
  Binary Tree of size N, construct the tree and verify it
  by printing its Preorder (NLR) traversal.

THE APPROACH (3 Key Changes from Preorder Version):
1. Start from the END of postorder: postOrderIndex = n - 1.
2. Decrement index (element = post[index--]) and check base case:
       if (index < 0 || inorderStart > inorderEnd) return NULL;
3. Crucial Order: build RIGHT subtree FIRST, then LEFT subtree!
   Why? Reading Postorder (L R N) from right to left yields (N -> R -> L),
   so the element immediately before root belongs to the RIGHT subtree.

NOTE:
- Map-based lookup assumes unique node values (guaranteed on LeetCode 106).
- For LeetCode 106: rename Node -> TreeNode, data -> val.

SAMPLE INPUT (Video Example):
- n = 8
- inorder:   4 8 2 5 1 6 3 7
- postorder: 8 4 5 2 6 7 3 1

TREE STRUCTURE:
        1
      /   \
     2     3
    / \   / \
   4   5 6   7
    \
     8

- Preorder output: 1 2 4 8 5 3 6 7

COMPLEXITY (includes Homework Space Analysis):
- Time Complexity:  O(N log N) — due to std::map (O(N) average with unordered_map)
- Space Complexity: O(N)       — map + O(H) recursion stack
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

void createMapping(int in[], map<int, int> &nodeToIndex, int n) {
    for (int i = 0; i < n; i++) {
        nodeToIndex[in[i]] = i;
    }
}

Node* solve(int in[], int post[], int &index, int inorderStart, int inorderEnd, int n, map<int, int> &nodeToIndex) {
    // base case
    if (index < 0 || inorderStart > inorderEnd) {
        return NULL;
    }

    // create a root node for element
    int element = post[index--];
    Node* root = new Node(element);

    // find element's index in inorder using map
    int position = nodeToIndex[element];

    // recursive calls [IMPORTANT: in Postorder + Inorder, build RIGHT subtree first!]
    root->right = solve(in, post, index, position + 1, inorderEnd, n, nodeToIndex);
    root->left = solve(in, post, index, inorderStart, position - 1, n, nodeToIndex);

    return root;
}

Node* buildTree(int in[], int post[], int n) {
    int postOrderIndex = n - 1;
    map<int, int> nodeToIndex;

    // create node to index mapping
    createMapping(in, nodeToIndex, n);

    Node* ans = solve(in, post, postOrderIndex, 0, n - 1, n, nodeToIndex);
    return ans;
}

// Helper to verify the constructed tree (GFG checks Preorder)
void preorder(Node* root) {
    if (root == NULL) {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    int* in = new int[n];
    int* post = new int[n];

    cout << "Enter inorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> in[i];
    }

    cout << "Enter postorder traversal: ";
    for (int i = 0; i < n; i++) {
        cin >> post[i];
    }

    Node* root = buildTree(in, post, n);
    cout << "Preorder traversal of constructed tree: ";
    preorder(root);
    cout << endl;

    delete[] in;
    delete[] post;

    return 0;
}

/*
EXPECTED OUTPUT (n = 8, in = 4 8 2 5 1 6 3 7, post = 8 4 5 2 6 7 3 1):
Preorder traversal of constructed tree: 1 2 4 8 5 3 6 7 
*/