/*
LECTURE 32: RECURSION - SAY DIGITS

THE GOAL:
- Convert a given positive integer (e.g., 412) into its
  spoken digit words in the exact order (e.g., "four one two").
- Demonstrate why Head Recursion is needed when digits are
  extracted from right to left using modulo (% 10).

THE APPROACH:
- Create a mapping array:
  string arr[10] = {"zero", "one", "two", ..., "nine"};
- Base Case:
  if (n == 0) return;  --> Stops when all digits are processed.
- Processing (Extract last digit):
  int digit = n % 10;
  n = n / 10;
- Recursive Call (Head Recursion):
  1. Call sayDigit(n, arr) FIRST to process the remaining left digits.
  2. Print arr[digit] AFTER the recursive call returns (during stack unwinding).
- Call Stack Trace for n = 412:
  Calls:     sayDigit(412) [d=2] -> sayDigit(41) [d=1] -> sayDigit(4) [d=4] -> sayDigit(0) [returns]
  Unwinding: prints "four " -> prints "one " -> prints "two "

HOMEWORK:
- Draw the complete Recursion Tree and Function Call Stack for n = 412.

COMPLEXITY:
- Time Complexity: O(log10 N) — proportional to the number of digits in N.
- Space Complexity: O(log10 N) for the Call Stack frames (one frame per digit).
*/

#include <iostream>
#include <string>

using namespace std;

void sayDigit(int n, string arr[]) {
    // Base Case: No digits left to process
    if (n == 0) {
        return;
    }

    // Processing: Extract the rightmost digit and reduce n
    int digit = n % 10;
    n = n / 10;

    // Recursive Call FIRST (Head Recursion ensures left-to-right output)
    sayDigit(n, arr);

    // Print while unwinding from the Base Case
    cout << arr[digit] << " ";
}

int main() {
    string arr[10] = {
        "zero", "one", "two", "three", "four",
        "five", "six", "seven", "eight", "nine"
    };

    int n;
    cout << "Enter a number: ";
    cin >> n;

    cout << "\nOutput: ";
    if (n == 0) {
        cout << arr[0];
    } else {
        sayDigit(n, arr);
    }
    cout << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter a number: 412

Output: four one two
*/