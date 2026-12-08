/*
LECTURE 34: RECURSION WITH STRINGS - REVERSE A STRING

THE GOAL:
- Reverse a given string in-place using Recursion instead
  of a two-pointer while loop.
- Understand why Pass by Reference (string& str) is mandatory
  for modifying the original string in main().

THE APPROACH:
- Maintain two indices: i = 0 (start) and j = str.length() - 1 (end).
- Base Case:
  if (i > j) return;  --> All character pairs have been swapped.
- Solve 1 Case:
  swap(str[i], str[j]);
  i++;
  j--;
- Recursive Call:
  reverse(str, i, j); --> Let recursion reverse the remaining inner substring.
- Trace for str = "abcde":
  Call 1 (i=0, j=4): swap 'a' & 'e' -> "ebcda"
  Call 2 (i=1, j=3): swap 'b' & 'd' -> "edcba"
  Call 3 (i=2, j=2): swap 'c' & 'c' -> "edcba"
  Call 4 (i=3, j=1): i > j -> Base Case hit, returns!

HOMEWORK:
- Optimize the function to use only a single pointer 'i' instead of both 'i' and 'j'.

COMPLEXITY:
- Time Complexity: O(N) — performs N/2 swaps across N/2 recursive calls.
- Space Complexity: O(N) — due to N/2 stack frames on the Call Stack.
*/

#include <iostream>
#include <string>

using namespace std;

// Pass by Reference (string& str) so changes reflect in main()
void reverse(string& str, int i, int j) {
    cout << "Call received for str: " << str << " (i=" << i << ", j=" << j << ")" << endl;

    // Base Case
    if (i > j) {
        return;
    }

    // Solve 1 Case: Swap boundary characters and move pointers inward
    swap(str[i], str[j]);
    i++;
    j--;

    // Recursive Call
    reverse(str, i, j);
}

int main() {
    string name = "abcde";
    cout << "Original string: " << name << endl << endl;

    reverse(name, 0, name.length() - 1);

    cout << "\nReversed string: " << name << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original string: abcde

Call received for str: abcde (i=0, j=4)
Call received for str: ebcda (i=1, j=3)
Call received for str: edcba (i=2, j=2)
Call received for str: edcba (i=3, j=1)

Reversed string: edcba
*/