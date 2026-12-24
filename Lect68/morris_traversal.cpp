/*
LECTURE 68 (PART 1): MORRIS INORDER TRAVERSAL
(LeetCode 94 - Easy | O(1) Extra Space)

THE GOAL:
- Perform Inorder Traversal (LNR) of a Binary Tree in
  O(N) time and O(1) extra space (no recursion, no stack).

THE APPROACH (Temporary Threaded Link via Inorder Predecessor):
1. Initialize Node* current = root.
2. While (current != NULL):
   - If (current->left == NULL):
     * Print current->data.
     * Move right: current = current->right.
   - Else (left subtree exists):
     * Find inorder predecessor 'pred':
       - pred = current->left;
       - while (pred->right != NULL && pred->right != current)
           pred = pred->right;
     * If (pred->right == NULL):
       - Create temporary link: pred->right = current;
       - Move left: current = current->left;
     * Else (temporary link already exists -> left subtree is done):
       - Remove temporary link: pred->right = NULL;
       - Print current->data.
       - Move right: current = current->right;

NOTE FOR MORRIS PREORDER (LeetCode 144):
- Move the 'cout << current->data << " ";' statement from the
  'else' block (link removal) into the 'if (pred->right == NULL)'
  block (link creation), right before 'current = current->left;'.

SAMPLE INPUT (Video Example):
- 1 2 4 -1 7 -1 -1 5 -1 -1 3 -1 6 -1 -1

TREE STRUCTURE:
          1
        /   \
       2     3
      / \     \
     4   5     6
      \
       7

DRY RUN:
- current=1 -> pred=5, link 5->1, move left to 2
- current=2 -> pred=7, link 7->2, move left to 4
- current=4 -> no left, print 4, move right to 7
- current=7 -> no left, print 7, move right to 2 (via link)
- current=2 -> pred=7 (link==2), unlink 7->NULL, print 2, move right to 5
- current=5 -> no left, print 5, move right to 1 (via link)
- current=1 -> pred=5 (link==1), unlink 5->NULL, print 1, move right to 3
- current=3 -> no left, print 3, move right to 6
- current=6 -> no left, print 6, move right to NULL
- Output: 4 7 2 5 1 3 6

COMPLEXITY:
- Time Complexity:  O(N) — each edge/node is visited at most 3 times
- Space Complexity: O(1) — constant auxiliary space (tree restored intact)
*/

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

void morrisInorder(Node* root) {
    Node* current = root;

    while (current != NULL) {
        if (current->left == NULL) {
            cout << current->data << " ";
            current = current->right;
        } else {
            // Find the inorder predecessor of current
            Node* pred = current->left;
            while (pred->right != NULL && pred->right != current) {
                pred = pred->right;
            }

            if (pred->right == NULL) {
                // Temporary link creation
                pred->right = current;
                current = current->left;
            } else {
                // Temporary link removal
                pred->right = NULL;
                cout << current->data << " ";
                current = current->right;
            }
        }
    }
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

    // Input: 1 2 4 -1 7 -1 -1 5 -1 -1 3 -1 6 -1 -1
    root = buildTree(root);

    cout << "Morris Inorder Traversal: ";
    morrisInorder(root);
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
Morris Inorder Traversal: 4 7 2 5 1 3 6 
*/