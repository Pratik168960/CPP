/*
LECTURE 59: DESIGN SPECIAL STACK (GET MIN IN O(1) TIME
& O(1) EXTRA SPACE)

THE GOAL:
- Design a 'SpecialStack' supporting all 5 operations in O(1) time
  and O(1) extra space:
  1. push(int data) -> Insert 'data' into the stack.
  2. pop()          -> Remove and return the top element (-1 if empty).
  3. top()          -> Return the top element without removing it (-1 if empty).
  4. isEmpty()      -> Return true if empty, false otherwise.
  5. getMin()       -> Return the minimum element currently in the stack (-1 if empty).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Extra Min Stack (O(1) Time | O(N) Extra Space)
  2. Approach 2: Mathematical Encoding with a single 'mini' variable
                 (O(1) Time | O(1) Extra Space)

THE APPROACH:
- Approach 1 (Extra Stack):
  1. Maintain a second stack 'minStack' alongside 's'.
  2. On push(data): push 'data' to 's' and push min(data, minStack.top())
     to 'minStack'.
  3. On pop(): pop from both stacks and return the popped value of 's'.
  4. On getMin(): simply return minStack.top().

- Approach 2 (Optimal Encoding - O(1) Extra Space):
  Maintain a single stack 's' and one variable 'mini'.
  (Using 'long long' internally prevents 32-bit signed integer overflow
   when extreme values like INT_MIN / INT_MAX are pushed.)

  1. push(data):
     - If stack is empty: push 'data' directly and set mini = data.
     - Else if data < mini (new minimum):
         long long val = 2LL * data - mini;
         s.push(val);
         mini = data;
     - Else (data >= mini):
         s.push(data);

  2. pop():
     - If stack is empty: return -1.
     - Read curr = s.top(); s.pop();
     - If curr >= mini: normal value -> return (int)curr.
     - Else (curr < mini -> encoded value):
         int prevMin = (int)mini;               // Actual value that was pushed
         long long val = 2LL * mini - curr;     // Recover previous minimum
         mini = val;
         return prevMin;

  3. top():
     - If stack is empty: return -1.
     - Read curr = s.top().
     - If curr < mini: stack holds encoded value -> return (int)mini.
     - Else: return (int)curr.

  4. isEmpty(): return s.empty().
  5. getMin():  if s.empty() return -1; else return (int)mini.

MATHEMATICAL PROOF:
- When pushing x < prevMin:
    encoded = 2*x - prevMin
    Since x < prevMin => (x - prevMin) < 0 => (2*x - prevMin) < x = newMini.
    So (encoded < mini) reliably flags every minimum update on the stack!
- When popping that encoded slot:
    2*newMini - encoded = 2*x - (2*x - prevMin) = prevMin.
    Thus the previous minimum is recovered exactly in O(1) time and O(1) space.

TRACE EXAMPLE (Video Sequence: 5, 3, 8, 2, 4):
- push(5): s = [5]             | mini = 5
- push(3): 3 < 5 -> 2*3-5 = 1  | s = [5, 1]          | mini = 3
- push(8): 8 >= 3              | s = [5, 1, 8]       | mini = 3
- push(2): 2 < 3 -> 2*2-3 = 1  | s = [5, 1, 8, 1]    | mini = 2
- push(4): 4 >= 2              | s = [5, 1, 8, 1, 4] | mini = 2
- pop():   4 >= 2 -> returns 4 | s = [5, 1, 8, 1]    | mini = 2
- pop():   1 < 2  -> 2*2-1 = 3 | returns 2           | s = [5, 1, 8] | mini = 3
- pop():   8 >= 3 -> returns 8 | s = [5, 1]          | mini = 3
- pop():   1 < 3  -> 2*3-1 = 5 | returns 3           | s = [5]       | mini = 5
- pop():   5 >= 5 -> returns 5 | s = []              | getMin() = -1

HOMEWORK FROM VIDEO:
- Solve the remaining Stack practice problems from Love Babbar's DSA Sheet
  before starting the Queue module (Lecture 60).

COMPLEXITY:
- Approach 1 (Extra Min Stack):
  * Time: O(1) for push(), pop(), top(), isEmpty(), getMin()
  * Extra Space: O(N) for 'minStack'
- Approach 2 (Mathematical Encoding):
  * Time: O(1) for push(), pop(), top(), isEmpty(), getMin()
  * Extra Space: O(1) (only a single 'mini' variable)
*/

