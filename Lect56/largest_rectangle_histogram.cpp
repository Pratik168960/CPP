/*
LECTURE 56 (PROBLEM 2): LARGEST RECTANGULAR AREA IN HISTOGRAM

THE GOAL:
- Given an array 'heights' representing histogram bar heights
  (each bar has width 1), find and return the area of the largest
  possible rectangle that can be formed inside the histogram.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Brute Force Left/Right Expansion (O(N^2) Time | O(1) Space)
  2. Approach 2: Optimized Monotonic Stack using Next & Previous
                 Smaller Element INDICES (O(N) Time | O(N) Space)

THE APPROACH:
- Approach 1 (Brute Force):
  1. For every bar 'i' with height l = heights[i]:
     - Expand 'left' backward while (left >= 0 && heights[left] >= l).
     - Expand 'right' forward while (right < n && heights[right] >= l).
     - Compute width: b = right - left - 1.
     - Update maxArea = max(maxArea, l * b).

- Approach 2 (Optimized Stack - O(N)):
  1. Compute 'next' = vector of indices of the Next Smaller Element
     for every bar (-1 if none exists to the right).
  2. Compute 'prev' = vector of indices of the Previous Smaller Element
     for every bar (-1 if none exists to the left).
     - IMPORTANT: Both helper functions store INDICES on the stack and
       check (s.top() != -1 && arr[s.top()] >= curr) to avoid accessing
       arr[-1] (out-of-bounds error).
  3. Loop i from 0 to n-1:
     - Length: l = heights[i]
     - Crucial Edge Case: If next[i] == -1 (no smaller bar to the right,
       e.g., when all bars are equal like [2, 2, 2, 2]), set next[i] = n.
       (Otherwise breadth becomes negative!)
     - Breadth: b = next[i] - prev[i] - 1
     - Update area = max(area, l * b).
  4. Return area.

TRACE EXAMPLE (heights = [2, 1, 5, 6, 2, 3], n = 6):
- Indices:     0   1   2   3   4   5
- next (raw):  1  -1   4   4  -1  -1   (replace -1 with n=6 -> [1, 6, 4, 4, 6, 6])
- prev:       -1  -1   1   2   1   4
- Bar calculations (l * (next - prev - 1)):
  * i=0: 2 * (1 - (-1) - 1) = 2 * 1 =  2
  * i=1: 1 * (6 - (-1) - 1) = 1 * 6 =  6
  * i=2: 5 * (4 -   1  - 1) = 5 * 2 = 10  <-- Maximum!
  * i=3: 6 * (4 -   2  - 1) = 6 * 1 =  6
  * i=4: 2 * (6 -   1  - 1) = 2 * 4 =  8
  * i=5: 3 * (6 -   4  - 1) = 3 * 1 =  3
- Output: 10

COMPLEXITY:
- Approach 1 (Brute Force):      Time O(N^2) | Space O(1)
- Approach 2 (Optimized Stack):  Time O(N)   | Space O(N)
*/

#include <algorithm>
#include <climits>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

// Helper function to print a vector
void printVector(const vector<int>& v) {
    cout << "[ ";
    for (int val : v) {
        cout << val << " ";
    }
    cout << "]" << endl;
}

// ========================================================
// APPROACH 1: BRUTE FORCE (Time: O(N^2), Space: O(1))
// ========================================================
int largestRectangleBruteForce(const vector<int>& heights) {
    int n = (int)heights.size();
    if (n == 0) {
        return 0;
    }

    int maxArea = 0;

    for (int i = 0; i < n; i++) {
        int l = heights[i];

        // Expand left as long as bars are at least as tall as heights[i]
        int left = i - 1;
        while (left >= 0 && heights[left] >= l) {
            left--;
        }

        // Expand right as long as bars are at least as tall as heights[i]
        int right = i + 1;
        while (right < n && heights[right] >= l) {
            right++;
        }

        int b = right - left - 1;
        int newArea = l * b;
        maxArea = max(maxArea, newArea);
    }

    return maxArea;
}

