/*
LECTURE 87: DFS TRAVERSAL IN A GRAPH
(CodeStudio: DFS Traversal | Undirected + Disconnected)

THE GOAL:
- Given an undirected graph with 'V' nodes (numbered 0 to V - 1)
  and 'E' edges, find its Depth-First Search (DFS) traversal.
- If the graph has disconnected parts (multiple separate groups),
  return each connected component as its own vector inside 'ans'.

--------------------------------------------------------
WHAT IS DFS? (Simple Idea)
--------------------------------------------------------
- DFS stands for Depth-First Search ("go deep first").
- Pick a starting node, go to its first unvisited neighbor,
  then go to THAT neighbor's first unvisited neighbor, and keep
  going as deep as you can until you hit a dead end.
- When you hit a dead end, recursion automatically takes you
  back (backtracks) to try any remaining unvisited neighbors.
- We use:
  1. Recursion (call stack) -> automatically handles going deep & backtracking.
  2. A 'visited' map        -> stops us from visiting the same node twice
                               (prevents infinite loops when cycles exist).

BFS vs DFS (Quick Reminder):
- BFS: visits level by level using a Queue.
- DFS: goes deep down one branch first using Recursion.

--------------------------------------------------------
STEP-BY-STEP APPROACH:
--------------------------------------------------------
Step 1: Build the Adjacency List (inside depthFirstSearch)
  - Read every edge (u, v) from the 'edges' list.
  - Because the graph is undirected, add 'v' to u's neighbor list
    AND add 'u' to v's neighbor list.

Step 2: Loop Through Every Node (Handles Disconnected Graphs)
  - Loop i = 0 to V - 1:
      If node 'i' is NOT visited yet:
        a. Create a new empty vector 'component' for this group of nodes.
        b. Call dfs(i, visited, adj, component) to visit every node
           connected to 'i'.
        c. Save 'component' into 'ans'.

Step 3: Recursive dfs() Function
  1. Save the current node into 'component'.
  2. Mark the current node as visited (visited[node] = true).
  3. Check every neighbor of 'node' in adj[node]:
       If the neighbor is NOT visited yet:
         Call dfs() on that neighbor right away (go deeper!).

--------------------------------------------------------
SAMPLE INPUT 1 (Video Example - Connected Graph):
--------------------------------------------------------
Nodes (V): 5  (labeled 0, 1, 2, 3, 4)
Edges (E): 5
Edge list:
0 2
2 1
2 4
1 3
3 4

GRAPH DRAWING:
    0 --- 2 --- 1
           \    |
            \   |
             4--3

ADJACENCY LIST (order of insertion):
0 -> [2]
1 -> [2, 3]
2 -> [0, 1, 4]
3 -> [1, 4]
4 -> [2, 3]

DRY RUN TRACE (Starting loop at i = 0):
- i = 0 is unvisited -> create empty 'component', call dfs(0)
  1. dfs(0): component = [0], visited[0] = true
       neighbor 2 is unvisited -> call dfs(2)
  2. dfs(2): component = [0, 2], visited[2] = true
       neighbor 0 is already visited -> skip
       neighbor 1 is unvisited -> call dfs(1)
  3. dfs(1): component = [0, 2, 1], visited[1] = true
       neighbor 2 is already visited -> skip
       neighbor 3 is unvisited -> call dfs(3)
  4. dfs(3): component = [0, 2, 1, 3], visited[3] = true
       neighbor 1 is already visited -> skip
       neighbor 4 is unvisited -> call dfs(4)
  5. dfs(4): component = [0, 2, 1, 3, 4], visited[4] = true
       neighbor 2 is already visited -> skip
       neighbor 3 is already visited -> skip
       no more neighbors -> return to dfs(3)
  6. dfs(3) finishes -> return to dfs(1)
  7. dfs(1) finishes -> return to dfs(2)
  8. Back in dfs(2): next neighbor is 4 (already visited!) -> skip
     dfs(2) finishes -> return to dfs(0)
  9. dfs(0) finishes -> save component [0, 2, 1, 3, 4] into 'ans'.
- i = 1, 2, 3, 4 are all already visited -> skip them.
- Final Output: Component 1: 0 2 1 3 4

SAMPLE INPUT 2 (Disconnected Graph):
Nodes (V): 5, Edges (E): 3
0 1
1 2
3 4
Output:
Component 1: 0 1 2
Component 2: 3 4

--------------------------------------------------------
TIME & SPACE COMPLEXITY (V = vertices/nodes, E = edges):
--------------------------------------------------------
- Time Complexity:  O(V + E)
    Every node is visited once, and every edge is checked at most twice
    (once from each end in an undirected graph).
- Space Complexity: O(V + E)
    Space is used for the adjacency list O(V + E), visited map O(V),
    recursion call stack O(V) in the worst case, and answer vector O(V).
(Note: If a judge asks for neighbors in sorted order, replace list<int>
 with set<int> and .push_back() with .insert(), just like Lecture 86.)
*/

