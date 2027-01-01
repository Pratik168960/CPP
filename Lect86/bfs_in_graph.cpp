/*
LECTURE 86: BFS TRAVERSAL IN A GRAPH
(CodeStudio: BFS in Graph | Undirected + Disconnected)

THE GOAL:
- Given an undirected graph with 'vertex' nodes (numbered 0 to vertex - 1)
  and a list of edges, print its Breadth-First Search (BFS) traversal.
- If the graph has disconnected parts (multiple components), cover ALL nodes.
- Return neighbors in sorted order (required by CodeStudio).

--------------------------------------------------------
WHAT IS BFS? (Simple Idea)
--------------------------------------------------------
- BFS stands for Breadth-First Search.
- Start from a node, visit all of its direct neighbors first,
  then visit the neighbors of those neighbors (level by level).
- We use a QUEUE (First In, First Out) to keep nodes in the right order.
- We use a VISITED map so we do not visit or print the same node twice
  (this prevents infinite loops when a graph has cycles).

--------------------------------------------------------
STEP-BY-STEP APPROACH:
--------------------------------------------------------
Step 1: Build the Adjacency List -> prepareAdjList()
  - For every edge (u, v), store v in u's neighbors and u in v's neighbors
    (both directions because the graph is undirected).
  - We use 'set<int>' instead of 'list<int>' because a set automatically
    keeps all neighbors sorted in ascending order (CodeStudio requirement).

Step 2: Handle Disconnected Graphs -> inside BFS()
  - A graph may have separate parts that are not connected to each other.
  - So we loop through every node i = 0 to vertex - 1:
      If node 'i' is NOT visited yet -> start bfs() from node 'i'.

Step 3: Run BFS From a Starting Node -> bfs()
  1. Create a queue<int> q.
  2. Push the starting node into 'q' and IMMEDIATELY mark it visited.
  3. While 'q' is not empty:
       a. Read the front node (frontNode = q.front()).
       b. Remove it from the queue (q.pop()).
       c. Save frontNode into the answer vector (ans.push_back(frontNode)).
       d. Look at every neighbor 'i' of frontNode in adjList[frontNode]:
            If 'i' is NOT visited yet:
              - Push 'i' into the queue.
              - Mark 'i' as visited RIGHT AWAY (so another node does not
                push 'i' into the queue a second time!).

IMPORTANT BEGINNER NOTE:
- Always mark a node as visited WHEN YOU PUSH it into the queue,
  not after popping it. Otherwise, duplicates can enter the queue.

--------------------------------------------------------
SAMPLE INPUT (Video Example):
--------------------------------------------------------
Nodes (vertex): 5  (labeled 0, 1, 2, 3, 4)
Edges (m):      4
Edge list:
0 3
3 1
1 2
1 4

GRAPH DRAWING:
    0 --- 3 --- 1 --- 2
                |
                4

ADJACENCY LIST (sorted because of set<int>):
0 -> {3}
1 -> {2, 3, 4}
2 -> {1}
3 -> {0, 1}
4 -> {1}

DRY RUN TRACE:
- Loop starts at i = 0 (not visited) -> call bfs(node = 0)
  * Push 0, visited[0] = true       | q: [0]      | ans: []
  * Pop 0, add 0 to ans             | q: []       | ans: [0]
      neighbor 3 -> unvisited -> push 3, mark visited
                                    | q: [3]
  * Pop 3, add 3 to ans             | q: []       | ans: [0, 3]
      neighbor 0 -> already visited (skip)
      neighbor 1 -> unvisited -> push 1, mark visited
                                    | q: [1]
  * Pop 1, add 1 to ans             | q: []       | ans: [0, 3, 1]
      neighbor 2 -> unvisited -> push 2, mark visited
      neighbor 3 -> already visited (skip)
      neighbor 4 -> unvisited -> push 4, mark visited
                                    | q: [2, 4]
  * Pop 2, add 2 to ans             | q: [4]      | ans: [0, 3, 1, 2]
      neighbor 1 -> already visited (skip)
  * Pop 4, add 4 to ans             | q: []       | ans: [0, 3, 1, 2, 4]
      neighbor 1 -> already visited (skip)
- Queue is empty -> bfs() ends.
- i = 1, 2, 3, 4 are all already visited -> skip.
- Final Output: 0 3 1 2 4

ANOTHER SAMPLE (Disconnected Graph):
Nodes: 6, Edges: 4
0 1
0 2
1 3
4 5
Output: 0 1 2 3 4 5

--------------------------------------------------------
TIME & SPACE COMPLEXITY (V = vertices/nodes, E = edges):
--------------------------------------------------------
- Standard BFS (with list<int> / vector<int>):
    Time:  O(V + E)  (every node and every edge is checked a constant number of times)
    Space: O(V + E)  (for adjacency list, visited map, queue, and answer)
- With set<int> (this CodeStudio version for sorted neighbors):
    Time:  O(V + E * log V)  (because inserting into set takes log time)
    Space: O(V + E)
(Note: If sorted neighbor order is not needed, replace set<int> with list<int>
 and replace .insert() with .push_back() to get strict O(V + E) time.)
*/

