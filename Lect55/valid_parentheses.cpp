/*
LECTURE 55 (PROBLEM 3): VALID PARENTHESES

THE GOAL:
- Given a string containing only parentheses characters:
  '(', ')', '{', '}', '[', ']'
  determine whether the input string is valid / balanced.

THE APPROACH:
- Use a stack<char> s to track unmatched opening brackets:
  1. Loop through each character 'ch' in the expression:
     - If 'ch' is an opening bracket ('(', '{', '['):
       Push 'ch' onto the stack.
     - Else ('ch' is a closing bracket ')', '}', ']'):
       * Check if the stack is non-empty (!s.empty()):
         - Fetch top = s.top().
         - If 'top' is the matching opening bracket for 'ch':
             s.pop();
         - Else (mismatched bracket type):
             return false;
       * Else (stack is empty when a closing bracket arrives):
         return false;
  2. After processing the entire string:
     - If s.empty() -> all brackets matched -> return true.
     - Else          -> unclosed opening brackets remain -> return false.

TRACE EXAMPLES:
- "[()]{}{[()()]()}" -> Stack empties completely -> Valid (true)
- "[(])"             -> ']' sees '(' on top -> Mismatch -> Invalid (false)
- "((("              -> Stack not empty at end -> Invalid (false)
- "())"              -> Extra ')' sees empty stack -> Invalid (false)

COMPLEXITY:
- Time Complexity:  O(N) — single pass over the string of length N.
- Space Complexity: O(N) — in worst case (all opening brackets), stack holds N chars.
*/

#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

// Helper function to check if opening and closing brackets form a valid pair
bool matches(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

bool isValidParenthesis(const string& expression) {
    stack<char> s;

    for (int i = 0; i < (int)expression.length(); i++) {
        char ch = expression[i];

        // Case 1: Opening bracket -> push onto stack
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        } else {
            // Case 2: Closing bracket -> must match the top of a non-empty stack
            if (!s.empty()) {
                char top = s.top();
                if (matches(top, ch)) {
                    s.pop();
                } else {
                    return false;
                }
            } else {
                // Closing bracket appeared with no matching opening bracket
                return false;
            }
        }
    }

    // Valid only if no unclosed opening brackets remain
    if (s.empty()) {
        return true;
    } else {
        return false;
    }
}

int main() {
    vector<string> testCases = {
        "[()]{}{[()()]()}",
        "[(])",
        "{[()]}",
        "(((",
        "())"
    };

    for (const string& expr : testCases) {
        cout << "Expression: " << expr << " -> "
             << (isValidParenthesis(expr) ? "Balanced (Valid)" : "Not Balanced (Invalid)")
             << endl;
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Expression: [()]{}{[()()]()} -> Balanced (Valid)
Expression: [(]) -> Not Balanced (Invalid)
Expression: {[()]} -> Balanced (Valid)
Expression: ((( -> Not Balanced (Invalid)
Expression: ()) -> Not Balanced (Invalid)
*/