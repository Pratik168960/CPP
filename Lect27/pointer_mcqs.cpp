/*
LECTURE 27: POINTER MCQS (ALL 21 QUESTIONS)

THE GOAL:
- Cover every single pointer MCQ taught in Lecture 27 in exact order.
- Master output prediction across basic pointers, null pointers, floats,
  sizeof, arrays, Symbol Table errors, char arrays, functions, and double pointers.

THE APPROACH:
- Each MCQ is isolated in its own scope block { ... } so variable names
  like 'first', 'p', and 'arr' do not clash.
- Runtime crash (MCQ 4: Null Pointer dereference) and compile-time error
  (MCQ 13: modifying array name in Symbol Table) are safely commented out
  with explanations so the file compiles and runs cleanly.
- Key rules tested:
  1. Copying a pointer (q = p) shares the same address.
  2. (*p)++ uses old value first then increments; ++(*p) increments first.
  3. Dereferencing a Null Pointer (int *p = 0; *p = val) causes Segmentation Fault.
  4. sizeof(arr) = total array bytes; sizeof(ptr) = 8 bytes (on 64-bit systems).
  5. arr, &arr, and &arr[0] all give the same base address; p[i] == *(p + i).
  6. arr++ is illegal because Symbol Table entries cannot be reassigned.
  7. cout on char* prints characters until '\0' instead of printing the address.
  8. Double pointers (**q) directly access/update the original variable across scopes.

COMPLEXITY:
- Time Complexity: O(1) for every pointer operation.
- Space Complexity: O(1) auxiliary space.
*/

#include <iostream>

using namespace std;

// Helper function for MCQ 18
void update(int* p) {
    *p = (*p) * 2;
}

// Helper function for MCQ 21
void increment(int** p) {
    ++(**p);
}

