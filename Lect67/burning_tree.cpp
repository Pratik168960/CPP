/*
LECTURE 67: MINIMUM TIME TO BURN THE ENTIRE BINARY TREE
(GFG: Burning Tree - Hard | LeetCode 2385 - Medium)

THE GOAL:
- Given the root of a Binary Tree and a 'target' node value,
  find the minimum time (in seconds) required to burn the
  entire tree. Fire spreads in 1 second from any burning node
  to its left child, right child, and parent.

THE APPROACH (3 Steps):
- Step 1 & 2 (createParentMapping):
  1. Run Level Order Traversal (BFS) starting from 'root'.
  2. Store nodeToParent[child] = parent (with nodeToParent[root] = NULL).
  3. Simultaneously locate and return the target node pointer 'res'.

- Step 3 (burnTree - BFS from targetNode):
  1. Initialize map<Node*, bool> visited, queue<Node*> q, and int ans = 0.
  2. Push 'targetNode' into 'q' and mark visited[targetNode] = true.
  3. While (!q.empty()):
     - bool flag = 0;  // tracks if any new neighbor burns this second
     - int size = q.size();
     - Process all 'size' nodes in the current second:
       * Check front->left, front->right, and nodeToParent[front].
       * If non-NULL and not visited: set flag = 1, push to 'q', mark visited.
     - If (flag == 1) -> ans++.
  4. Return ans.

NOTE FOR LEETCODE 2385 (Amount of Time for Binary Tree to Be Infected):
- Rename Node -> TreeNode, data -> val, target -> start, minTime -> amountOfTime.
- Replace map with unordered_map for O(N) average time.

SAMPLE INPUT (Video Main Example):
- Tree:   1 2 4 -1 -1 5 7 -1 -1 8 -1 -1 3 -1 6 -1 9 -1 10 -1 -1
- Target: 8

TREE STRUCTURE:
           1
         /   \
        2     3
       / \     \
      4   5     6
         / \     \
        7   8     9
                   \
                   10

DRY RUN (target = 8):
- t = 0: [8]
- t = 1: [5]       (parent of 8)
- t = 2: [7, 2]    (left & parent of 5)
- t = 3: [4, 1]    (left & parent of 2)
- t = 4: [3]       (right of 1)
- t = 5: [6]       (right of 3)
- t = 6: [9]       (right of 6)
- t = 7: [10]      (right of 9) -> all burned!
- Output: 7

COMPLEXITY:
- Time Complexity:  O(N log N) with std::map (O(N) average with unordered_map)
- Space Complexity: O(N) — nodeToParent map + visited map + queue
*/

#include <iostream>
#include <map>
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

// Step 1 & Step 2: create node-to-parent mapping and return target node
Node* createParentMapping(Node* root, int target, map<Node*, Node*> &nodeToParent) {
    Node* res = NULL;

    queue<Node*> q;
    q.push(root);
    nodeToParent[root] = NULL;

    while (!q.empty()) {
        Node* front = q.front();
        q.pop();

        if (front->data == target) {
            res = front;
        }

        if (front->left) {
            nodeToParent[front->left] = front;
            q.push(front->left);
        }

        if (front->right) {
            nodeToParent[front->right] = front;
            q.push(front->right);
        }
    }

    return res;
}

// Step 3: burn the tree level-by-level (left, right, parent) using BFS
int burnTree(Node* root, map<Node*, Node*> &nodeToParent) {
    map<Node*, bool> visited;
    queue<Node*> q;

    q.push(root);
    visited[root] = true;

    int ans = 0;

    while (!q.empty()) {
        bool flag = 0;
        int size = q.size();

        for (int i = 0; i < size; i++) {
            // process neighbouring nodes
            Node* front = q.front();
            q.pop();

            if (front->left && !visited[front->left]) {
                flag = 1;
                q.push(front->left);
                visited[front->left] = 1;
            }

            if (front->right && !visited[front->right]) {
                flag = 1;
                q.push(front->right);
                visited[front->right] = 1;
            }

            if (nodeToParent[front] && !visited[nodeToParent[front]]) {
                flag = 1;
                q.push(nodeToParent[front]);
                visited[nodeToParent[front]] = 1;
            }
        }

        if (flag == 1) {
            ans++;
        }
    }

    return ans;
}

int minTime(Node* root, int target) {
    if (root == NULL) {
        return 0;
    }

    // algo:
    // step 1: create nodeToParent mapping
    // step 2: find target node
    // step 3: burn the tree in min time
    map<Node*, Node*> nodeToParent;
    Node* targetNode = createParentMapping(root, target, nodeToParent);

    if (targetNode == NULL) {
        return 0;
    }

    int ans = burnTree(targetNode, nodeToParent);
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

    // Input: 1 2 4 -1 -1 5 7 -1 -1 8 -1 -1 3 -1 6 -1 9 -1 10 -1 -1
    root = buildTree(root);

    int target;
    cout << "Enter target node: ";
    cin >> target;

    cout << "Minimum time to burn the tree: " << minTime(root, target) << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for tree above with target = 8):
Minimum time to burn the tree: 7
*/