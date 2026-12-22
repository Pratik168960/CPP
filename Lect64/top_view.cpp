/*
LECTURE 64 (PROBLEM 4): TOP VIEW OF BINARY TREE
(Not standalone on LeetCode | Free on GFG / CodeStudio)

THE GOAL:
- Return the nodes visible when looking at a Binary Tree
  from directly above, ordered from leftmost hd(horizontal distance) to rightmost hd.

THE APPROACH (Level Order BFS + 1-to-1 hd Mapping):
1. If root == NULL -> return empty vector.
2. Create map<int, int> topNode (hd -> node data) and
   queue<pair<Node*, int>> q ({node, hd}).
3. Push {root, 0} into 'q'.
4. While (!q.empty()):
   - Pop temp = q.front(); extract frontNode and hd.
   - Only record the FIRST node seen at each 'hd' (topmost node):
     if (topNode.find(hd) == topNode.end())
         topNode[hd] = frontNode->data;
   - If left exists:  q.push({frontNode->left,  hd - 1});
   - If right exists: q.push({frontNode->right, hd + 1});
5. Collect values from 'topNode' (map keeps 'hd' sorted ascending).

SAMPLE INPUT:
- 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1

TREE STRUCTURE:
          1 (0)
        /       \
     2(-1)      3(+1)
     /   \      /   \
  4(-2) 5(0)  6(0) 7(+2)

- 5 and 6 sit under 1 at hd = 0, so 1 hides them -> 4 2 1 3 7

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

vector<int> topView(Node* root) {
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

        // If one value is already present for 'hd', do nothing
        if (topNode.find(hd) == topNode.end()) {
            topNode[hd] = frontNode->data;
        }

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

    vector<int> ans = topView(root);

    cout << "Top View: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (for input: 1 2 4 -1 -1 5 -1 -1 3 6 -1 -1 7 -1 -1):
Top View: 4 2 1 3 7 
*/