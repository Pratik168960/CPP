/*
LECTURE 69 (PART 1): BINARY SEARCH TREE (BST)
(Insertion, Traversals, Min/Max & Deletion)
(LeetCode 701 - Medium | LeetCode 450 - Medium)

THE GOAL:
- Build a Binary Search Tree using standard cin/cout (-1 to stop).
- Perform Level Order, Inorder (always sorted!), Preorder, Postorder.
- Find Minimum and Maximum values in the BST.
- Delete any node handling 0-child, 1-child, and 2-children cases.

THE APPROACH:
- BST Rule: For every node:
    left subtree data < node->data < right subtree data
- insertIntoBST(root, d):
  1. If root == NULL -> return new Node(d).
  2. If d > root->data -> root->right = insertIntoBST(root->right, d).
  3. Else              -> root->left  = insertIntoBST(root->left, d).
  4. Return root.
- deleteFromBST(root, val):
  1. Base case: if root == NULL -> return root.
  2. Match (root->data == val):
     * 0 child:      delete root; return NULL.
     * 1 child (L):  save root->left, delete root, return temp.
     * 1 child (R):  save root->right, delete root, return temp.
     * 2 children:   copy mini = minVal(root->right)->data into root->data,
                     then root->right = deleteFromBST(root->right, mini).
  3. Else if root->data > val -> recurse left.
  4. Else                     -> recurse right.

SAMPLE INPUT 1 (Insertion & Traversals - Video Example):
- 10 8 21 7 27 5 4 3 -1
  Inorder:   3 4 5 7 8 10 21 27 (sorted)
  Preorder:  10 8 7 5 4 3 21 27
  Postorder: 3 4 5 7 8 27 21 10
  Min: 3 | Max: 27

SAMPLE INPUT 2 (Deletion - Video Example):
- BST: 50 20 70 10 30 90 110 -1
        50
       /  \
     20    70
    /  \     \
  10   30    90
               \
               110
- Delete 50 (2 children) -> root becomes 70, 70 replaced by right child 90:
  Level Order: 70 / 20 90 / 10 30 110
  Inorder:     10 20 30 70 90 110
- (Also try leaf '30' and single-child '90' to test all 3 cases.)

COMPLEXITY:
- Time Complexity:  Average O(log N) / O(H) | Worst Case (skewed) O(N)
- Space Complexity: O(H) for recursive ops  | O(1) for minVal / maxVal
*/

#include <iostream>
#include <queue>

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

void preorder(Node* root) {
    if (root == NULL) {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == NULL) {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

Node* insertIntoBST(Node* root, int d) {
    // base case
    if (root == NULL) {
        root = new Node(d);
        return root;
    }

    if (d > root->data) {
        // right part insert
        root->right = insertIntoBST(root->right, d);
    } else {
        // left part insert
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

Node* minVal(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    Node* temp = root;
    while (temp->left != NULL) {
        temp = temp->left;
    }
    return temp;
}

Node* maxVal(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    Node* temp = root;
    while (temp->right != NULL) {
        temp = temp->right;
    }
    return temp;
}

Node* deleteNode(Node* root, int key) {
        if (!root){
            return NULL;
        }

        if (root->data == key) {

            if (root->left && root->right) {

                int mini = minVal(root->right)->data;
                
                root->data = mini;
                root->right = deleteNode(root->right, mini);
                return root;
            
            }

            if (root->left){
                return root->left;  
            } 

            if (root->right) {
                return root->right;
            }


            return NULL;
        }

        if (root->data > key) {

            root->left = deleteNode(root->left, key);
        } else {
        
        
            root->right = deleteNode(root->right, key);
        }


        return root;
    }

int main() {
    Node* root = NULL;

    // Sample Input: 50 20 70 10 30 90 110 -1
    cout << "Enter data to create BST (-1 to stop): " << endl;
    takeInput(root);

    cout << "\nPrinting the BST (Level Order):" << endl;
    levelOrderTraversal(root);

    cout << "\nPrinting Inorder:   ";
    inorder(root);
    cout << "\nPrinting Preorder:  ";
    preorder(root);
    cout << "\nPrinting Postorder: ";
    postorder(root);
    cout << endl;

    Node* minNode = minVal(root);
    Node* maxNode = maxVal(root);
    if (minNode != NULL) {
        cout << "Min value is: " << minNode->data << endl;
    }
    if (maxNode != NULL) {
        cout << "Max value is: " << maxNode->data << endl;
    }

    // Deletion
    int val;
    cout << "\nEnter value to delete from BST: ";
    cin >> val;
    root = deleteNode(root, val);

    cout << "\nAfter deleting " << val << " (Level Order):" << endl;
    levelOrderTraversal(root);

    cout << "Inorder after deletion: ";
    inorder(root);
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: 50 20 70 10 30 90 110 -1, delete 50):
Printing the BST (Level Order):
50 
20 70 
10 30 90 
110 

Printing Inorder:   10 20 30 50 70 90 110 
Printing Preorder:  50 20 10 30 70 90 110 
Printing Postorder: 10 30 20 110 90 70 50 
Min value is: 10
Max value is: 110

After deleting 50 (Level Order):
70 
20 90 
10 30 110 
Inorder after deletion: 10 20 30 70 90 110 
*/