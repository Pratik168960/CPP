/*
LECTURE 37: RECURSION - SUBSEQUENCES OF A STRING

THE GOAL:
- Given a string 'str', generate all non-empty possible
  subsequences using the Include/Exclude Recursion pattern.

THE APPROACH (Include / Exclude):
- A subsequence is formed by deleting 0 or more characters
  while preserving the relative order of remaining characters.
- Maintain:
  - 'output': current subsequence string (passed by value)
  - 'index':  current character index (starts at 0)
  - 'ans':    vector of all valid subsequences (passed by reference)
- Base Case:
  if (index >= str.length()) {
      if (output.length() > 0) {   // Exclude the empty subsequence
          ans.push_back(output);
      }
      return;
  }
- Recursive Calls (2 Choices for str[index]):
  1. Exclude: solve(str, output, index + 1, ans)
  2. Include: output.push_back(str[index]); solve(str, output, index + 1, ans)
- Total Non-Empty Subsequences for length N = (2^N) - 1.

HOMEWORK:
- Solve both Subsets and Subsequences using Bit Manipulation (Bitmasking).

COMPLEXITY:
- Time Complexity:  O(N * 2^N) — 2^N subsequences generated, each up to length N.
- Space Complexity: O(N) for the Recursion Call Stack depth (excluding output storage).
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve(const string& str, string output, int index, vector<string>& ans) {
    // Base Case: All characters processed
    if (index >= (int)str.length()) {
        // Store only non-empty subsequences
        if (output.length() > 0) {
            ans.push_back(output);
        }
        return;
    }

    // 1. Exclude current character
    solve(str, output, index + 1, ans);

    // 2. Include current character
    char element = str[index];
    output.push_back(element);
    solve(str, output, index + 1, ans);
}

vector<string> subsequences(const string& str) {
    vector<string> ans;
    string output = "";
    int index = 0;

    solve(str, output, index, ans);
    return ans;
}

int main() {
    string str = "abc";

    vector<string> result = subsequences(str);

    cout << "Input String: \"" << str << "\"" << endl;
    cout << "Non-empty Subsequences (Total = " << result.size() << "):" << endl;

    for (const string& s : result) {
        cout << "\"" << s << "\" ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Input String: "abc"
Non-empty Subsequences (Total = 7):
"c" "b" "bc" "a" "ac" "ab" "abc" 
*/