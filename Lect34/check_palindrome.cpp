/*
LECTURE 34: RECURSION WITH STRINGS - CHECK PALINDROME

THE GOAL:
- Check whether a given string is a Palindrome (reads the same
  forwards and backwards) using Recursion instead of loops.

THE APPROACH:
- Maintain two indices: i = 0 (start) and j = str.length() - 1 (end).
- Base Case:
  if (i > j) return true;
  - All character pairs matched up to the middle.
- Solve 1 Case:
  if (str[i] != str[j]) return false;
  - Mismatch found; cannot be a palindrome.
- Recursive Call:
  return checkPalindrome(str, i + 1, j - 1);
  - Move both pointers inward and check the remaining substring.
- Trace for str = "abbccbba":
  Call 1 (i=0, j=7): 'a' == 'a' -> recurse(1, 6)
  Call 2 (i=1, j=6): 'b' == 'b' -> recurse(2, 5)
  Call 3 (i=2, j=5): 'b' == 'b' -> recurse(3, 4)
  Call 4 (i=3, j=4): 'c' == 'c' -> recurse(4, 3)
  Call 5 (i=4, j=3): i > j -> Base Case hit -> returns true!

COMPLEXITY:
- Time Complexity: O(N) — performs at most N/2 character comparisons.
- Space Complexity: O(N) — due to at most N/2 stack frames on the Call Stack.
  (Passing 'const string& str' avoids O(N) string copying per call.)
*/

#include <iostream>
#include <string>

using namespace std;

bool checkPalindrome(const string& str, int i, int j) {
    // Base Case: All pairs checked and matched
    if (i > j) {
        return true;
    }

    // Solve 1 Case: Check current boundary characters
    if (str[i] != str[j]) {
        return false;
    } else {
        // Recursive Call: Check remaining inner substring
        return checkPalindrome(str, i + 1, j - 1);
    }
}

int main() {
    string name = "abbccbba";
    cout << "Checking string: \"" << name << "\"" << endl;

    bool isPalindrome = checkPalindrome(name, 0, name.length() - 1);

    if (isPalindrome) {
        cout << "It is a Palindrome" << endl;
    } else {
        cout << "It is NOT a Palindrome" << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Checking string: "abbccbba"
It is a Palindrome
*/