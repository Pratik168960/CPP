/*
LECTURE 62: BINARY TREE REPRESENTATION & TRAVERSALS

THE GOAL:
- Create a Binary Tree using standard cin/cout (using -1 as NULL)
  and traverse it with:
  1. Level Order Traversal (using queue + NULL separator)
  2. Inorder Traversal (LNR)
  3. Preorder Traversal (NLR)
  4. Postorder Traversal (LRN)
  5. Build Tree from Level Order Input

SAMPLE INPUTS (from video):
- buildTree():
    1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
- buildFromLevelOrder():
    1 3 5 7 11 17 -1 -1 -1 -1 -1 -1 -1

TREE STRUCTURE:
          1
        /   \
       3     5
      / \   /
     7  11 17

COMPLEXITY:
- Time Complexity:  O(N) for build & all traversals
- Space Complexity: O(H) for DFS traversals / buildTree, O(W) for queue-based level order
*/

#include <iostream>
#include <queue>

using namespace std;

class node {
public:
    int data;
    node* left;
    node* right;

    node(int d) {
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};

node* buildTree(node* root) {
    cout << "Enter the data: " << endl;
    int data;
    cin >> data;

    if (data == -1) {
        return NULL;
    }

    root = new node(data);

    cout << "Enter data for inserting in left of " << data << endl;
    root->left = buildTree(root->left);

    cout << "Enter data for inserting in right of " << data << endl;
    root->right = buildTree(root->right);

    return root;
}

void levelOrderTraversal(node* root) {
    if (root == NULL) {
        return;
    }

    queue<node*> q;
    q.push(root);
    q.push(NULL);

    while (!q.empty()) {
        node* temp = q.front();
        q.pop();

        if (temp == NULL) {
            // previous level is completely traversed
            cout << endl;
            if (!q.empty()) {
                // queue still has some child nodes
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

void inorder(node* root) {
    // base case
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(node* root) {
    // base case
    if (root == NULL) {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(node* root) {
    // base case
    if (root == NULL) {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void buildFromLevelOrder(node* &root) {
    queue<node*> q;

    cout << "Enter data for root" << endl;
    int data;
    cin >> data;

    if (data == -1) {
        root = NULL;
        return;
    }

    root = new node(data);
    q.push(root);

    while (!q.empty()) {
        node* temp = q.front();
        q.pop();

        cout << "Enter left node for: " << temp->data << endl;
        int leftData;
        cin >> leftData;

        if (leftData != -1) {
            temp->left = new node(leftData);
            q.push(temp->left);
        }

        cout << "Enter right node for: " << temp->data << endl;
        int rightData;
        cin >> rightData;

        if (rightData != -1) {
            temp->right = new node(rightData);
            q.push(temp->right);
        }
    }
}

int main() {
    node* root = NULL;

    // 1. Building tree recursively
    // Input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1
    root = buildTree(root);

    cout << "Printing the level order traversal output" << endl;
    levelOrderTraversal(root);

    cout << "inorder traversal is:  ";
    inorder(root);

    cout << endl << "preorder traversal is:  ";
    preorder(root);

    cout << endl << "postorder traversal is:  ";
    postorder(root);
    cout << endl;

    /*
    // 2. Building tree from level order (uncomment to test)
    // Input: 1 3 5 7 11 17 -1 -1 -1 -1 -1 -1 -1
    node* root2 = NULL;
    buildFromLevelOrder(root2);
    levelOrderTraversal(root2);
    */

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1):
Printing the level order traversal output
1 
3 5 
7 11 17 
inorder traversal is:  7 3 11 1 17 5 
preorder traversal is:  1 3 7 11 5 17 
postorder traversal is:  7 11 3 17 5 1 
*/