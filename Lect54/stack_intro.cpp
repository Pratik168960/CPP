/*
LECTURE 54 (PART 1): INTRODUCTION TO STACKS (STL + ARRAY)

THE GOAL:
- Understand the Stack data structure and its LIFO (Last In,
  First Out) principle.
- Practice standard C++ STL stack operations (push, pop, top,
  empty, size).
- Implement a custom 'Stack' class from scratch using a dynamic
  array with Overflow and Underflow handling.

THE APPROACH (Array-Based Stack Implementation):
- Data Members:
  1. int* arr -> dynamically allocated array of capacity 'size'
  2. int top  -> tracks index of the topmost element (initialized to -1)
  3. int size -> maximum capacity of the stack
- Operations:
  1. push(element):
     - Check if at least one empty slot exists: (size - top > 1).
     - If yes: increment 'top' and store arr[top] = element.
     - Else: print "Stack OverFlow".
  2. pop():
     - Check if stack is non-empty: (top >= 0).
     - If yes: decrement 'top'.
     - Else: print "Stack UnderFlow".
  3. peek():
     - If (top >= 0): return arr[top].
     - Else: print "Stack is Empty" and return -1.
  4. isEmpty():
     - Return true if (top == -1), otherwise return false.

COMPLEXITY:
- Time Complexity:  O(1) for push(), pop(), peek(), and isEmpty().
- Space Complexity: O(N) where N is the capacity of the stack array.
*/

#include <iostream>
#include <stack>

using namespace std;

// ========================================================
// CUSTOM STACK CLASS USING ARRAY
// ========================================================
class Stack {
public:
    int* arr;
    int top;
    int size;

    // Constructor: Allocates memory and initializes top to -1
    Stack(int size) {
        this->size = size;
        arr = new int[size];
        top = -1;
    }

    // Destructor: Frees dynamically allocated array memory
    ~Stack() {
        delete[] arr;
    }

    // Insert an element onto the top of the stack
    void push(int element) {
        if (size - top > 1) {
            top++;
            arr[top] = element;
        } else {
            cout << "Stack OverFlow" << endl;
        }
    }

    // Remove the topmost element from the stack
    void pop() {
        if (top >= 0) {
            top--;
        } else {
            cout << "Stack UnderFlow" << endl;
        }
    }

    // Return the topmost element without removing it
    int peek() {
        if (top >= 0) {
            return arr[top];
        } else {
            cout << "Stack is Empty" << endl;
            return -1;
        }
    }

    // Check whether the stack is empty
    bool isEmpty() {
        if (top == -1) {
            return true;
        } else {
            return false;
        }
    }
};

// ========================================================
// DEMONSTRATION OF C++ STL STACK
// ========================================================
void demonstrateSTLStack() {
    cout << "=== 1. C++ STL Stack Demo ===" << endl;

    // Creation of stack
    stack<int> s;

    // Push operation
    s.push(2);
    s.push(3);

    // Pop operation (removes 3 because of LIFO order)
    s.pop();

    cout << "Printing top element: " << s.top() << endl;

    if (s.empty()) {
        cout << "Stack is empty" << endl;
    } else {
        cout << "Stack is not empty" << endl;
    }

    cout << "Size of stack is: " << s.size() << endl;
}

int main() {
    // Part A: C++ STL Stack
    demonstrateSTLStack();

    // Part B: Custom Array-Based Stack Implementation
    cout << "\n=== 2. Custom Stack Class (Array Implementation) ===" << endl;
    Stack st(5);

    st.push(22);
    st.push(43);
    st.push(44);

    cout << "Top element: " << st.peek() << endl;

    st.pop();
    cout << "Top after 1st pop: " << st.peek() << endl;

    st.pop();
    cout << "Top after 2nd pop: " << st.peek() << endl;

    st.pop();
    cout << "Top after 3rd pop: " << st.peek() << endl;

    if (st.isEmpty()) {
        cout << "Stack is Empty" << endl;
    } else {
        cout << "Stack is not Empty" << endl;
    }

    // Test Stack Overflow condition (capacity is 5, pushing 6 elements)
    cout << "\n--- Testing Stack Overflow ---" << endl;
    st.push(22);
    st.push(43);
    st.push(44);
    st.push(43);
    st.push(44);
    st.push(43); // 6th element -> triggers Stack OverFlow

    cout << "Top element at full capacity: " << st.peek() << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. C++ STL Stack Demo ===
Printing top element: 2
Stack is not empty
Size of stack is: 1

=== 2. Custom Stack Class (Array Implementation) ===
Top element: 44
Top after 1st pop: 43
Top after 2nd pop: 22
Stack is Empty
Top after 3rd pop: -1
Stack is Empty

--- Testing Stack Overflow ---
Stack OverFlow
Top element at full capacity: 44
*/