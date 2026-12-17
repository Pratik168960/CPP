/*
LECTURE 55 (PROBLEM 8): MINIMUM COST TO MAKE STRING VALID

THE GOAL:
- Given a string consisting only of '{' and '}', find the minimum
  number of brace reversals required to make the string valid.
- Return -1 if it is impossible to make the string valid.

THE APPROACH:
- Step 1 (Impossible Case Check):
  A valid expression must have an equal number of '{' and '}', so its
  length must be EVEN. If (str.length() % 2 == 1), return -1.

- Step 2 (Strip Out All Already-Valid '{}' Pairs):
  Traverse the string using stack<char> s:
  - If ch == '{' -> s.push(ch).
  - Else (ch == '}'):
    * If (!s.empty() && s.top() == '{') -> s.pop() (cancels a valid pair).
    * Else -> s.push(ch).

- Step 3 (Count Unmatched Braces Remaining in Stack):
  Whatever remains in the stack matches one of 3 invalid patterns:
    1. "{{{{"     (all open)
    2. "}}}}"     (all closed)
    3. "}}}{{{"   (some closed followed by some open)
  Pop everything while counting:
  - a = count of closing braces '}'
  - b = count of opening braces '{'

- Step 4 (Apply Formula):
  - When 'a' and 'b' are even: cost = a/2 + b/2.
  - When 'a' and 'b' are odd:  the final leftover "}{" takes 2 reversals,
                               so cost = (a/2 + b/2) + 1 = (a+1)/2 + (b+1)/2.
  - Because of integer division, the single formula:
        ans = (a + 1) / 2 + (b + 1) / 2
    covers ALL cases (even-even, odd-odd, all-open, all-closed, and empty stack).

TRACE EXAMPLES:
- "{{{"     -> length 3 (odd) -> -1
- "{{}}"    -> a = 0, b = 0 -> (1/2) + (1/2) = 0
- "{{{{"    -> a = 0, b = 4 -> 0 + 2 = 2
- "}}}{{{"  -> a = 3, b = 3 -> (4/2) + (4/2) = 4
- "{}}}}{{" -> "{}" removed -> "}}{{" remains (Wait: check trace below!)

COMPLEXITY:
- Time Complexity:  O(N) — single scan plus draining remaining stack elements.
- Space Complexity: O(N) — stack holds up to N unmatched braces.
*/

#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

int findMinimumCost(const string& str) {
    // Odd-length strings can never be balanced
    if (str.length() % 2 == 1) {
        return -1;
    }

    stack<char> s;

    // Remove all valid '{}' pairs
    for (int i = 0; i < (int)str.length(); i++) {
        char ch = str[i];

        if (ch == '{') {
            s.push(ch);
        } else {
            // 'ch' is a closing brace '}'
            if (!s.empty() && s.top() == '{') {
                s.pop();
            } else {
                s.push(ch);
            }
        }
    }

    // Stack now contains only the invalid expression
    // a = count of '}', b = count of '{'
    int a = 0;
    int b = 0;

    while (!s.empty()) {
        if (s.top() == '{') {
            b++;
        } else {
            a++;
        }
        s.pop();
    }

    int ans = (a + 1) / 2 + (b + 1) / 2;
    return ans;
}

int main() {
    vector<string> testCases = {
        "{{{",
        "{{}}",
        "{{{{",
        "}}}}",
        "}}}{{{",
        "}}}}{{{{",
        "{{{}"
    };

    for (const string& expr : testCases) {
        cout << "Expression: " << expr << " -> Min Cost: " << findMinimumCost(expr) << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Expression: {{{ -> Min Cost: -1
Expression: {{}} -> Min Cost: 0
Expression: {{{{ -> Min Cost: 2
Expression: }}}} -> Min Cost: 2
Expression: }}}{{{ -> Min Cost: 4
Expression: }}}}{{{{ -> Min Cost: 4
Expression: {{{} -> Min Cost: 1
*/