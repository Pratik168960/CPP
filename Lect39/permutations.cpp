/*
LECTURE 39: RECURSION - PERMUTATIONS [LEETCODE 46]

THE GOAL:
- Given an array of distinct integers 'nums' (or a string),
  return all possible permutations (N! total arrangements)
  using Recursion and Backtracking.

THE APPROACH (In-Place Swapping + Backtracking):
- Maintain an 'index' pointer representing the position currently
  being fixed (starts at 0).
- Base Case:
  if (index >= nums.size()) {
      ans.push_back(nums);
      return;
  }
- Recursive Step (Loop j from index to nums.size() - 1):
  1. swap(nums[index], nums[j]);       // Place nums[j] at current 'index'
  2. solve(nums, ans, index + 1);      // Recurse for remaining positions
  3. swap(nums[index], nums[j]);       // Backtrack: undo swap to restore state
- Trace for nums = {1, 2, 3}:
  - Fix 1 at idx 0 -> {1, 2, 3}, {1, 3, 2}
  - Fix 2 at idx 0 -> {2, 1, 3}, {2, 3, 1}
  - Fix 3 at idx 0 -> {3, 2, 1}, {3, 1, 2}
  Total = 3! = 6 permutations.

COMPLEXITY:
- Time Complexity:  O(N * N!) — N! permutations generated, each taking O(N) to copy.
- Space Complexity: O(N) for the Recursion Call Stack depth (excluding output storage).
*/

#include <iostream>
#include <vector>

using namespace std;

void solve(vector<int>& nums, vector<vector<int>>& ans, int index) {
    // Base Case: All positions fixed
    if (index >= nums.size()) {
        ans.push_back(nums);
        return;
    }

    // Give every element from 'index' to end a chance at position 'index'
    for (int j = index; j < nums.size(); j++) {
        swap(nums[index], nums[j]);     // Choose
        solve(nums, ans, index + 1);    // Explore
        swap(nums[index], nums[j]);     // Backtrack (restore original state)
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> ans;
    int index = 0;
    solve(nums, ans, index);
    return ans;
}

int main() {
    vector<int> nums = {1, 2, 3};

    vector<vector<int>> result = permute(nums);

    cout << "Input Array: { 1 2 3 }" << endl;
    cout << "All Permutations (Total = " << result.size() << "):" << endl;

    for (const auto& perm : result) {
        cout << "{ ";
        for (int val : perm) {
            cout << val << " ";
        }
        cout << "}" << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Input Array: { 1 2 3 }
All Permutations (Total = 6):
{ 1 2 3 }
{ 1 3 2 }
{ 2 1 3 }
{ 2 3 1 }
{ 3 2 1 }
{ 3 1 2 }
*/