// ========================================================
// APPROACH 2: OPTIMIZED MONOTONIC STACK (Time: O(N), Space: O(N))
// ========================================================

// Helper 1: Find index of the Next Smaller Element for each bar
vector<int> nextSmallerElement(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);

    for (int i = n - 1; i >= 0; i--) {
        int curr = arr[i];

        // Always verify s.top() != -1 before indexing arr[s.top()]
        while (s.top() != -1 && arr[s.top()] >= curr) {
            s.pop();
        }

        // Top of stack holds the index of the next smaller bar (or -1)
        ans[i] = s.top();
        s.push(i);
    }

    return ans;
}

// Helper 2: Find index of the Previous Smaller Element for each bar
vector<int> prevSmallerElement(const vector<int>& arr, int n) {
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);

    for (int i = 0; i < n; i++) {
        int curr = arr[i];

        // Always verify s.top() != -1 before indexing arr[s.top()]
        while (s.top() != -1 && arr[s.top()] >= curr) {
            s.pop();
        }

        // Top of stack holds the index of the previous smaller bar (or -1)
        ans[i] = s.top();
        s.push(i);
    }

    return ans;
}

// Main function: Compute largest rectangular area in O(N) time
int largestRectangleArea(const vector<int>& heights) {
    int n = heights.size();
    if (n == 0) {
        return 0;
    }

    vector<int> next = nextSmallerElement(heights, n);
    vector<int> prev = prevSmallerElement(heights, n);

    int area = INT_MIN;

    for (int i = 0; i < n; i++) {
        int l = heights[i];

        // Crucial edge case: if no smaller bar exists on the right,
        // the rectangle extends all the way to the right boundary 'n'
        if (next[i] == -1) {
            next[i] = n;
        }

        int b = next[i] - prev[i] - 1;
        int newArea = l * b;
        area = max(area, newArea);
    }

    return area;
}

void runHistogramTest(const string& title, const vector<int>& heights, bool showIndices = false) {
    int n = (int)heights.size();
    cout << "=== " << title << " ===" << endl;
    cout << "Heights:              ";
    printVector(heights);

    if (showIndices) {
        cout << "Next Smaller Indices: ";
        printVector(nextSmallerElement(heights, n));
        cout << "Prev Smaller Indices: ";
        printVector(prevSmallerElement(heights, n));
    }

    cout << "Brute Force Max Area: " << largestRectangleBruteForce(heights) << endl;
    cout << "Optimized Max Area:   " << largestRectangleArea(heights) << endl;
    cout << endl;
}

int main() {
    runHistogramTest("Test Case 1: Video Main Example",   {2, 1, 5, 6, 2, 3}, true);
    runHistogramTest("Test Case 2: Two Bars",             {2, 4});
    runHistogramTest("Test Case 3: All Equal Heights",    {2, 2, 2, 2}, true);
    runHistogramTest("Test Case 4: Single Bar",           {2});

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Video Main Example ===
Heights:              [ 2 1 5 6 2 3 ]
Next Smaller Indices: [ 1 -1 4 4 -1 -1 ]
Prev Smaller Indices: [ -1 -1 1 2 1 4 ]
Brute Force Max Area: 10
Optimized Max Area:   10

=== Test Case 2: Two Bars ===
Heights:              [ 2 4 ]
Brute Force Max Area: 4
Optimized Max Area:   4

=== Test Case 3: All Equal Heights ===
Heights:              [ 2 2 2 2 ]
Next Smaller Indices: [ -1 -1 -1 -1 ]
Prev Smaller Indices: [ -1 -1 -1 -1 ]
Brute Force Max Area: 8
Optimized Max Area:   8

=== Test Case 4: Single Bar ===
Heights:              [ 2 ]
Brute Force Max Area: 2
Optimized Max Area:   2
*/