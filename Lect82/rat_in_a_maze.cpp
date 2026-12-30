/*
LECTURE 82: RAT IN A MAZE PROBLEM (BACKTRACKING DAY 1)
(CodeStudio / GFG - Medium | Related LC: LC 79, LC 980)

THE GOAL:
- Given an N x N binary matrix (1 = open path, 0 = blocked),
  find all valid paths for a rat starting at (0, 0) to reach
  (n - 1, n - 1), returned in lexicographical (sorted) order.
- Allowed moves: D (Down), L (Left), R (Right), U (Up).
- A cell cannot be visited more than once in the same path.

THE APPROACH (Backtracking in D -> L -> R -> U Order):
- Alphabetical order of moves ('D' < 'L' < 'R' < 'U') guarantees
  that paths are generated in sorted order automatically.

- Edge Case: If (n == 0 || arr[0][0] == 0) -> return empty vector.

- isSafe(newx, newy, vis, arr, n):
  1. Within bounds: (newx >= 0 && newx < n) && (newy >= 0 && newy < n)
  2. Unvisited:     vis[newx][newy] != 1
  3. Open cell:     arr[newx][newy] == 1

- solve(x, y, arr, n, ans, vis, path):
  1. Base Case: if (x == n - 1 && y == n - 1) ->
     ans.push_back(path); return;
  2. Mark current cell visited: vis[x][y] = 1;
  3. Try 4 directions if isSafe():
     * Down  (x + 1, y) with path + 'D'
     * Left  (x, y - 1) with path + 'L'
     * Right (x, y + 1) with path + 'R'
     * Up    (x - 1, y) with path + 'U'
  4. Backtrack (unmark current cell): vis[x][y] = 0;

SAMPLE INPUT (Video Dry Run):
4
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1

EXPECTED PATHS:
DDRDRR DRDDRR

COMPLEXITY:
- Time Complexity:  O(4^(N * N)) — tighter bound O(3^(N * N))
- Space Complexity: O(N * N)     — visited matrix + recursion stack
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool isSafe(int newx, int newy, vector<vector<bool>> &vis, vector<vector<int>> &arr, int n) {
    if ((newx >= 0 && newx < n) && (newy >= 0 && newy < n) &&
        vis[newx][newy] != 1 && arr[newx][newy] == 1) {
        return true;
    } else {
        return false;
    }
}

void solve(int x, int y, vector<vector<int>> &arr, int n,
           vector<string> &ans, vector<vector<bool>> &vis, string path) {
    // base case
    if (x == n - 1 && y == n - 1) {
        ans.push_back(path);
        return;
    }

    // 4 movements: D, L, R, U
    vis[x][y] = 1;

    // Down
    if (isSafe(x + 1, y, vis, arr, n)) {
        solve(x + 1, y, arr, n, ans, vis, path + 'D');
    }

    // Left
    if (isSafe(x, y - 1, vis, arr, n)) {
        solve(x, y - 1, arr, n, ans, vis, path + 'L');
    }

    // Right
    if (isSafe(x, y + 1, vis, arr, n)) {
        solve(x, y + 1, arr, n, ans, vis, path + 'R');
    }

    // Up
    if (isSafe(x - 1, y, vis, arr, n)) {
        solve(x - 1, y, arr, n, ans, vis, path + 'U');
    }

    // backtrack
    vis[x][y] = 0;
}

vector<string> searchMaze(vector<vector<int>> &arr, int n) {
    vector<string> ans;
    if (n == 0 || arr[0][0] == 0) {
        return ans;
    }

    vector<vector<bool>> visited(n, vector<bool>(n, 0));
    string path = "";

    solve(0, 0, arr, n, ans, visited, path);
    return ans;
}

int main() {
    int n;
    cout << "Enter size of maze (n): ";
    cin >> n;

    vector<vector<int>> arr(n, vector<int>(n));
    cout << "Enter " << n << "x" << n << " maze (0 = blocked, 1 = open):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> arr[i][j];
        }
    }

    vector<string> ans = searchMaze(arr, n);

    if (ans.empty()) {
        cout << "No path found" << endl;
    } else {
        cout << "Valid paths: ";
        for (int i = 0; i < (int)ans.size(); i++) {
            cout << ans[i] << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (for 4x4 sample input above):
Valid paths: DDRDRR DRDDRR 
*/