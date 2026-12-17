/*LECTURE 55 (PROBLEM 7): REDUNDANT BRACKETS
THE GOAL:
- Given a valid mathematical expression containing lowercase
  letters, round brackets '(' and ')', and operators (+, -, *, /),
  return true if the expression contains redundant (useless) brackets,
  otherwise return false.

THE APPROACH:
- Golden Rule:
  A bracket pair '(' ... ')' is useful ONLY if there is at least one
  operator (+, -, *, /) directly between them to consume.
  Lowercase letters (operands) can be ignored completely.
- Step-by-Step Algorithm:
  1. Traverse every character 'ch' in the string 's':
     - If 'ch' is '(' or an operator ('+', '-', '*', '/'):
       Push 'ch' onto stack<char> st.
     - Else if 'ch' is ')':
       * Set bool isRedundant = true.
       * Pop elements while (!st.empty() && st.top() != '('):
         - If st.top() is an operator ('+', '-', '*', '/'),
           mark isRedundant = false.
         - Pop st.top().
       * If isRedundant == true -> no operator found -> return true.
       * Pop the matching '(' from the stack (if non-empty).
  2. If no redundant pair is found after scanning the string, return false.

TRACE EXAMPLES:
- "((a+b))"       -> Inner pair consumes '+'; outer pair sees no operator -> true
- "(a+c*b)+(c)"   -> Second pair "(c)" has no operator -> true
- "((a/b)+(c-d))" -> Inner pairs consume '/' and '-'; outer consumes '+' -> false

COMPLEXITY (includes homework analysis):
- Time Complexity:  O(N) — each character is pushed and popped at most once.
- Space Complexity: O(N) — auxiliary stack stores up to N characters.
*/

#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;


bool findRedundantBrackets(const string& s) {
    stack<char> st;

    for (int i = 0; i < (int)s.length(); i++) {
        char ch = s[i];

        if (ch == '(' || ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            st.push(ch);
        } else {
            // 'ch' is either ')' or a lowercase letter (letters are ignored)
            if (ch == ')') {
                bool isRedundant = true;

                while (!st.empty() && st.top() != '(') {
                    char top = st.top();
                    if (top == '+' || top == '-' || top == '*' || top == '/') {
                        isRedundant = false;
                    }
                    st.pop();
                }

                // No operator existed inside this bracket pair
                if (isRedundant == true) {
                    return true;
                }

                // Pop the matching '('
                if (!st.empty()) {
                    st.pop();
                }
            }
        }
    }

    return false;
}

int main() {
    vector<string> testCases = {
        "((a+b))",
        "(a+(b*c))",
        "(a+c*b)+(c)",
        "(a+b)",
        "(a)",
        "((a/b)+(c-d))"
    };

    for (const string& expr : testCases) {
        cout << "Expression: " << expr << " -> "
             << (findRedundantBrackets(expr) ? "Redundant Brackets Found" : "No Redundant Brackets")
             << endl;
    }

    return 0;
}

/*EXPECTED CONSOLE OUTPUT:Expression: ((a+b)) -> Redundant Brackets Found
Expression: (a+(b*c)) -> No Redundant Brackets
Expression: (a+c*b)+(c) -> Redundant Brackets Found
Expression: (a+b) -> No Redundant Brackets
Expression: (a) -> Redundant Brackets Found
Expression: ((a/b)+(c-d)) -> No Redundant Brackets*/