#include <algorithm>
#include <climits>
#include <iostream>
#include <stack>

using namespace std;

// ========================================================
// APPROACH 1: USING EXTRA MIN STACK (O(1) Time | O(N) Extra Space)
// ========================================================
class SpecialStackExtraSpace {
    stack<int> s;
    stack<int> minStack;

public:
    void push(int data) {
        s.push(data);
        if (minStack.empty()) {
            minStack.push(data);
        } else {
            minStack.push(min(minStack.top(), data));
        }
    }

    int pop() {
        if (s.empty()) {
            return -1;
        }
        int val = s.top();
        s.pop();
        minStack.pop();
        return val;
    }

    int top() {
        if (s.empty()) {
            return -1;
        }
        return s.top();
    }

    bool isEmpty() {
        return s.empty();
    }

    int getMin() {
        if (minStack.empty()) {
            return -1;
        }
        return minStack.top();
    }
};

// ========================================================
// APPROACH 2: OPTIMAL ENCODING (O(1) Time | O(1) Extra Space)
// ========================================================
class SpecialStack {
    // 'long long' avoids 32-bit overflow during (2 * data - mini)
    stack<long long> s;
    long long mini;

public:
    SpecialStack() {
        mini = LLONG_MAX;
    }

    void push(int data) {
        // For the first element, push normally and initialize mini
        if (s.empty()) {
            s.push(data);
            mini = data;
        } else {
            if (data < mini) {
                // Encode value so that (val < new mini) acts as a recovery flag
                long long val = 2LL * data - mini;
                s.push(val);
                mini = data;
            } else {
                s.push(data);
            }
        }
    }

    int pop() {
        if (s.empty()) {
            return -1;
        }

        long long curr = s.top();
        s.pop();

        // Normal (unencoded) element
        if (curr >= mini) {
            return (int)curr;
        } else {
            // Encoded element -> recover previous minimum before returning actual top
            int prevMin = (int)mini;
            long long val = 2LL * mini - curr;
            mini = val;
            return prevMin;
        }
    }

    int top() {
        if (s.empty()) {
            return -1;
        }

        long long curr = s.top();
        // If curr < mini, the stack holds an encoded value; real top is 'mini'
        if (curr < mini) {
            return (int)mini;
        } else {
            return (int)curr;
        }
    }

    bool isEmpty() {
        return s.empty();
    }

    int getMin() {
        if (s.empty()) {
            return -1;
        }
        return (int)mini;
    }
};