#include <iostream>
#include <list>
#include <unordered_map>
#include <vector>

using namespace std;

// Recursive DFS function that explores one connected component completely.
// We pass 'visited', 'adj', and 'component' by reference (&) so that
// all recursive calls share and update the SAME containers without copying.
void dfs(int node,
         unordered_map<int, bool> &visited,
         unordered_map<int, list<int>> &adj,
         vector<int> &component) {
    // Step 1: Add the current node to the current component's answer list
    component.push_back(node);

    // Step 2: Mark the current node as visited right away
    // This stops other nodes from calling dfs() on this node again
    visited[node] = true;

    // Step 3: Go through every neighbor connected to the current node
    for (auto neighbour : adj[node]) {
        // Only move to this neighbor if we have not visited it yet
        if (!visited[neighbour]) {
            // Recursive call: go deep into this neighbor's path first
            dfs(neighbour, visited, adj, component);
        }
    }
}

// Main function that builds the graph and runs DFS on all components
vector<vector<int>> depthFirstSearch(int V, int E, vector<vector<int>> &edges) {
    // Adjacency list: maps each node to a list of its connected neighbors
    unordered_map<int, list<int>> adj;

    // Step 1: Fill the adjacency list using all edges
    for (int i = 0; i < E; i++) {
        int u = edges[i][0]; // First end of the edge
        int v = edges[i][1]; // Second end of the edge

        // Graph is undirected, so connect u -> v AND v -> u
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Stores all connected components (each inner vector is one component)
    vector<vector<int>> ans;

    // Keeps track of which nodes are already visited (defaults to false)
    unordered_map<int, bool> visited;

    // Step 2: Try starting DFS from every node 0 to V - 1
    // This loop guarantees that disconnected components are NOT missed
    for (int i = 0; i < V; i++) {
        // If node 'i' has not been visited yet, it belongs to a new component
        if (!visited[i]) {
            // Create a fresh list to store nodes in this component
            vector<int> component;

            // Explore all nodes reachable from 'i'
            dfs(i, visited, adj, component);

            // Save this finished component into the final answer
            ans.push_back(component);
        }
    }

    // Return the list of all DFS components
    return ans;
}

int main() {
    int V;
    cout << "Enter the number of nodes (0 to V-1): ";
    cin >> V;

    int E;
    cout << "Enter the number of edges: ";
    cin >> E;

    // Create a 2D vector to store 'E' edges, where each edge has 2 nodes (u, v)
    vector<vector<int>> edges(E, vector<int>(2));
    cout << "Enter " << E << " undirected edges (u v):" << endl;
    for (int i = 0; i < E; i++) {
        cin >> edges[i][0] >> edges[i][1];
    }

    // Call DFS traversal to get all connected components
    vector<vector<int>> ans = depthFirstSearch(V, E, edges);

    // Print total number of components and the DFS order of each component
    cout << "\nNumber of connected components: " << ans.size() << endl;
    for (int i = 0; i < (int)ans.size(); i++) {
        cout << "Component " << (i + 1) << ": ";
        for (int j = 0; j < (int)ans[i].size(); j++) {
            cout << ans[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (V = 5, E = 5; edges: 0 2, 2 1, 2 4, 1 3, 3 4):
Number of connected components: 1
Component 1: 0 2 1 3 4 
*/