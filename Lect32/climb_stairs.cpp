/*
LECTURE 32: RECURSION - COUNT WAYS TO REACH N-TH STAIRS

THE GOAL:
- Find the total number of distinct ways to climb from the 0th stair
  to the Nth stair, given you can climb either 1 step or 2 steps at a time.

THE APPROACH:
- Golden Rule (Solve 1 case):
  To land on the Nth stair, your last jump must have come from either:
  1. The (n - 1)th stair (taking a 1-step jump), OR
  2. The (n - 2)th stair (taking a 2-step jump).
- Recurrence Relation:
  f(n) = f(n - 1) + f(n - 2)
- Base Cases (Mandatory):
  - if (nStairs < 0)  return 0;  // Below ground (invalid stair)
  - if (nStairs == 0) return 1;  // Already on 0th stair (1 way)
- Recursion Tree Trace for n = 3:
            f(3) -> 2 + 1 = 3 ways
           /    \
         f(2)   f(1) -> 1 + 0 = 1
        /    \  /   \
      f(1)  f(0) f(0) f(-1)
      (1)   (1)  (1)   (0)
- Note: Pure recursion hits TLE on large constraints; will be optimized
  later using Dynamic Programming (DP).

COMPLEXITY:
- Time Complexity: O(2^N) due to overlapping recursive calls.
- Space Complexity: O(N) for the maximum depth of the Call Stack.
*/

#include <iostream>

using namespace std;

int countDistinctWays(int nStairs) {
    // Base Case 1: Invalid stair (below 0)
    if (nStairs < 0) {
        return 0;
    }

    // Base Case 2: Reached 0th stair
    if (nStairs == 0) {
        return 1;
    }

    // Recursive Relation: f(n) = f(n - 1) + f(n - 2)
    int ans = countDistinctWays(nStairs - 1) + countDistinctWays(nStairs - 2);
    return ans;
}

int main() {
    int n;
    cout << "Enter the number of stairs (N): ";
    cin >> n;

    cout << "Distinct ways to reach stair " << n << ": " << countDistinctWays(n) << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter the number of stairs (N): 5
Distinct ways to reach stair 5: 8
*/