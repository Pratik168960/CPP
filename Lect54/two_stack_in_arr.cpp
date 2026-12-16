/*
LECTURE 54 (PART 2): TWO STACKS IN AN ARRAY

THE GOAL:
- Implement two independent stacks (Stack 1 and Stack 2) using
  a single array of size 's', supporting push1, push2, pop1, and pop2
  with optimal space utilization.

THE APPROACH (Opposite-Ends Two-Pointer Strategy):
- Why Not Split the Array in Half (s/2 each)?
  Splitting statically wastes memory if one stack grows large while
  the other remains empty.
- Optimal Design:
  1. Stack 1 starts from the LEFT end (top1 = -1) and grows rightward (top1++).
  2. Stack 2 starts from the RIGHT end (top2 = s) and grows leftward (top2--).
  3. Empty space exists as long as (top2 - top1 > 1).
- Operations:
  - push1(num): If (top2 - top1 > 1), increment top1 and set arr[top1] = num.
  - push2(num): If (top2 - top1 > 1), decrement top2 and set arr[top2] = num.
  - pop1():     If (top1 >= 0), save ans = arr[top1], decrement top1, return ans;
                otherwise return -1.
  - pop2():     If (top2 < size), save ans = arr[top2], increment top2, return ans;
                otherwise return -1.

COMPLEXITY:
- Time Complexity:  O(1) for all four operations (push1, push2, pop1, pop2).
- Space Complexity: O(S) — uses a single array of size S with zero wasted slots.
*/

#include <iostream>

using namespace std;

class TwoStack {
    int* arr;
    int top1;
    int top2;
    int size;

public:
    // Initialize TwoStack with total array capacity 's'
    TwoStack(int s) {
        this->size = s;
        top1 = -1;
        top2 = s;
        arr = new int[s];
    }

    // Destructor to free dynamically allocated memory
    ~TwoStack() {
        delete[] arr;
    }

    // Push element into Stack 1 (grows left to right)
    void push1(int num) {
        // Check if at least one empty space is available between top1 and top2
        if (top2 - top1 > 1) {
            top1++;
            arr[top1] = num;
        } else {
            cout << "Stack 1 OverFlow (Array Full)" << endl;
        }
    }

    // Push element into Stack 2 (grows right to left)
    void push2(int num) {
        // Check if at least one empty space is available between top1 and top2
        if (top2 - top1 > 1) {
            top2--;
            arr[top2] = num;
        } else {
            cout << "Stack 2 OverFlow (Array Full)" << endl;
        }
    }

    // Pop from Stack 1 and return popped element (-1 if empty)
    int pop1() {
        if (top1 >= 0) {
            int ans = arr[top1];
            top1--;
            return ans;
        } else {
            return -1;
        }
    }

    // Pop from Stack 2 and return popped element (-1 if empty)
    int pop2() {
        if (top2 < size) {
            int ans = arr[top2];
            top2++;
            return ans;
        } else {
            return -1;
        }
    }
};

int main() {
    // Create TwoStack with total capacity 5
    TwoStack ts(5);

    // Push 3 elements into Stack 1 and 2 elements into Stack 2 (fills all 5 slots)
    ts.push1(10);
    ts.push1(20);
    ts.push1(30);

    ts.push2(100);
    ts.push2(200);

    // Attempt to push when array is completely full
    ts.push1(40);

    cout << "Popped from Stack 1: " << ts.pop1() << endl; // 30
    cout << "Popped from Stack 2: " << ts.pop2() << endl; // 200
    cout << "Popped from Stack 1: " << ts.pop1() << endl; // 20
    cout << "Popped from Stack 1: " << ts.pop1() << endl; // 10
    cout << "Popped from Stack 1 (Empty): " << ts.pop1() << endl; // -1
    cout << "Popped from Stack 2: " << ts.pop2() << endl; // 100
    cout << "Popped from Stack 2 (Empty): " << ts.pop2() << endl; // -1

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Stack 1 OverFlow (Array Full)
Popped from Stack 1: 30
Popped from Stack 2: 200
Popped from Stack 1: 20
Popped from Stack 1: 10
Popped from Stack 1 (Empty): -1
Popped from Stack 2: 100
Popped from Stack 2 (Empty): -1
*/