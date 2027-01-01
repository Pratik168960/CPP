/*
LECTURE 85 (HOMEWORK): ADJACENCY MATRIX IMPLEMENTATION

THE GOAL:
- Represent a graph of 'n' nodes (0 .. n-1) and 'm' edges using
  an n x n Adjacency Matrix (1 = edge present, 0 = no edge).
- Supports both undirected (direction = 0) and directed (direction = 1).

SAMPLE INPUT (Video Directed Matrix Example):
3
3
1
0 1
1 2
2 0

COMPLEXITY:
- Add Edge:       Time O(1)
- Print Matrix:   Time O(n^2)
- Space:          O(n^2)
*/

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "Enter the number of nodes" << endl;
    cin >> n;

    int m;
    cout << "Enter the number of edges" << endl;
    cin >> m;

    bool direction;
    cout << "Enter direction (0 = undirected, 1 = directed): ";
    cin >> direction;

    vector<vector<int>> adj(n, vector<int>(n, 0));

    cout << "Enter " << m << " edges (u v):" << endl;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
            if (direction == 0) {
                adj[v][u] = 1;
            }
        }
    }

    cout << "\nAdjacency Matrix:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << adj[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (n = 3, m = 3, directed = 1; 0->1, 1->2, 2->0):
Adjacency Matrix:
0 1 0 
0 0 1 
1 0 0 
*/