/*
LECTURE 64 (HOMEWORK): DIAGONAL TRAVERSAL OF BINARY TREE
(Not standalone on LeetCode | Free on GeeksforGeeks)

THE GOAL:
- Print all nodes of a Binary Tree diagonal by diagonal
  (moving top-left to bottom-right along each diagonal).
- Implement BOTH approaches:
  1. Approach 1: Preorder + std::map (from video hint) -> O(N log N) Time
  2. Approach 2: Queue (right-chain traversal, optimal) -> O(N) Time

THE APPROACH:
- Diagonal Distance Rule:
  * Moving RIGHT keeps the diagonal distance 'd' UNCHANGED.
  * Moving LEFT increments the diagonal distance to 'd + 1'.

- Approach 1 (Preorder + Map):
  1. Traverse using Preorder (Node -> Left -> Right) so right-chains
     keep their exact top-to-bottom order inside each diagonal.
  2. Push root->data into mp[d].
  3. Recurse left with (d + 1) and right with (d).
  4. Flatten 'mp' from d = 0 upward into 'ans'.

- Approach 2 (Optimal Queue - Exact GFG Order):
  1. If root == NULL -> return empty vector.
  2. Push 'root' into queue<Node*> q.
  3. While (!q.empty()):
     - Pop temp = q.front().
     - Walk the entire right chain (while temp != NULL):
       * If temp->left exists -> push temp->left into 'q' (next diagonal).
       * Store temp->data in 'ans'.
       * Move temp = temp->right.

SAMPLE INPUT:
- 8 3 1 -1 -1 6 4 -1 -1 7 -1 -1 10 -1 14 13 -1 -1 -1

TREE STRUCTURE:
          8
        /   \
       3    10
      / \     \
     1   6    14
        / \   /
       4   7 13

- Diagonal 0: 8 10 14
- Diagonal 1: 3 6 7 13
- Diagonal 2: 1 4

COMPLEXITY:
- Approach 1 (Map + Preorder): Time O(N log N) | Space O(N)
- Approach 2 (Queue):          Time O(N)       | Space O(N)
*/

#include <iostream>
#include <map>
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

// ========================================================
// APPROACH 1: PREORDER + MAP (Time: O(N log N), Space: O(N))
// ========================================================
void solveDiagonalMap(Node* root, int d, map<int, vector<int>> &mp) {
    // base case
    if (root == NULL) {
        return;
    }

    mp[d].push_back(root->data);

    // left child belongs to the next diagonal
    solveDiagonalMap(root->left, d + 1, mp);

    // right child stays on the same diagonal
    solveDiagonalMap(root->right, d, mp);
}

vector<int> diagonalMap(Node* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }

    map<int, vector<int>> mp;
    solveDiagonalMap(root, 0, mp);

    for (auto i : mp) {
        for (auto j : i.second) {
            ans.push_back(j);
        }
    }

    return ans;
}

// ========================================================
// APPROACH 2: OPTIMAL QUEUE (Time: O(N), Space: O(N))
// ========================================================
vector<int> diagonalQueue(Node* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        // Traverse the entire right chain for the current diagonal
        while (temp != NULL) {
            // Left child starts/belongs to the next diagonal
            if (temp->left) {
                q.push(temp->left);
            }

            ans.push_back(temp->data);
            temp = temp->right;
        }
    }

    return ans;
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

    // Input: 8 3 1 -1 -1 6 4 -1 -1 7 -1 -1 10 -1 14 13 -1 -1 -1
    root = buildTree(root);

    vector<int> ans1 = diagonalMap(root);
    cout << "Diagonal Traversal (Map):   ";
    for (int i = 0; i < ans1.size(); i++) {
        cout << ans1[i] << " ";
    }
    cout << endl;

    vector<int> ans2 = diagonalQueue(root);
    cout << "Diagonal Traversal (Queue): ";
    for (int i = 0; i < ans2.size(); i++) {
        cout << ans2[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
Diagonal Traversal (Map):   8 10 14 3 6 7 13 1 4 
Diagonal Traversal (Queue): 8 10 14 3 6 7 13 1 4 
*/