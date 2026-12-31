/*
LECTURE 83: N-QUEEN PROBLEM (BACKTRACKING DAY 2)
(CodeStudio: The N-Queens Puzzle | LeetCode 51 - Hard)
(Bonus Variation: LeetCode 52 - N-Queens II [count only])

THE GOAL:
- Place N queens on an N x N chessboard so that no two queens
  attack each other (no shared row, column, or diagonal).
- Return all valid configurations (flattened row-by-row with
  1 = queen, 0 = empty, matching the CodeStudio format).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Standard isSafe() checking 3 left directions -> O(N) check
  2. Approach 2: Optimized isSafe() using 3 hash maps          -> O(1) check

THE APPROACH:
- Place one queen per column from left to right (col = 0 .. n - 1).
- Base Case: if (col == n) -> addSolution(board, ans, n); return;
- For row = 0 to n - 1:
  * If (row, col) is safe:
      - Place queen:  board[row][col] = 1
      - Recurse:      solve(col + 1, ...)
      - Backtrack:    board[row][col] = 0

- Approach 2 (O(1) Lookup Formulas):
  1. Same Row:             rowCheck[row]
  2. Lower-Left Diagonal:  lowerDiagonal[row + col]
  3. Upper-Left Diagonal:  upperDiagonal[n - 1 + col - row]
  (For strict O(1) worst-case without hashing, vector<bool> of
   sizes n, 2*n - 1, and 2*n - 1 can replace unordered_map.)

NOTE FOR LEETCODE 51 (N-Queens):
- Format each valid board as vector<string> using 'Q' and '.'.
  For LC 52 (N-Queens II): simply increment a counter in base case.

SAMPLE INPUT (Video Example):
- n = 4

2 VALID BOARDS:
Solution 1:          Solution 2:
0 0 1 0              0 1 0 0
1 0 0 0              0 0 0 1
0 0 0 1              1 0 0 0
0 1 0 0              0 0 1 0

COMPLEXITY (excluding output storage):
- Approach 1 (Standard):  Time O(N! * N) | Space O(N * N)
- Approach 2 (Hash Maps): Time O(N!)     | Space O(N * N)
*/

#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

void addSolution(vector<vector<int>> &ans, vector<vector<int>> &board, int n) {
    vector<int> temp;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp.push_back(board[i][j]);
        }
    }

    ans.push_back(temp);
}

// ========================================================
// APPROACH 1: STANDARD BACKTRACKING (isSafe takes O(N))
// ========================================================
bool isSafe(int row, int col, vector<vector<int>> &board, int n) {
    int x = row;
    int y = col;

    // check for same row (left side only)
    while (y >= 0) {
        if (board[x][y] == 1) {
            return false;
        }
        y--;
    }

    // check for upper-left diagonal
    x = row;
    y = col;
    while (x >= 0 && y >= 0) {
        if (board[x][y] == 1) {
            return false;
        }
        y--;
        x--;
    }

    // check for lower-left diagonal
    x = row;
    y = col;
    while (x < n && y >= 0) {
        if (board[x][y] == 1) {
            return false;
        }
        y--;
        x++;
    }

    return true;
}

void solve(int col, vector<vector<int>> &ans, vector<vector<int>> &board, int n) {
    // base case
    if (col == n) {
        addSolution(ans, board, n);
        return;
    }

    // solve 1 case and rest recursion will take care
    for (int row = 0; row < n; row++) {
        if (isSafe(row, col, board, n)) {
            // if placing queen is safe
            board[row][col] = 1;
            solve(col + 1, ans, board, n);
            // backtrack
            board[row][col] = 0;
        }
    }
}

vector<vector<int>> nQueens(int n) {
    vector<vector<int>> ans;
    if (n <= 0) {
        return ans;
    }

    vector<vector<int>> board(n, vector<int>(n, 0));
    solve(0, ans, board, n);
    return ans;
}

// ========================================================
// APPROACH 2: OPTIMIZED USING HASH MAPS (isSafe takes O(1))
// ========================================================
void solveOptimized(int col,
                    vector<vector<int>> &ans,
                    vector<vector<int>> &board,
                    int n,
                    unordered_map<int, bool> &rowCheck,
                    unordered_map<int, bool> &lowerDiagonal,
                    unordered_map<int, bool> &upperDiagonal) {
    // base case
    if (col == n) {
        addSolution(ans, board, n);
        return;
    }

    for (int row = 0; row < n; row++) {
        if (!rowCheck[row] &&
            !lowerDiagonal[row + col] &&
            !upperDiagonal[n - 1 + col - row]) {

            board[row][col] = 1;
            rowCheck[row] = true;
            lowerDiagonal[row + col] = true;
            upperDiagonal[n - 1 + col - row] = true;

            solveOptimized(col + 1, ans, board, n, rowCheck, lowerDiagonal, upperDiagonal);

            // backtrack
            board[row][col] = 0;
            rowCheck[row] = false;
            lowerDiagonal[row + col] = false;
            upperDiagonal[n - 1 + col - row] = false;
        }
    }
}

vector<vector<int>> nQueensOptimized(int n) {
    vector<vector<int>> ans;
    if (n <= 0) {
        return ans;
    }

    vector<vector<int>> board(n, vector<int>(n, 0));
    unordered_map<int, bool> rowCheck;
    unordered_map<int, bool> lowerDiagonal;
    unordered_map<int, bool> upperDiagonal;

    solveOptimized(0, ans, board, n, rowCheck, lowerDiagonal, upperDiagonal);
    return ans;
}

void printSolutions(vector<vector<int>> &ans, int n) {
    if (ans.empty()) {
        cout << "No solution exists for n = " << n << endl;
        return;
    }

    for (int s = 0; s < (int)ans.size(); s++) {
        cout << "Solution " << (s + 1) << " (flattened): ";
        for (int k = 0; k < (int)ans[s].size(); k++) {
            cout << ans[s][k] << " ";
        }
        cout << endl;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << ans[s][i * n + j] << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
}

int main() {
    int n;
    cout << "Enter board size (n): ";
    cin >> n;

    cout << "\n=== Approach 1: Standard Backtracking ===" << endl;
    vector<vector<int>> ans1 = nQueens(n);
    printSolutions(ans1, n);

    cout << "=== Approach 2: Optimized (Hash Maps) ===" << endl;
    vector<vector<int>> ans2 = nQueensOptimized(n);
    printSolutions(ans2, n);

    return 0;
}

/*
EXPECTED OUTPUT (n = 4):
=== Approach 1: Standard Backtracking ===
Solution 1 (flattened): 0 0 1 0 1 0 0 0 0 0 0 1 0 1 0 0 
0 0 1 0 
1 0 0 0 
0 0 0 1 
0 1 0 0 

Solution 2 (flattened): 0 1 0 0 0 0 0 1 1 0 0 0 0 0 1 0 
0 1 0 0 
0 0 0 1 
1 0 0 0 
0 0 1 0 

=== Approach 2: Optimized (Hash Maps) ===
(Same 2 solutions)
*/