int main() {
    // --- MCQ 1: Basic Pointer Modification ---
    {
        int first = 8;
        int second = 18;
        int* ptr = &second;
        *ptr = 9; // Modifies 'second' from 18 to 9
        cout << "MCQ 1:  " << first << " " << second << endl; // Output: 8 9
    }

    // --- MCQ 2: Copying a Pointer ---
    {
        int first = 8;
        int* p = &first;
        int* q = p; // Both p and q point to 'first'
        (*q)++;     // Increments 'first' to 9
        cout << "MCQ 2:  " << first << endl; // Output: 9
    }

    // --- MCQ 3: Post-Increment with Dereference ---
    {
        int first = 8;
        int* p = &first;
        // (*p)++ prints 8 first, then increments 'first' to 9
        cout << "MCQ 3:  " << (*p)++ << " ";
        cout << first << endl; // Output: 8 9
    }

    // --- MCQ 4: Null Pointer Dereference Trap ---
    {
        int* p = 0; // Null pointer
        int first = 110;
        // *p = first; // RUNTIME ERROR: Segmentation Fault! Cannot write to address 0.
        p = &first;    // Correct way to initialize a null pointer later
        cout << "MCQ 4:  Segmentation Fault if (*p = first) | Fixed *p = " << *p << endl;
    }

    // --- MCQ 5: Value Assignment & Arithmetic via Pointer ---
    {
        int first = 8;
        int second = 11;
        int* third = &second;
        first = *third;       // first becomes 11
        *third = *third + 2;  // second becomes 13
        cout << "MCQ 5:  " << first << " " << second << endl; // Output: 11 13
    }

    // --- MCQ 6: Float Pointer Modification ---
    {
        float f = 12.5;
        float p = 21.5;
        float* ptr = &f;
        (*ptr)++;  // f becomes 13.5
        *ptr = p;  // f becomes 21.5
        cout << "MCQ 6:  " << *ptr << " " << f << " " << p << endl; // Output: 21.5 21.5 21.5
    }

    // --- MCQ 7: sizeof Array vs sizeof Pointer ---
    {
        int arr[5];
        int* ptr;
        // arr = 5 * 4 = 20 bytes | ptr = 8 bytes (64-bit) or 4 bytes (32-bit)
        cout << "MCQ 7:  " << sizeof(arr) << " " << sizeof(ptr) << endl; // Output: 20 8
    }

    // --- MCQ 8: Dereferencing Array Name & Offset ---
    {
        int arr[] = {11, 21, 13, 14};
        cout << "MCQ 8:  " << *(arr) << " " << *(arr + 1) << endl; // Output: 11 21
    }

    // --- MCQ 9: Array Name vs Address of Array ---
    {
        int arr[6] = {11, 12, 31};
        // arr, &arr, and &arr[0] all print the exact same base address
        cout << "MCQ 9:  " << arr << " " << &arr << endl;
    }

    // --- MCQ 10: Array Base Address + 1 ---
    {
        int arr[6] = {11, 21, 13};
        // Prints address of arr[1] (base address + 4 bytes)
        cout << "MCQ 10: " << (arr + 1) << endl;
    }

    // --- MCQ 11: Pointer Indexing p[2] ---
    {
        int arr[6] = {11, 21, 31};
        int* p = arr;
        // p[2] internally resolves to *(p + 2)
        cout << "MCQ 11: " << p[2] << endl; // Output: 31
    }

    // --- MCQ 12: Dereferencing Base & +3 Offset ---
    {
        int arr[] = {11, 12, 13, 14, 15};
        cout << "MCQ 12: " << *(arr) << " " << *(arr + 3) << endl; // Output: 11 14
    }

    // --- MCQ 13: Symbol Table Error (arr++) ---
    {
        int arr[] = {11, 21, 31, 41};
        // int *ptr = arr++; // COMPILE ERROR: Cannot modify array name in Symbol Table!
        int* ptr = arr;
        ptr++; // Valid: Moving a standalone pointer is allowed
        cout << "MCQ 13: Compile Error on (arr++) | Valid ptr++ gives " << *ptr << endl;
    }

    // --- MCQ 14: Character Increment via Variable ---
    {
        char ch = 'a';
        char* ptr = &ch;
        ch++; // 'a' becomes 'b'
        cout << "MCQ 14: " << *ptr << endl; // Output: b
    }

    // --- MCQ 15: Char Array Pointer Printing ---
    {
        char arr[] = "abcde";
        char* p = &arr[0];
        // cout prints entire string until '\0', NOT the address
        cout << "MCQ 15: " << p << endl; // Output: abcde
    }

    // --- MCQ 16: Char Array Pointer Shift (p++) ---
    {
        char arr[] = "abcde";
        char* p = &arr[0];
        p++; // Shifts pointer from 'a' to 'b'
        cout << "MCQ 16: " << p << endl; // Output: bcde
    }

    // --- MCQ 17: Char Array vs Pointer Indexing ---
    {
        char str[] = "babbar";
        char* p = str;
        cout << "MCQ 17: " << str[0] << " " << p[0] << endl; // Output: b b
    }

    // --- MCQ 18: Passing Single Pointer to Function ---
    {
        int i = 10;
        update(&i); // Doubles the value at address of i
        cout << "MCQ 18: " << i << endl; // Output: 20
    }

    // --- MCQ 19: Double Pointer Post-Increment + Addition ---
    {
        int first = 110;
        int* p = &first;
        int** q = &p;
        // Post-increment: uses 110 + 9 = 119 for second, then increments first to 111
        int second = (**q)++ + 9;
        cout << "MCQ 19: " << first << " " << second << endl; // Output: 111 119
    }

    // --- MCQ 20: Double Pointer Chaining (Pre-Increment) ---
    {
        int first = 100;
        int* p = &first;
        int** q = &p;
        int second = ++(**q); // Pre-increment: first becomes 101, second = 101
        int* r = *q;          // *q is 'p' (&first), so r also points to 'first'
        ++(*r);               // Increments 'first' from 101 to 102
        cout << "MCQ 20: " << first << " " << second << endl; // Output: 102 101
    }

    // --- MCQ 21: Passing Double Pointer to Function ---
    {
        int num = 110;
        int* ptr = &num;
        increment(&ptr); // Passes address of ptr, increments num via ++(**p)
        cout << "MCQ 21: " << num << endl; // Output: 111
    }

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT (Addresses in MCQ 9 & 10 vary):
MCQ 1:  8 9
MCQ 2:  9
MCQ 3:  8 9
MCQ 4:  Segmentation Fault if (*p = first) | Fixed *p = 110
MCQ 5:  11 13
MCQ 6:  21.5 21.5 21.5
MCQ 7:  20 8
MCQ 8:  11 21
MCQ 9:  0x7ffee4b5c990 0x7ffee4b5c990
MCQ 10: 0x7ffee4b5c994
MCQ 11: 31
MCQ 12: 11 14
MCQ 13: Compile Error on (arr++) | Valid ptr++ gives 21
MCQ 14: b
MCQ 15: abcde
MCQ 16: bcde
MCQ 17: b b
MCQ 18: 20
MCQ 19: 111 119
MCQ 20: 102 101
MCQ 21: 111
*/