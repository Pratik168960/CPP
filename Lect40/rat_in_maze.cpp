/*
LECTURE 40: RECURSION - RAT IN A MAZE PROBLEM

THE GOAL:
- Given an N x N binary matrix (1 = open path, 0 = blocked),
  find all possible paths for a rat to reach destination (N-1, N-1)
  from source (0, 0) in lexicographically sorted order.

THE APPROACH (Recursion + Backtracking):
- Edge Case:
  If m[0][0] == 0 -> source is blocked, return empty vector immediately.
- Maintain a 'visited' N x N matrix initialized to 0 to prevent cycles.
- Base Case:
  if (x == n - 1 && y == n - 1) {
      ans.push_back(path);
      return;
  }
- Safe Move Check (isSafe):
  1. Within matrix bounds: (0 <= newx < n) && (0 <= newy < n)
  2. Not already visited:  visited[newx][newy] == 0
  3. Open cell:            m[newx][newy] == 1
- Recursive Step:
  1. Mark current cell visited: visited[x][y] = 1
  2. Explore all 4 directions:
     - Down  (x + 1, y) -> 'D'
     - Left  (x, y - 1) -> 'L'
     - Right (x, y + 1) -> 'R'
     - Up    (x - 1, y) -> 'U'
     For each safe move: path.push_back(dir) -> recurse -> path.pop_back()
  3. Backtrack visited state: visited[x][y] = 0 (so other paths can reuse this cell)
- Sort final 'ans' lexicographically before returning.

COMPLEXITY:
- Time Complexity:  O(4^(N^2)) in the worst case (up to 4 choices per cell).
- Space Complexity: O(N^2) for the 'visited' matrix and Recursion Call Stack.
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool isSafe(int x, int y, int n, const vector<vector<int>>& visited, const vector<vector<int>>& m) {
    if ((x >= 0 && x < n) && (y >= 0 && y < n) && visited[x][y] == 0 && m[x][y] == 1) {
        return true;
    }
    return false;
}

void solve(const vector<vector<int>>& m, int n, vector<string>& ans, int x, int y,
           vector<vector<int>>& visited, string& path) {
    // Base Case: Reached destination (n - 1, n - 1)
    if (x == n - 1 && y == n - 1) {
        ans.push_back(path);
        return;
    }

    // Mark current cell as visited
    visited[x][y] = 1;

    // 4 Choices: Down, Left, Right, Up

    // 1. Down
    int newx = x + 1;
    int newy = y;
    if (isSafe(newx, newy, n, visited, m)) {
        path.push_back('D');
        solve(m, n, ans, newx, newy, visited, path);
        path.pop_back(); // Backtrack path
    }

    // 2. Left
    newx = x;
    newy = y - 1;
    if (isSafe(newx, newy, n, visited, m)) {
        path.push_back('L');
        solve(m, n, ans, newx, newy, visited, path);
        path.pop_back(); // Backtrack path
    }

    // 3. Right
    newx = x;
    newy = y + 1;
    if (isSafe(newx, newy, n, visited, m)) {
        path.push_back('R');
        solve(m, n, ans, newx, newy, visited, path);
        path.pop_back(); // Backtrack path
    }

    // 4. Up
    newx = x - 1;
    newy = y;
    if (isSafe(newx, newy, n, visited, m)) {
        path.push_back('U');
        solve(m, n, ans, newx, newy, visited, path);
        path.pop_back(); // Backtrack path
    }

    // Backtrack: Unmark current cell so other paths can visit it
    visited[x][y] = 0;
}

vector<string> findPath(const vector<vector<int>>& m, int n) {
    vector<string> ans;

    // Edge Case: Starting cell is blocked
    if (m[0][0] == 0) {
        return ans;
    }

    int srcx = 0;
    int srcy = 0;

    // Initialize N x N visited matrix with 0
    vector<vector<int>> visited(n, vector<int>(n, 0));

    string path = "";
    solve(m, n, ans, srcx, srcy, visited, path);

    // Ensure lexicographically sorted order
    sort(ans.begin(), ans.end());
    return ans;
}

int main() {
    int n = 4;
    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    vector<string> paths = findPath(maze, n);

    cout << "Possible Paths from (0,0) to (" << n - 1 << "," << n - 1 << "):" << endl;
    if (paths.empty()) {
        cout << "No path exists (-1)" << endl;
    } else {
        for (const string& p : paths) {
            cout << p << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Possible Paths from (0,0) to (3,3):
DDRDRR DRDDRR 
*/