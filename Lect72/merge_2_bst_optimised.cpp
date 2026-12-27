/*
LECTURE 72 (APPROACH 2): MERGE 2 BINARY SEARCH TREES
(In-Place via Sorted Doubly Linked List - Space Optimized)
(Combines: BST->DLL [LC 426] + Merge DLL + DLL->BST [LC 109])

THE GOAL:
- Merge two BSTs (m and n nodes, heights h1 and h2) into a
  single balanced BST in O(m + n) time and O(h1 + h2) extra
  space — NO extra arrays or vectors!

THE APPROACH (3 In-Place Pointer-Rewiring Steps):
- Step 1: convertIntoSortedDLL(root, head) [Reverse Inorder R->N->L]
  * Convert right subtree into DLL -> 'head' points to its start.
  * Link root->right = head; if (head != NULL) head->left = root.
  * Update head = root.
  * Convert left subtree recursively into the front of the DLL.

- Step 2: mergeLinkedList(head1, head2)
  * Guard empty list cases (head1 == NULL / head2 == NULL).
  * Maintain 'head' and 'tail', attaching the smaller node via
    doubly links (tail->right = node; node->left = tail).
  * Append any remaining nodes from head1 or head2.

- Step 3: sortedLLToBST(head, n)  ['head' passed by reference]
  * Base Case: if (n <= 0 || head == NULL) return NULL.
  * Build LEFT subtree using first n/2 nodes.
    ('head' now automatically points to the middle node!)
  * root = head; root->left = left; head = head->right;
  * Build RIGHT subtree using remaining (n - n/2 - 1) nodes.
  * Return root.

HOMEWORK ANALYSIS (Time of sortedLLToBST):
- Each node in the merged DLL is visited & turned into a BST node
  exactly once while 'head' advances strictly forward:
  T(k) = 2T(k/2) + O(1) -> O(m + n) time, O(log(m + n)) stack.

SAMPLE INPUT:
- BST 1: 50 40 60 70 -1        -> DLL 1: 40 <-> 50 <-> 60 <-> 70
- BST 2: 55 45 65 35 47 -1     -> DLL 2: 35 <-> 45 <-> 47 <-> 55 <-> 65
- Merged DLL (n = 9): 35 <-> 40 <-> 45 <-> 47 <-> 50 <-> 55 <-> 60 <-> 65 <-> 70

BALANCED BST OUTPUT (Level Order):
        50
      /    \
    45      65
   /  \    /  \
  40  47  60  70
 /       /
35      55

COMPLEXITY:
- Time Complexity:  O(m + n)
- Space Complexity: O(h1 + h2) — recursion stacks only, zero arrays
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

// Step 1: Convert a BST into a sorted Doubly Linked List in-place
// (left acts as prev pointer, right acts as next pointer)
void convertIntoSortedDLL(Node* root, Node* &head) {
    // base case
    if (root == NULL) {
        return;
    }

    convertIntoSortedDLL(root->right, head);

    root->right = head;
    if (head != NULL) {
        head->left = root;
    }

    head = root;

    convertIntoSortedDLL(root->left, head);
}

// Step 2: Merge two sorted Doubly Linked Lists in-place
Node* mergeLinkedList(Node* head1, Node* head2) {
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }

    Node* head = NULL;
    Node* tail = NULL;

    while (head1 != NULL && head2 != NULL) {
        if (head1->data < head2->data) {
            if (head == NULL) {
                head = head1;
                tail = head1;
                head1 = head1->right;
            } else {
                tail->right = head1;
                head1->left = tail;
                tail = head1;
                head1 = head1->right;
            }
        } else {
            if (head == NULL) {
                head = head2;
                tail = head2;
                head2 = head2->right;
            } else {
                tail->right = head2;
                head2->left = tail;
                tail = head2;
                head2 = head2->right;
            }
        }
    }

    while (head1 != NULL) {
        tail->right = head1;
        head1->left = tail;
        tail = head1;
        head1 = head1->right;
    }

    while (head2 != NULL) {
        tail->right = head2;
        head2->left = tail;
        tail = head2;
        head2 = head2->right;
    }

    return head;
}

// Helper for Step 3: Count nodes in the sorted DLL
int countNodes(Node* head) {
    int cnt = 0;
    Node* temp = head;

    while (temp != NULL) {
        cnt++;
        temp = temp->right;
    }

    return cnt;
}

// Step 3: Convert sorted DLL into a balanced BST in-place
Node* sortedLLToBST(Node* &head, int n) {
    // base case
    if (n <= 0 || head == NULL) {
        return NULL;
    }

    Node* left = sortedLLToBST(head, n / 2);

    Node* root = head;
    root->left = left;

    head = head->right;

    root->right = sortedLLToBST(head, n - n / 2 - 1);
    return root;
}

Node* mergeBST(Node* root1, Node* root2) {
    // step 1: convert BSTs into sorted DLLs in-place
    Node* head1 = NULL;
    convertIntoSortedDLL(root1, head1);
    if (head1 != NULL) {
        head1->left = NULL;
    }

    Node* head2 = NULL;
    convertIntoSortedDLL(root2, head2);
    if (head2 != NULL) {
        head2->left = NULL;
    }

    // step 2: merge sorted linked lists
    Node* head = mergeLinkedList(head1, head2);

    // step 3: convert sorted DLL into balanced BST
    return sortedLLToBST(head, countNodes(head));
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
45 65 
40 47 60 70 
35 55 
Inorder of merged BST: 35 40 45 47 50 55 60 65 70 
*/