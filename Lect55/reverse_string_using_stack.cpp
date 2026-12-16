/*
LECTURE 55 (PROBLEM 1): REVERSE A STRING USING STACK

THE GOAL:
- Given an input string, reverse it using the Stack data
  structure and return the reversed string.

THE APPROACH:
- Why Stack Reverses Data:
  A Stack follows LIFO (Last In, First Out). Pushing characters
  from index 0 to N-1 and then popping them one by one naturally
  retrieves them in reverse order (N-1 down to 0).
- Step-by-Step Algorithm:
  1. Create an empty stack<char> s.
  2. Traverse the input string 'str' from left to right and push
     each character onto 's'.
  3. Create an empty result string 'ans'.
  4. Loop while (!s.empty()):
     - Fetch top character: char ch = s.top();
     - Append to result:    ans.push_back(ch);
     - Remove top element:  s.pop();
  5. Return 'ans'.

TRACE EXAMPLE:
- Input:  "pratik"
- Stack (Bottom -> Top): ['p', 'r', 'a', 't', 'i', 'k']
- Popping order:         'k' -> 'i' -> 't' -> 'a' -> 'r' -> 'p'
- Output: "kitarp"

COMPLEXITY:
- Time Complexity:  O(N) — N pushes + N pops, each taking O(1) time.
- Space Complexity: O(N) — auxiliary stack stores all N characters.
  (Note: Two-pointer swapping reverses a string in O(1) space,
   whereas this demonstrates the LIFO property of Stacks.)
*/

#include <iostream>
#include <stack>
#include <string>

using namespace std;

string reverseStringUsingStack(const string& str) {
    stack<char> s;

    // Step 1: Push every character of the string onto the stack
    for (int i = 0; i < (int)str.length(); i++) {
        char ch = str[i];
        s.push(ch);
    }

    // Step 2: Pop characters from the stack to build the reversed string
    string ans = "";
    while (!s.empty()) {
        char ch = s.top();
        ans.push_back(ch);
        s.pop();
    }

    return ans;
}

int main() {
    string str1 = "pratik";
    cout << "Original String: " << str1 << endl;
    cout << "Reversed String: " << reverseStringUsingStack(str1) << endl;

    string str2 = "singh";
    cout << "\nOriginal String: " << str2 << endl;
    cout << "Reversed String: " << reverseStringUsingStack(str2) << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original String: pratik
Reversed String: kitarp

Original String: singh
Reversed String: hgnis
*/