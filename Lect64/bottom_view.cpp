/*
LECTURE 64 (PROBLEM 5): BOTTOM VIEW OF BINARY TREE
(Not standalone on LeetCode | Free on GFG / CodeStudio)

THE GOAL:
- Return the nodes visible when looking at a Binary Tree
  from directly below, ordered from leftmost hd to rightmost hd.
  (If multiple nodes share the same bottom hd & level, the
   later/rightmost node in level order wins.)

THE APPROACH (Identical to Top View, WITHOUT the find check):
- Same BFS queue<pair<Node*, int>> and map<int, int> topNode.
- Always overwrite: topNode[hd] = frontNode->data;
  so the deepest (and rightmost on ties) node stays in the map.

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1

TREE STRUCTURE:
          1 (0)
        /       \
     2(-1)      3(+1)
     /   \      /   \
  4(-2) 5(0)  6(0) 7(+2)

- At hd = 0: 1 -> overwritten by 5 -> overwritten by 6 -> Bottom View: 4 2 6 3 7

COMPLEXITY:
- Time Complexity:  O(N log W) ~ O(N log N) worst case (due to ordered std::map)
- Space Complexity: O(N) — map + queue storage
*/

#include <iostream>
#include <map>
#include <queue>
#include <utility>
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

vector<int> bottomView(Node* root) {
    vector<int> ans;
    if (root == NULL) {
        return ans;
    }

    map<int, int> topNode;
    queue<pair<Node*, int>> q;

    q.push(make_pair(root, 0));

    while (!q.empty()) {
        pair<Node*, int> temp = q.front();
        q.pop();

        Node* frontNode = temp.first;
        int hd = temp.second;

        // Always overwrite so the bottommost node remains
        topNode[hd] = frontNode->data;

        if (frontNode->left) {
            q.push(make_pair(frontNode->left, hd - 1));
        }
        if (frontNode->right) {
            q.push(make_pair(frontNode->right, hd + 1));
        }
    }

    for (auto i : topNode) {
        ans.push_back(i.second);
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

    // Input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1
    root = buildTree(root);

    vector<int> ans = bottomView(root);

    cout << "Bottom View: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1):
Bottom View: 4 2 6 3 7 
*/