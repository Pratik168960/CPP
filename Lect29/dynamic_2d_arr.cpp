/*
LECTURE 29: DYNAMIC MEMORY ALLOCATION OF 2D ARRAYS

THE GOAL:
- Create a 2D array dynamically in Heap memory at runtime for both
  square (n x n) and rectangular (row x col) dimensions.
- Take input, print the 2D array, and safely release all Heap memory
  in the correct order to prevent memory leaks.

THE APPROACH:
- Step 1 (Array of Pointers):
  int** arr = new int*[row];
  - Allocates an array of 'row' pointers (each of type int*) in Heap.
  - 'arr' (double pointer) in Stack stores the base address of this pointer array.
- Step 2 (Allocate Columns for Each Row):
  for (int i = 0; i < row; i++)
      arr[i] = new int[col];
  - Each pointer arr[i] now points to its own 1D array of 'col' integers in Heap.
- Step 3 (Input & Output):
  - Access elements normally using arr[i][j] via nested loops.
- Step 4 (Memory Cleanup - Reverse Order):
  1. First, delete each individual row array:
     for (int i = 0; i < row; i++) delete[] arr[i];
  2. Then, delete the array of row pointers:
     delete[] arr;
  - Deleting 'arr' first would lose references to all row arrays (Memory Leak!).

HOMEWORK TOPIC:
- Jagged Array (a 2D dynamic array where each row has a different number of columns).

COMPLEXITY:
- Time Complexity: O(row * col) for allocation, input, output, and cleanup.
- Space Complexity: O(row * col) in Heap memory (plus O(row) for row pointers).
*/

#include <iostream>

using namespace std;

int main() {
    int row, col;
    cout << "Enter number of rows: ";
    cin >> row;
    cout << "Enter number of columns: ";
    cin >> col;

    // --- 1. CREATING A 2D ARRAY DYNAMICALLY ---
    // Allocate array of int* pointers (one for each row)
    int** arr = new int*[row];

    // Allocate a 1D array of 'col' integers for each row
    for (int i = 0; i < row; i++) {
        arr[i] = new int[col];
    }

    // --- 2. TAKING INPUT ---
    cout << "Enter " << row * col << " elements:" << endl;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            cin >> arr[i][j];
        }
    }

    // --- 3. PRINTING OUTPUT ---
    cout << "\n--- 2D DYNAMIC ARRAY ---" << endl;
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }

    // --- 4. RELEASING MEMORY (ALWAYS FREE ROWS FIRST!) ---
    for (int i = 0; i < row; i++) {
        delete[] arr[i];
    }
    delete[] arr;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Enter number of rows: 3
Enter number of columns: 4
Enter 12 elements:
1 2 3 4
5 6 7 8
9 10 11 12

--- 2D DYNAMIC ARRAY ---
1 2 3 4
5 6 7 8
9 10 11 12
*/