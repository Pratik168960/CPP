/*
LECTURE 30: DEFAULT ARGUMENTS

THE GOAL:
- Make specific function parameters optional using Default Arguments.
- Understand the mandatory Right-to-Left rule for assigning default values.

THE APPROACH:
- Define print(int arr[], int n, int start = 0):
  - 'start' is optional with a default value of 0.
  - Calling print(arr, size) omits 'start', so it defaults to 0 (prints full array).
  - Calling print(arr, size, 2) passes 'start = 2', overriding the default
    (prints from index 2 to the end).
- Rightmost Rule:
  - Always assign default values from right to left.
  - VALID:   void print(int arr[], int n = 5, int start = 0)
  - INVALID: void print(int arr[], int n = 5, int start) -> Compile Error!

HOMEWORK TOPIC:
- Constant Variables ('const' keyword) in C++.

COMPLEXITY:
- Time Complexity: O(N) to traverse and print the array elements.
- Space Complexity: O(1) auxiliary space.
*/

#include <iostream>

using namespace std;

// 'start' is a default argument (optional for the caller)
void print(int arr[], int n, int start = 0) {
    for (int i = start; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

/*
// INVALID EXAMPLE (Compile Error: default argument missing for parameter 'start')
void printInvalid(int arr[], int n = 5, int start) {
    // Default arguments MUST start from the rightmost parameter
}
*/

int main() {
    int arr[5] = {1, 4, 7, 8, 9};
    int size = 5;

    cout << "--- WITHOUT PASSING 'start' (Uses default = 0) ---" << endl;
    print(arr, size);

    cout << "\n--- PASSING 'start = 2' (Overrides default) ---" << endl;
    print(arr, size, 2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- WITHOUT PASSING 'start' (Uses default = 0) ---
1 4 7 8 9

--- PASSING 'start = 2' (Overrides default) ---
7 8 9
*/