#include <iostream>
#include <queue>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

// Helper function to build the adjacency list from the edge list
void prepareAdjList(unordered_map<int, set<int>> &adjList,
                    vector<pair<int, int>> &edges) {
    // Go through every edge in the edges vector
    for (int i = 0; i < (int)edges.size(); i++) {
        int u = edges[i].first;  // First endpoint of the edge
        int v = edges[i].second; // Second endpoint of the edge

        // Graph is undirected, so connect u -> v and v -> u
        // Using insert() because each bucket is a set<int> (keeps neighbors sorted)
        adjList[u].insert(v);
        adjList[v].insert(u);
    }
}

// Function to run BFS starting from one unvisited node (covers 1 component)
void bfs(unordered_map<int, set<int>> &adjList,
         unordered_map<int, bool> &visited,
         vector<int> &ans,
         int node) {
    // Queue helps us process nodes level by level (FIFO order)
    queue<int> q;

    // Push the starting node into the queue and mark it visited right away
    q.push(node);
    visited[node] = true;

    // Keep repeating until there are no nodes left to explore in this component
    while (!q.empty()) {
        // Get the node at the front of the queue
        int frontNode = q.front();
        // Remove it from the queue because we are processing it now
        q.pop();

        // Store the current node in our final BFS answer list
        ans.push_back(frontNode);

        // Visit all neighbors of frontNode (in sorted order because of set)
        for (auto neighbour : adjList[frontNode]) {
            // Only add the neighbor if we have not visited it before
            if (!visited[neighbour]) {
                // Push neighbor into queue so its own neighbors are checked later
                q.push(neighbour);
                // Mark it visited immediately so it is never pushed twice
                visited[neighbour] = true;
            }
        }
    }
}

// Main BFS function that builds the graph and handles disconnected components
vector<int> BFS(int vertex, vector<pair<int, int>> edges) {
    // Map each node to a sorted set of its connected neighbors
    unordered_map<int, set<int>> adjList;

    // Final vector to store the BFS traversal order
    vector<int> ans;

    // Map to track which nodes have already been visited (default value is false)
    unordered_map<int, bool> visited;

    // Step 1: Convert the edge list into an adjacency list
    prepareAdjList(adjList, edges);

    // Step 2: Check every node from 0 to vertex - 1
    // This loop makes sure we also visit disconnected components of the graph
    for (int i = 0; i < vertex; i++) {
        // If node 'i' has not been visited yet, run BFS starting from 'i'
        if (!visited[i]) {
            bfs(adjList, visited, ans, i);
        }
    }

    // Return the complete BFS traversal
    return ans;
}

int main() {
    int vertex;
    cout << "Enter the number of nodes (0 to n-1): ";
    cin >> vertex;

    int m;
    cout << "Enter the number of edges: ";
    cin >> m;

    // Store all 'm' edges as (u, v) pairs
    vector<pair<int, int>> edges(m);
    cout << "Enter " << m << " undirected edges (u v):" << endl;
    for (int i = 0; i < m; i++) {
        cin >> edges[i].first >> edges[i].second;
    }

    // Run BFS traversal
    vector<int> result = BFS(vertex, edges);

    // Print the BFS output
    cout << "BFS Traversal: ";
    for (int i = 0; i < (int)result.size(); i++) {
        cout << result[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (vertex = 5, m = 4; edges: 0 3, 3 1, 1 2, 1 4):
BFS Traversal: 0 3 1 2 4 
*/