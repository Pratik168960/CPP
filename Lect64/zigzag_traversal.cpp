/*
LECTURE 64 (PROBLEM 1): ZIGZAG TREE TRAVERSAL
(LeetCode 103 - Medium | Free)

THE GOAL:
- Traverse a Binary Tree level by level in alternating directions:
  * Level 0: Left -> Right
  * Level 1: Right -> Left
  * Level 2: Left -> Right (and so on)

THE APPROACH (Queue + Direction Flag):
1. If root == NULL -> return empty result.
2. Push 'root' into queue<Node*> q and set bool leftToRight = true.
3. While (!q.empty()):
   - int size = q.size();
   - Create vector<int> ans(size).
   - For i = 0 to size - 1:
     * Pop frontNode from q.
     * int index = leftToRight ? i : size - i - 1;
     * ans[index] = frontNode->data;
     * Push frontNode->left and frontNode->right if non-NULL.
   - Toggle direction: leftToRight = !leftToRight;
   - Append 'ans' elements to 'result'.
   (For LeetCode 103: declare vector<vector<int>> result and simply
    do result.push_back(ans);)

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1

TREE STRUCTURE:
        1
      /   \
     2     3
    / \   / \
   4   5 6   7

- Level 0 (L->R): 1
- Level 1 (R->L): 3 2
- Level 2 (L->R): 4 5 6 7

COMPLEXITY:
- Time Complexity:  O(N) — every node is visited once
- Space Complexity: O(N) — queue and result storage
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

vector<int> zigZagTraversal(Node* root) {
    vector<int> result;
    if (root == NULL) {
        return result;
    }

    queue<Node*> q;
    q.push(root);

    bool leftToRight = true;

    while (!q.empty()) {
        int size = q.size();
        vector<int> ans(size);

        // Process current level
        for (int i = 0; i < size; i++) {
            Node* frontNode = q.front();
            q.pop();

            // Normal insert or reverse insert based on flag
            int index = leftToRight ? i : size - i - 1;
            ans[index] = frontNode->data;

            if (frontNode->left) {
                q.push(frontNode->left);
            }
            if (frontNode->right) {
                q.push(frontNode->right);
            }
        }

        // Change direction for next level
        leftToRight = !leftToRight;

        for (auto i : ans) {
            result.push_back(i);
        }
    }

    return result;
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

    // Input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1
    root = buildTree(root);

    vector<int> ans = zigZagTraversal(root);

    cout << "ZigZag Traversal: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1):
ZigZag Traversal: 1 3 2 4 5 6 7 
*/