/*
LECTURE 57 (PROBLEM 2): MAX RECTANGLE IN BINARY MATRIX
WITH ALL 1's

THE GOAL:
- Given an N x M binary matrix 'M' containing only 0s and 1s,
  find and return the area of the largest rectangle formed
  exclusively by 1s.

THE APPROACH (Reduce 2D Matrix to 1D Histograms):
- Reuse Lecture 56's O(M) 'largestRectangleArea' algorithm
  (built with Next Smaller & Previous Smaller index arrays):
  1. Step 1 (First Row):
     Treat row 0 as a histogram and compute its max rectangular area:
         int area = largestRectangleArea(M[0], m);
  2. Step 2 (Every Remaining Row i = 1 to n-1):
     Accumulate heights vertically onto row 'i' from row 'i - 1':
     - For each column j = 0 to m-1:
       * If M[i][j] != 0 -> M[i][j] = M[i][j] + M[i - 1][j];
       * Else            -> M[i][j] = 0; (base is 0, so height resets!)
     - Now row M[i] represents the updated histogram heights.
     - Compute newArea = largestRectangleArea(M[i], m).
     - Update area = max(area, newArea).
  3. Step 3: Return 'area'.

TRACE EXAMPLE (Video Main Example, 4x4):
  Input Matrix:
    0 1 1 0
    1 1 1 1
    1 1 1 1
    1 1 0 0

  - Row 0 histogram: [0, 1, 1, 0] -> max area = 2
  - Row 1 histogram: [1, 2, 2, 1] -> max area = 4
  - Row 2 histogram: [2, 3, 3, 2] -> max area = 8  (height 2 x width 4)
  - Row 3 histogram: [3, 4, 0, 0] -> max area = 6  (height 3 x width 2)
  - Final Answer: max(2, 4, 8, 6) = 8

COMPLEXITY:
- Time Complexity:  O(N * M) — for each of the N rows, updating takes O(M)
                    and largestRectangleArea takes O(M).
- Space Complexity: O(M)     — in-place matrix update; stack, next, and prev
                    vectors only depend on the number of columns M.
*/

#include <algorithm>
#include <climits>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// Helper: Print the N x M matrix
void printMatrix(const vector<vector<int>>& M) {
    for (const auto& row : M) {
        cout << "  ";
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
}

// ========================================================
// HISTOGRAM HELPERS (REUSED FROM LECTURE 56)
// ========================================================

// Find index of the Next Smaller Element for every bar
vector<int> nextSmallerElement(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);

    for (int i = n - 1; i >= 0; i--) {
        int curr = arr[i];

        // Guard s.top() != -1 before indexing arr[s.top()]
        while (s.top() != -1 && arr[s.top()] >= curr) {
            s.pop();
        }

        ans[i] = s.top();
        s.push(i);
    }

    return ans;
}

// Find index of the Previous Smaller Element for every bar
vector<int> prevSmallerElement(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);

    for (int i = 0; i < n; i++) {
        int curr = arr[i];

        // Guard s.top() != -1 before indexing arr[s.top()]
        while (s.top() != -1 && arr[s.top()] >= curr) {
            s.pop();
        }

        ans[i] = s.top();
        s.push(i);
    }

    return ans;
}

// Compute largest rectangular area in a 1D histogram in O(M) time
int largestRectangleArea(const vector<int>& heights, int n) {
    vector<int> next = nextSmallerElement(heights, n);
    vector<int> prev = prevSmallerElement(heights, n);

    int area = INT_MIN;

    for (int i = 0; i < n; i++) {
        int l = heights[i];

        // If no smaller bar exists to the right, extend to boundary 'n'
        if (next[i] == -1) {
            next[i] = n;
        }

        int b = next[i] - prev[i] - 1;
        int newArea = l * b;
        area = max(area, newArea);
    }

    return area;
}

// ========================================================
// MAIN FUNCTION: MAX RECTANGLE IN BINARY MATRIX
// (Updates M in-place to achieve O(M) auxiliary space)
// ========================================================
int maxArea(vector<vector<int>>& M, int n, int m) {
    if (n == 0 || m == 0) {
        return 0;
    }

    // Step 1: Compute max rectangle area for the first row
    int area = largestRectangleArea(M[0], m);

    // Step 2: Process each remaining row
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // Update row by adding previous row's height (reset to 0 if base is 0)
            if (M[i][j] != 0) {
                M[i][j] = M[i][j] + M[i - 1][j];
            } else {
                M[i][j] = 0;
            }
        }

        // Entire row M[i] is now updated; compute its largest histogram area
        area = max(area, largestRectangleArea(M[i], m));
    }

    return area;
}

void runMatrixTest(const string& title, vector<vector<int>> M) {
    int n = (int)M.size();
    int m = (n > 0) ? (int)M[0].size() : 0;

    cout << "=== " << title << " ===" << endl;
    cout << "Input Matrix (" << n << "x" << m << "):" << endl;
    printMatrix(M);
    cout << "Max Rectangle Area: " << maxArea(M, n, m) << endl;
    cout << endl;
}

int main() {
    runMatrixTest("Test Case 1: Video Main Example (4x4)", {
        {0, 1, 1, 0},
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 0, 0}
    });

    runMatrixTest("Test Case 2: All 1s Matrix (4x4)", {
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1},
        {1, 1, 1, 1}
    });

    runMatrixTest("Test Case 3: All 0s Matrix (4x4)", {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    });

    runMatrixTest("Test Case 4: Non-Square Matrix (3x5)", {
        {1, 0, 1, 0, 0},
        {1, 0, 1, 1, 1},
        {1, 1, 1, 1, 1}
    });

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Main Example (4x4) ===
Input Matrix (4x4):
  0 1 1 0 
  1 1 1 1 
  1 1 1 1 
  1 1 0 0 
Max Rectangle Area: 8

=== Test Case 2: All 1s Matrix (4x4) ===
Input Matrix (4x4):
  1 1 1 1 
  1 1 1 1 
  1 1 1 1 
  1 1 1 1 
Max Rectangle Area: 16

=== Test Case 3: All 0s Matrix (4x4) ===
Input Matrix (4x4):
  0 0 0 0 
  0 0 0 0 
  0 0 0 0 
  0 0 0 0 
Max Rectangle Area: 0

=== Test Case 4: Non-Square Matrix (3x5) ===
Input Matrix (3x5):
  1 0 1 0 0 
  1 0 1 1 1 
  1 1 1 1 1 
Max Rectangle Area: 6
*/