int main() {
    // --------------------------------------------------------
    // TEST 1: Approach 1 (Extra Min Stack) on Video Sequence
    // --------------------------------------------------------
    cout << "=== Approach 1: Extra Min Stack (5, 3, 8, 2, 4) ===" << endl;
    SpecialStackExtraSpace st1;
    int seq[] = {5, 3, 8, 2, 4};

    for (int x : seq) {
        st1.push(x);
        cout << "Pushed " << x << " | Top: " << st1.top() << " | Min: " << st1.getMin() << endl;
    }

    cout << "\nPopping elements from Approach 1:" << endl;
    while (!st1.isEmpty()) {
        int popped = st1.pop();
        cout << "Popped: " << popped
             << " | New Top: " << st1.top()
             << " | New Min: " << st1.getMin() << endl;
    }

    // --------------------------------------------------------
    // TEST 2: Approach 2 (O(1) Space) on Video Sequence
    // --------------------------------------------------------
    cout << "\n=== Approach 2: Optimal O(1) Space (5, 3, 8, 2, 4) ===" << endl;
    SpecialStack st2;

    for (int x : seq) {
        st2.push(x);
        cout << "Pushed " << x << " | Top: " << st2.top() << " | Min: " << st2.getMin() << endl;
    }

    cout << "\nPopping elements from Approach 2:" << endl;
    while (!st2.isEmpty()) {
        int popped = st2.pop();
        cout << "Popped: " << popped
             << " | New Top: " << st2.top()
             << " | New Min: " << st2.getMin() << endl;
    }
    cout << "Pop on empty stack: " << st2.pop() << endl;

    // --------------------------------------------------------
    // TEST 3: Negative Numbers Edge Case (-2, -5, 0)
    // --------------------------------------------------------
    cout << "\n=== Test 3: Negative Numbers (-2, -5, 0) ===" << endl;
    SpecialStack stNeg;
    stNeg.push(-2);
    stNeg.push(-5);
    stNeg.push(0);
    cout << "Top: " << stNeg.top() << " | Min: " << stNeg.getMin() << endl;
    cout << "Popped: " << stNeg.pop() << " | New Min: " << stNeg.getMin() << endl;
    cout << "Popped: " << stNeg.pop() << " | New Min: " << stNeg.getMin() << endl;
    cout << "Popped: " << stNeg.pop() << " | Empty: " << (stNeg.isEmpty() ? "Yes" : "No") << endl;

    // --------------------------------------------------------
    // TEST 4: Duplicate Minimums Edge Case (3, 5, 3, 1, 1)
    // --------------------------------------------------------
    cout << "\n=== Test 4: Duplicate Minimums (3, 5, 3, 1, 1) ===" << endl;
    SpecialStack stDup;
    for (int x : {3, 5, 3, 1, 1}) {
        stDup.push(x);
    }
    cout << "Min: " << stDup.getMin() << endl;
    cout << "Popped: " << stDup.pop() << " | New Min: " << stDup.getMin() << endl;
    cout << "Popped: " << stDup.pop() << " | New Min: " << stDup.getMin() << endl;
    cout << "Popped: " << stDup.pop() << " | New Min: " << stDup.getMin() << endl;

    // --------------------------------------------------------
    // TEST 5: Integer Overflow Boundary (INT_MAX, INT_MIN)
    // --------------------------------------------------------
    cout << "\n=== Test 5: Overflow Boundary (INT_MAX, INT_MIN) ===" << endl;
    SpecialStack stLim;
    stLim.push(INT_MAX);
    stLim.push(INT_MIN);
    cout << "Top: " << stLim.top() << " | Min: " << stLim.getMin() << endl;
    cout << "Popped: " << stLim.pop()
         << " | New Top: " << stLim.top()
         << " | New Min: " << stLim.getMin() << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Approach 1: Extra Min Stack (5, 3, 8, 2, 4) ===
Pushed 5 | Top: 5 | Min: 5
Pushed 3 | Top: 3 | Min: 3
Pushed 8 | Top: 8 | Min: 3
Pushed 2 | Top: 2 | Min: 2
Pushed 4 | Top: 4 | Min: 2

Popping elements from Approach 1:
Popped: 4 | New Top: 2 | New Min: 2
Popped: 2 | New Top: 8 | New Min: 3
Popped: 8 | New Top: 3 | New Min: 3
Popped: 3 | New Top: 5 | New Min: 5
Popped: 5 | New Top: -1 | New Min: -1

=== Approach 2: Optimal O(1) Space (5, 3, 8, 2, 4) ===
Pushed 5 | Top: 5 | Min: 5
Pushed 3 | Top: 3 | Min: 3
Pushed 8 | Top: 8 | Min: 3
Pushed 2 | Top: 2 | Min: 2
Pushed 4 | Top: 4 | Min: 2

Popping elements from Approach 2:
Popped: 4 | New Top: 2 | New Min: 2
Popped: 2 | New Top: 8 | New Min: 3
Popped: 8 | New Top: 3 | New Min: 3
Popped: 3 | New Top: 5 | New Min: 5
Popped: 5 | New Top: -1 | New Min: -1
Pop on empty stack: -1

=== Test 3: Negative Numbers (-2, -5, 0) ===
Top: 0 | Min: -5
Popped: 0 | New Min: -5
Popped: -5 | New Min: -2
Popped: -2 | Empty: Yes

=== Test 4: Duplicate Minimums (3, 5, 3, 1, 1) ===
Min: 1
Popped: 1 | New Min: 1
Popped: 1 | New Min: 3
Popped: 3 | New Min: 3

=== Test 5: Overflow Boundary (INT_MAX, INT_MIN) ===
Top: -2147483648 | Min: -2147483648
Popped: -2147483648 | New Top: 2147483647 | New Min: 2147483647
*/