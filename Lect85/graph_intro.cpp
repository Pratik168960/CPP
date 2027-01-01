/*
LECTURE 85 (PART 1): INTRODUCTION TO GRAPHS
(Generic Adjacency List using unordered_map<T, list<T>>)

THE GOAL:
- Build a generic Graph class supporting both:
  * Undirected graphs (direction = 0)
  * Directed graphs   (direction = 1)
- Support any node data type via C++ template <typename T>.
- Implement addEdge(u, v, direction) and printAdjList().

THE APPROACH:
- Store adjacency list in: unordered_map<T, list<T>> adj;
- addEdge(u, v, direction):
  1. Always insert edge u -> v: adj[u].push_back(v);
  2. If (direction == 0) (undirected), also insert v -> u:
     adj[v].push_back(u);
- printAdjList():
  Iterate through every (node, neighborList) entry in 'adj'
  and print: node-> n1, n2, ...

SAMPLE INPUT (Video Example - Undirected):
5
6
0 1
1 2
2 3
3 1
3 4
0 4

GRAPH STRUCTURE:
    0 --- 1 --- 2
     \    |    /
      \   |   /
       4--3--+

(Note: Output row order depends on unordered_map hashing.)

COMPLEXITY (Homework from Video; V = nodes, E = edges):
- addEdge():      Time O(1) avg (O(V) worst on hash collision)
- printAdjList(): Time O(V + E)
- Space:          O(V + E) (stores 2*E entries for undirected, E for directed)
*/

#include <iostream>
#include <list>
#include <unordered_map>

using namespace std;

template <typename T>
class graph {
public:
    unordered_map<T, list<T>> adj;

    void addEdge(T u, T v, bool direction) {
        // direction = 0 -> undirected
        // direction = 1 -> directed graph

        // create an edge from u to v
        adj[u].push_back(v);
        if (direction == 0) {
            adj[v].push_back(u);
        }
    }

    void printAdjList() {
        for (auto i : adj) {
            cout << i.first << "-> ";
            for (auto j : i.second) {
                cout << j << ", ";
            }
            cout << endl;
        }
    }
};

int main() {
    int n;
    cout << "Enter the number of nodes" << endl;
    cin >> n;

    int m;
    cout << "Enter the number of edges" << endl;
    cin >> m;

    graph<int> g;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        // creating an undirected graph
        g.addEdge(u, v, 0);
    }

    // printing graph
    g.printAdjList();

    return 0;
}

/*
EXPECTED OUTPUT (for sample input above; row order may vary):
0-> 1, 4, 
1-> 0, 2, 3, 
2-> 1, 3, 
3-> 2, 1, 4, 
4-> 3, 0, 
*/