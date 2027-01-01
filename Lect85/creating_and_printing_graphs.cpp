/*
LECTURE 85 (PART 2): CREATING AND PRINTING (ADJ LIST)
(CodeStudio: Creating and Printing | GFG: Print adjacency list)

THE GOAL:
- Given an undirected graph with 'n' nodes (0 .. n-1) and 'm'
  edges, build and return its adjacency list where each row 'i'
  starts with 'i' itself followed by all of its neighbors.

THE APPROACH:
1. Create temporary neighbor buckets: vector<vector<int>> ans(n);
   (Note: Video used GCC VLA 'vector<int> ans[n];'; vector<vector<int>>
    is standard portable C++ with identical behavior.)
2. For each edge (u, v) in edges[0..m-1]:
     ans[u].push_back(v);
     ans[v].push_back(u);
3. Build final result vector<vector<int>> adj(n):
   For i = 0 .. n-1:
     * adj[i].push_back(i);  (node itself first)
     * Push every neighbor ans[i][j] into adj[i].
4. Return adj.

SAMPLE INPUT (Video Example):
3 3
0 1
1 2
2 0

COMPLEXITY (Homework from Video):
- Time Complexity:  O(n + m)
- Space Complexity: O(n + m) (for 'ans' and 'adj')
*/

#include <iostream>
#include <vector>

using namespace std;

vector<vector<int>> printAdjacency(int n, int m, vector<vector<int>> &edges) {
    vector<vector<int>> ans(n);

    // ans vector will store all adjacent nodes corresponding on indexes
    for (int i = 0; i < m; i++) {
        int u = edges[i][0];
        int v = edges[i][1];

        ans[u].push_back(v);
        ans[v].push_back(u);
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) {
        adj[i].push_back(i);

        // entering neighbours
        for (int j = 0; j < (int)ans[i].size(); j++) {
            adj[i].push_back(ans[i][j]);
        }
    }

    return adj;
}

int main() {
    int n, m;
    cout << "Enter the number of nodes and edges: ";
    cin >> n >> m;

    vector<vector<int>> edges(m, vector<int>(2));
    cout << "Enter " << m << " edges (u v):" << endl;
    for (int i = 0; i < m; i++) {
        cin >> edges[i][0] >> edges[i][1];
    }

    vector<vector<int>> adj = printAdjacency(n, m, edges);

    cout << "\nAdjacency List:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < (int)adj[i].size(); j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (n = 3, m = 3; edges: 0 1, 1 2, 2 0):
Adjacency List:
0 1 2 
1 0 2 
2 1 0 
*/