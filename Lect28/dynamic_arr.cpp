/*
LECTURE 28: STATIC VS DYNAMIC MEMORY ALLOCATION (1D)

THE GOAL:
- Understand Stack (Static) vs Heap (Dynamic) memory.
- Learn why 'int arr[n]' at runtime is bad practice.
- Create variable-size 1D arrays safely in Heap using 'new'.
- Prevent memory leaks by manually freeing Heap memory with 'delete' / 'delete[]'.

THE APPROACH:
- Single dynamic variable:
  char* ch = new char;
  - 'new char' allocates 1 byte in Heap and returns its address.
  - 'char* ch' takes 8 bytes in Stack (64-bit) to store that address.
  - Total memory = 8 + 1 = 9 bytes.
- Variable-size 1D array:
  int* arr = new int[n];
  - Allocates (n * 4) bytes in Heap + 8 bytes for pointer in Stack.
  - Access elements normally via arr[i], which internally resolves to *(arr + i).
- Memory Cleanup (Crucial):
  - Stack memory is freed automatically when scope ends.
  - Heap memory MUST be freed manually using 'delete' (single) or 'delete[]' (array).

HOMEWORK TOPICS MENTIONED IN LECTURE:
1. Void Pointer (void*)
2. Address Typecasting

COMPLEXITY:
- Time Complexity: O(N) for taking input and calculating the sum of N elements.
- Space Complexity: O(N) in Heap memory for the dynamic array of size N.
*/

#include <iostream>

using namespace std;

// Function to calculate sum of a dynamic array (arr decays to int*)
int getSum(int* arr, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i]; // Internally *(arr + i)
    }
    return sum;
}

int main() {
    // --- 1. SINGLE VARIABLE DYNAMIC ALLOCATION ---
    char* ch = new char; // 1 byte in Heap, 8 bytes pointer in Stack
    *ch = 'A';

    cout << "--- SINGLE DYNAMIC VARIABLE ---" << endl;
    cout << "Value at *ch: " << *ch << endl;
    cout << "Size of char (*ch): " << sizeof(*ch) << " byte" << endl;
    cout << "Size of pointer (ch): " << sizeof(ch) << " bytes" << endl;

    // Free single dynamic variable
    delete ch;

    // --- 2. VARIABLE-SIZE 1D ARRAY IN HEAP ---
    int n;
    cout << "\n--- DYNAMIC 1D ARRAY ---" << endl;
    cout << "Enter the size of the array: ";
    cin >> n;

    // Safe way to create a variable-size array at runtime
    int* arr = new int[n];

    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int ans = getSum(arr, n);
    cout << "Sum of array elements: " << ans << endl;

    // Free dynamic array memory to prevent memory leak
    delete[] arr;

    /*
    --- MEMORY LEAK DANGER DEMO (DO NOT RUN) ---
    Case 1 (Static - Safe):
        while (true) {
            int i = 5; // Freed automatically at end of each iteration
        }

    Case 2 (Dynamic - Crashes Program):
        while (true) {
            int* ptr = new int; // Pointer dies, but 4 bytes in Heap leak every loop!
        }
    */

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- SINGLE DYNAMIC VARIABLE ---
Value at *ch: A
Size of char (*ch): 1 byte
Size of pointer (ch): 8 bytes

--- DYNAMIC 1D ARRAY ---
Enter the size of the array: 5
Enter 5 elements: 1 2 3 4 5
Sum of array elements: 15
*/