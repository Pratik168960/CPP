/*
LECTURE 64 (PROBLEM 3): VERTICAL ORDER TRAVERSAL
(LeetCode 987 - Hard | Free — see note below!)

THE GOAL:
- Print nodes of a Binary Tree column by column from leftmost
  horizontal distance (hd) to rightmost hd, and top to bottom
  within each column (by level).

THE APPROACH (Number Line Mapping + Level Order BFS):
- Data structures:
  1. map<int, map<int, vector<int>>> nodes;
     (outer key: hd, inner key: lvl, value: node data at (hd, lvl))
  2. queue<pair<Node*, pair<int, int>>> q;
     (stores {node, {hd, lvl}})
- Steps:
  1. Push {root, {0, 0}} into queue 'q'.
  2. While (!q.empty()):
     - Pop front entry; extract frontNode, hd, and lvl.
     - Insert: nodes[hd][lvl].push_back(frontNode->data);
     - If left exists:  q.push({frontNode->left,  {hd - 1, lvl + 1}});
     - If right exists: q.push({frontNode->right, {hd + 1, lvl + 1}});
  3. Iterate through 'nodes' in sorted order of hd, then sorted lvl,
     and append all values to 'ans'.

NOTE FOR LEETCODE 987:
- Use map<int, map<int, multiset<int>>> (so nodes at the exact same
  (hd, lvl) are sorted ascending by value) and return vector<vector<int>>
  grouped by each 'hd' column.

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 8 -1 -1 7 -1 9 -1 -1

TREE STRUCTURE:
          1
        /   \
       2     3
      / \   / \
     4   5 6   7
            \   \
             8   9

- hd = -2: 4
- hd = -1: 2
- hd =  0: 1 5 6
- hd =  1: 3 8
- hd =  2: 7
- hd =  3: 9

COMPLEXITY:
- Time Complexity:  O(N log N) — map insertion takes O(log N) per node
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

vector<int> verticalOrder(Node* root) {
    // hd -> (lvl -> list of node values)
    map<int, map<int, vector<int>>> nodes;
    queue<pair<Node*, pair<int, int>>> q;
    vector<int> ans;

    if (root == NULL) {
        return ans;
    }

    q.push(make_pair(root, make_pair(0, 0)));

    while (!q.empty()) {
        pair<Node*, pair<int, int>> temp = q.front();
        q.pop();

        Node* frontNode = temp.first;
        int hd = temp.second.first;
        int lvl = temp.second.second;

        nodes[hd][lvl].push_back(frontNode->data);

        if (frontNode->left) {
            q.push(make_pair(frontNode->left, make_pair(hd - 1, lvl + 1)));
        }
        if (frontNode->right) {
            q.push(make_pair(frontNode->right, make_pair(hd + 1, lvl + 1)));
        }
    }

    for (auto i : nodes) {
        for (auto j : i.second) {
            for (auto k : j.second) {
                ans.push_back(k);
            }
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

    // Input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 8 -1 -1 7 -1 9 -1 -1
    root = buildTree(root);

    vector<int> ans = verticalOrder(root);

    cout << "Vertical Order Traversal: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above):
Vertical Order Traversal: 4 2 1 5 6 3 8 7 9 
*/