/*
LECTURE 38: RECURSION - PHONE KEYPAD PROBLEM [LEETCODE 17]

THE GOAL:
- Given a string containing digits from 2-9 inclusive, return
  all possible letter combinations that the number could represent
  on a classic mobile phone keypad.

THE APPROACH (Recursion + Backtracking):
- Edge Case:
  If digits.length() == 0 -> return empty vector immediately.
- Mapping:
  string mapping[10] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
- Base Case:
  if (index >= digits.length()) {
      ans.push_back(output);
      return;
  }
- Recursive Step:
  1. Convert current char digit to integer:
     int number = digits[index] - '0';
  2. Fetch corresponding keypad letters:
     string value = mapping[number];
  3. For each character value[i]:
     - output.push_back(value[i]);               // Choose
     - solve(digits, output, index + 1, ...);    // Explore next digit
     - output.pop_back();                        // Backtrack (undo choice)
- Trace for digits = "23":
  '2' -> "abc", '3' -> "def"
  Combinations: "ad", "ae", "af", "bd", "be", "bf", "cd", "ce", "cf" (3 x 3 = 9)

COMPLEXITY:
- Time Complexity:  O(N * 4^N) in the worst case (digits 7 & 9 have 4 letters each).
- Space Complexity: O(N) for the Recursion Call Stack depth (excluding output storage).
*/

#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve(const string& digits, string& output, int index, vector<string>& ans, const string mapping[]) {
    // Base Case: All digits processed
    if (index >= digits.length()) {
        ans.push_back(output);
        return;
    }

    // Extract current digit as integer using ASCII subtraction
    int number = digits[index] - '0';
    string value = mapping[number];

    // Try every letter mapped to the current digit
    for (int i = 0; i < value.length(); i++) {
        output.push_back(value[i]);                      // Include letter
        solve(digits, output, index + 1, ans, mapping);  // Recurse for next digit
        output.pop_back();                               // Backtrack: remove last letter
    }
}

vector<string> letterCombinations(const string& digits) {
    vector<string> ans;

    // Edge Case: Empty input string
    if (digits.length() == 0) {
        return ans;
    }

    string output = "";
    int index = 0;
    string mapping[10] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    solve(digits, output, index, ans, mapping);
    return ans;
}

int main() {
    string digits = "23";

    vector<string> combinations = letterCombinations(digits);

    cout << "Input Digits: \"" << digits << "\"" << endl;
    cout << "Letter Combinations (Total = " << combinations.size() << "):" << endl;

    for (const string& s : combinations) {
        cout << "\"" << s << "\" ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Input Digits: "23"
Letter Combinations (Total = 9):
"ad" "ae" "af" "bd" "be" "bf" "cd" "ce" "cf" 
*/