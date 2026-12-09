/*
LECTURE 37: RECURSION - SUBSETS (POWER SET) [LEETCODE 78]

THE GOAL:
- Given an integer array 'nums' of unique elements, return
  all possible subsets (the Power Set) using the Include/Exclude
  Recursion pattern.

THE APPROACH (Include / Exclude):
- Maintain:
  - 'output': current subset being built (passed by value for independent branches)
  - 'index':  current element index being decided upon (starts at 0)
  - 'ans':    2D vector storing all subsets (passed by reference)
- Base Case:
  if (index >= nums.size()) {
      ans.push_back(output);
      return;
  }
- Recursive Calls (2 Choices for nums[index]):
  1. Exclude: Do not add nums[index] -> solve(nums, output, index + 1, ans)
  2. Include: Push nums[index] into output -> solve(nums, output, index + 1, ans)
- Total Subsets for size N = 2^N (for {1, 2, 3} -> 2^3 = 8 subsets).

COMPLEXITY:
- Time Complexity:  O(N * 2^N) — 2^N subsets generated, each taking up to O(N) to copy.
- Space Complexity: O(N) for the Recursion Call Stack depth (excluding output storage).
*/

#include <iostream>
#include <vector>

using namespace std;

void solve(const vector<int>& nums, vector<int> output, int index, vector<vector<int>>& ans) {
    // Base Case: All elements processed
    if (index >= (int)nums.size()) {
        ans.push_back(output);
        return;
    }

    // 1. Exclude current element
    solve(nums, output, index + 1, ans);

    // 2. Include current element
    int element = nums[index];
    output.push_back(element);
    solve(nums, output, index + 1, ans);
}

vector<vector<int>> subsets(const vector<int>& nums) {
    vector<vector<int>> ans;
    vector<int> output;
    int index = 0;

    solve(nums, output, index, ans);
    return ans;
}

int main() {
    vector<int> nums = {1, 2, 3};

    vector<vector<int>> powerSet = subsets(nums);

    cout << "Power Set (Total Subsets = " << powerSet.size() << "):" << endl;
    for (const auto& subset : powerSet) {
        cout << "{ ";
        for (int val : subset) {
            cout << val << " ";
        }
        cout << "}" << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Power Set (Total Subsets = 8):
{ }
{ 3 }
{ 2 }
{ 2 3 }
{ 1 }
{ 1 3 }
{ 1 2 }
{ 1 2 3 }
*/