/*
LECTURE 72 (APPROACH 1): MERGE 2 BINARY SEARCH TREES
(Inorder Arrays + Merge Sorted Arrays + Inorder to BST)
(CodeStudio / GFG - Medium | Steps 1+2 solve LC 1305)

THE GOAL:
- Given the roots of two BSTs (with m and n nodes), merge
  them into a single height-balanced BST.

THE APPROACH (3 Steps):
1. Store the sorted inorder traversal of both BSTs into
   vector<int> bst1 and vector<int> bst2.
2. Merge both sorted vectors into vector<int> mergeArray
   using two pointers (i, j) and write pointer k.
3. Convert 'mergeArray' into a balanced BST using
   inorderToBST(0, mergeArray.size() - 1, mergeArray)
   (reused from Lecture 71).

NOTE FOR LEETCODE 1305 (All Elements in Two Binary Search Trees):
- Simply perform Steps 1 & 2 and return 'mergeArray'!

SAMPLE INPUT:
- BST 1: 50 40 60 70 -1        -> inorder: 40 50 60 70
- BST 2: 55 45 65 35 47 -1     -> inorder: 35 45 47 55 65
- Merged Inorder: 35 40 45 47 50 55 60 65 70

BALANCED BST OUTPUT (Level Order):
        50
      /    \
    40      60
   /  \    /  \
  35  45  55  65
        \       \
        47      70

COMPLEXITY:
- Time Complexity:  O(m + n)
- Space Complexity: O(m + n) — auxiliary vectors bst1, bst2, mergeArray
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

// Step 1 Helper: Store BST inorder traversal (sorted)
void inorder(Node* root, vector<int> &in) {
    if (root == NULL) {
        return;
    }

    inorder(root->left, in);
    in.push_back(root->data);
    inorder(root->right, in);
}

// Step 2 Helper: Merge two sorted arrays
vector<int> mergeArrays(vector<int> &a, vector<int> &b) {
    vector<int> ans(a.size() + b.size());

    int i = 0, j = 0;
    int k = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j]) {
            ans[k++] = a[i];
            i++;
        } else {
            ans[k++] = b[j];
            j++;
        }
    }

    while (i < a.size()) {
        ans[k++] = a[i];
        i++;
    }

    while (j < b.size()) {
        ans[k++] = b[j];
        j++;
    }

    return ans;
}

// Step 3 Helper: Build balanced BST from sorted array (reused from Lecture 71)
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

Node* mergeBST(Node* root1, Node* root2) {
    // step 1: store inorder
    vector<int> bst1, bst2;
    inorder(root1, bst1);
    inorder(root2, bst2);

    // step 2: merge both sorted arrays
    vector<int> mergeArray = mergeArrays(bst1, bst2);

    // step 3: use merged inorder array to build balanced BST
    int s = 0, e = (int)mergeArray.size() - 1;
    return inorderToBST(s, e, mergeArray);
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

void printInorder(Node* root) {
    if (root == NULL) {
        return;
    }

    printInorder(root->left);
    cout << root->data << " ";
    printInorder(root->right);
}

int main() {
    Node* root1 = NULL;
    cout << "Enter data for BST 1 (-1 to stop): " << endl;
    takeInput(root1);

    Node* root2 = NULL;
    cout << "Enter data for BST 2 (-1 to stop): " << endl;
    takeInput(root2);

    Node* mergedRoot = mergeBST(root1, root2);

    cout << "\nMerged Balanced BST (Level Order):" << endl;
    levelOrderTraversal(mergedRoot);

    cout << "Inorder of merged BST: ";
    printInorder(mergedRoot);
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT:
BST 1: 50 40 60 70 -1
BST 2: 55 45 65 35 47 -1
Merged Balanced BST (Level Order):
50 
40 60 
35 45 55 65 
47 70 
Inorder of merged BST: 35 40 45 47 50 55 60 65 70 
*/