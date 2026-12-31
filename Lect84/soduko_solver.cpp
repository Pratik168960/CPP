/*
LECTURE 84: SUDOKU SOLVER PROBLEM (BACKTRACKING DAY 3)
(CodeStudio: Sudoku Solver | LeetCode 37 - Hard)

THE GOAL:
- Given a 9 x 9 Sudoku board (0 = empty cell, 1-9 = filled),
  fill all empty cells so the board becomes a valid Sudoku:
  1. Every row (0..8) contains digits 1-9 exactly once.
  2. Every col (0..8) contains digits 1-9 exactly once.
  3. Every 3 x 3 sub-grid (total 9) contains digits 1-9 exactly once.

THE APPROACH (Backtracking + Single-Loop isSafe):
- isSafe(row, col, board, val):
  Loop i = 0 .. 8 and check all 3 rules simultaneously:
  1. Row:     board[row][i] == val
  2. Col:     board[i][col] == val
  3. 3x3 Box: board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == val
     (3*(row/3), 3*(col/3) finds the box's top-left corner;
      i/3 gives row offset 0..2 and i%3 gives col offset 0..2.)

- solve(board):
  1. Traverse rows 0..8 and cols 0..8 to find an empty cell (== 0).
  2. Try values val = 1..9:
     * If isSafe(row, col, board, val):
       - Place: board[row][col] = val;
       - Recurse: bool aageSolutionPossible = solve(board);
       - If (aageSolutionPossible) -> return true;
       - Else backtrack: board[row][col] = 0;
  3. If no digit 1..9 works -> return false.
  4. If no empty cell remains -> return true (solved!).

NOTE FOR LEETCODE 37:
- Replace vector<vector<int>> with vector<vector<char>>,
  0 with '.', and val = 1..9 with char val = '1'..'9'.

SAMPLE INPUT (Classic 9x9 Puzzle):
5 3 0 0 7 0 0 0 0
6 0 0 1 9 5 0 0 0
0 9 8 0 0 0 0 6 0
8 0 0 0 6 0 0 0 3
4 0 0 8 0 3 0 0 1
7 0 0 0 2 0 0 0 6
0 6 0 0 0 0 2 8 0
0 0 0 4 1 9 0 0 5
0 0 0 0 8 0 0 7 9

COMPLEXITY:
- Time Complexity:  O(9^m)  (m = number of empty cells, m <= 81)
- Space Complexity: O(1)    (fixed 9x9 board; max stack depth <= 81)
*/

#include <iostream>
#include <vector>

using namespace std;

bool isSafe(int row, int col, vector<vector<int>> &board, int val) {
    for (int i = 0; i < board.size(); i++) {
        // row check
        if (board[row][i] == val) {
            return false;
        }
        // col check
        if (board[i][col] == val) {
            return false;
        }
        // 3x3 matrix check
        if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == val) {
            return false;
        }
    }

    return true;
}

bool solve(vector<vector<int>> &board) {
    int n = board[0].size();

    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {
            // cell empty
            if (board[row][col] == 0) {
                for (int val = 1; val <= 9; val++) {
                    if (isSafe(row, col, board, val)) {
                        board[row][col] = val;

                        // recursive call
                        bool aageSolutionPossible = solve(board);
                        if (aageSolutionPossible) {
                            return true;
                        } else {
                            // backtrack
                            board[row][col] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }

    return true;
}

void solveSudoku(vector<vector<int>> &sudoku) {
    solve(sudoku);
}

void printBoard(vector<vector<int>> &board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    vector<vector<int>> board(9, vector<int>(9));

    cout << "Enter 9x9 Sudoku board (0 for empty cells):" << endl;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cin >> board[i][j];
        }
    }

    if (solve(board)) {
        cout << "\nSolved Sudoku:" << endl;
        printBoard(board);
    } else {
        cout << "\nNo valid solution exists for the given Sudoku board." << endl;
    }

    return 0;
}

/*
EXPECTED OUTPUT (for classic 9x9 sample input above):
Solved Sudoku:
5 3 4 6 7 8 9 1 2 
6 7 2 1 9 5 3 4 8 
1 9 8 3 4 2 5 6 7 
8 5 9 7 6 1 4 2 3 
4 2 6 8 5 3 7 9 1 
7 1 3 9 2 4 8 5 6 
9 6 1 5 3 7 2 8 4 
2 8 7 4 1 9 6 3 5 
3 4 5 2 8 6 1 7 9 
*/