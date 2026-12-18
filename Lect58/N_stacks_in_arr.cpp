/*
LECTURE 58: "N" STACKS IN AN ARRAY (HARD)

THE GOAL:
- Implement N independent stacks inside a single array of size S,
  supporting:
  1. push(x, m): Push element 'x' into the m-th stack (1-based).
                 Return true on success, false on overflow.
  2. pop(m):     Pop and return the top element from the m-th stack.
                 Return -1 on underflow (if stack 'm' is empty).
- Implement BOTH approaches discussed in the lecture:
  1. Approach 1: Fixed Partitioning (shows why static S/N slices waste space)
  2. Approach 2: Optimal Free-List Design using arr[], top[], next[], and freespot
                 (O(1) Time for push/pop, zero wasted slots)

THE APPROACH (Approach 2 - Optimal):
- Data Structures:
  1. arr[S]   -> Stores actual stack elements.
  2. top[N]   -> Stores the index of the top element for each stack
                 (initialized to -1 for all N stacks).
  3. next[S]  -> Serves TWO purposes:
                 (a) If slot 'i' is FREE: next[i] stores the index of the
                     next free slot (free list chain: 0->1->2->...->S-1->-1).
                 (b) If slot 'i' is OCCUPIED: next[i] stores the index of the
                     previous element right below it in the same stack.
  4. freespot -> Stores the head index of the free list (initialized to 0).

- push(x, m) [Exact order matters!]:
  1. If (freespot == -1) -> array is full -> return false.
  2. int index = freespot;        // Grab the first available free slot
  3. freespot = next[index];      // Advance freespot BEFORE overwriting next[index]
  4. arr[index] = x;              // Insert element into the array
  5. next[index] = top[m - 1];    // Link to previous top BEFORE updating top[m - 1]
  6. top[m - 1] = index;          // Update top of stack 'm'
  7. return true;

- pop(m) [Exact reverse of push()!]:
  1. If (top[m - 1] == -1) -> stack 'm' is empty -> return -1.
  2. int index = top[m - 1];      // Get top index of stack 'm'
  3. top[m - 1] = next[index];    // Move top back to the previous element
  4. next[index] = freespot;      // Link freed slot back to the free list head
  5. freespot = index;            // Make this freed slot the new free list head
  6. return arr[index];           // Return the popped value

HOMEWORK FROM VIDEO:
- Manually dry-run pop() step by step alongside push() to verify how
  every freed index seamlessly rejoins the free list.
  (Try tracing steps 8-17 in main() below!)

TRACE EXAMPLE (N = 3, S = 6):
- Initial:
  arr      = [ _, _, _, _, _, _ ]
  top      = [ -1, -1, -1 ]
  next     = [ 1, 2, 3, 4, 5, -1 ]
  freespot = 0
- push(10, 1): index=0, freespot=1, arr[0]=10, next[0]=-1, top[0]=0
- push(20, 1): index=1, freespot=2, arr[1]=20, next[1]=0,  top[0]=1
- push(30, 2): index=2, freespot=3, arr[2]=30, next[2]=-1, top[1]=2
- After filling all 6 slots (10,20,30,40,50,60):
  freespot = -1 -> push(70, 1) returns false.
- pop(1): index=4, top[0]=next[4]=1, next[4]=-1, freespot=4 -> returns 50.
- Freed slot 4 is now instantly available to ANY of the 3 stacks!

COMPLEXITY:
- Time Complexity:
  * Constructor: O(S + N)
  * push(x, m):  O(1)
  * pop(m):      O(1)
- Space Complexity:
  * O(S + N) -> arr[S] + next[S] + top[N] = 2S + N
*/

#include <iostream>

using namespace std;

// ========================================================
// APPROACH 1: FIXED PARTITIONING (Demonstrates Space Wastage)
// ========================================================
class NStackFixedPartition {
    int* arr;
    int* top;
    int n;
    int s;
    int partSize;

public:
    NStackFixedPartition(int N, int S) {
        n = N;
        s = S;
        partSize = (n > 0) ? (s / n) : 0;

        arr = new int[s];
        top = new int[n];

        // Each stack 'i' gets the fixed range [i * partSize, (i + 1) * partSize - 1]
        for (int i = 0; i < n; i++) {
            top[i] = i * partSize - 1;
        }
    }

    ~NStackFixedPartition() {
        delete[] arr;
        delete[] top;
    }

    bool push(int x, int m) {
        if (m < 1 || m > n || partSize == 0) {
            return false;
        }

        int maxIndex = m * partSize - 1;
        if (top[m - 1] >= maxIndex) {
            // Fixed slice for stack 'm' is full (even if other slices are empty)
            return false;
        }

        top[m - 1]++;
        arr[top[m - 1]] = x;
        return true;
    }

    int pop(int m) {
        if (m < 1 || m > n || partSize == 0) {
            return -1;
        }

        int minIndex = (m - 1) * partSize;
        if (top[m - 1] < minIndex) {
            return -1;
        }

        int ans = arr[top[m - 1]];
        top[m - 1]--;
        return ans;
    }
};

// ========================================================
// APPROACH 2: OPTIMAL N-STACK USING FREE LIST (O(1) Time)
// ========================================================
class NStack {
    int* arr;
    int* top;
    int* next;

    int n;
    int s;
    int freespot;

public:
    // Initialize data structure for N stacks inside an array of size S
    NStack(int N, int S) {
        n = N;
        s = S;

        arr = new int[s];
        top = new int[n];
        next = new int[s];

        // Step 1: Initialize all stack tops to -1 (all stacks start empty)
        for (int i = 0; i < n; i++) {
            top[i] = -1;
        }

        // Step 2: Initialize next[] as a free list chain
        for (int i = 0; i < s; i++) {
            next[i] = i + 1;
        }

        // Update the last index to -1 to mark the end of the free list
        if (s > 0) {
            next[s - 1] = -1;
            freespot = 0;
        } else {
            freespot = -1;
        }
    }

    // Destructor: Free all dynamically allocated memory
    ~NStack() {
        delete[] arr;
        delete[] top;
        delete[] next;
    }

    // Pushes 'x' into the m-th stack (1-based). Returns true if pushed, false otherwise.
    bool push(int x, int m) {
        // Validate stack number edge case
        if (m < 1 || m > n) {
            return false;
        }

        // Check for stack overflow (no free slot left in the entire array)
        if (freespot == -1) {
            return false;
        }

        // Step 1: Find available index
        int index = freespot;

        // Step 2: Update freespot to the next free index in the chain
        freespot = next[index];

        // Step 3: Insert element into the array
        arr[index] = x;

        // Step 4: Link current slot to the previous top of stack 'm'
        next[index] = top[m - 1];

        // Step 5: Update top of stack 'm' to the newly inserted index
        top[m - 1] = index;

        return true;
    }

    // Pops top element from the m-th stack (1-based). Returns -1 if empty.
    int pop(int m) {
        // Validate stack number edge case
        if (m < 1 || m > n) {
            return -1;
        }

        // Check for stack underflow
        if (top[m - 1] == -1) {
            return -1;
        }

        // Exact reverse of push() steps:
        int index = top[m - 1];      // Get index of top element
        top[m - 1] = next[index];    // Move top down to the previous element
        next[index] = freespot;      // Connect freed slot to the front of free list
        freespot = index;            // Update freespot to this newly freed slot

        return arr[index];
    }
};

int main() {
    // --------------------------------------------------------
    // TEST 1: Approach 1 (Fixed Partitioning Limitation)
    // --------------------------------------------------------
    cout << "=== Approach 1: Fixed Partitioning (N = 3, S = 6, partSize = 2) ===" << endl;
    NStackFixedPartition fixed(3, 6);
    cout << "push(10, 1): " << (fixed.push(10, 1) ? "Success" : "Failed (Overflow!)") << endl;
    cout << "push(20, 1): " << (fixed.push(20, 1) ? "Success" : "Failed (Overflow!)") << endl;
    cout << "push(30, 1): " << (fixed.push(30, 1) ? "Success" : "Failed (Overflow!)")
         << "  <-- Even though 4 slots are still empty!" << endl;

    // --------------------------------------------------------
    // TEST 2: Approach 2 (Optimal Free-List NStack)
    // --------------------------------------------------------
    cout << "\n=== Approach 2: Optimal NStack (N = 3, S = 6) ===" << endl;
    NStack st(3, 6);

    cout << "push(10, 1): " << (st.push(10, 1) ? "Success" : "Failed") << endl;
    cout << "push(20, 1): " << (st.push(20, 1) ? "Success" : "Failed") << endl;
    cout << "push(30, 2): " << (st.push(30, 2) ? "Success" : "Failed") << endl;
    cout << "push(40, 3): " << (st.push(40, 3) ? "Success" : "Failed") << endl;
    cout << "push(50, 1): " << (st.push(50, 1) ? "Success" : "Failed") << endl;
    cout << "push(60, 2): " << (st.push(60, 2) ? "Success" : "Failed") << endl;

    // Now all 6 slots are truly filled -> overflow
    cout << "push(70, 1): " << (st.push(70, 1) ? "Success" : "Failed (Overflow - Array is truly full!)") << endl;

    cout << "\npop(1): " << st.pop(1) << endl; // Pops 50 (frees index 4)
    cout << "pop(2): " << st.pop(2) << endl; // Pops 60 (frees index 5)

    // Stack 3 reuses the slot just freed by Stack 2!
    cout << "push(99, 3) (Reusing freed slot): " << (st.push(99, 3) ? "Success" : "Failed") << endl;

    cout << "\npop(3): " << st.pop(3) << endl;             // 99
    cout << "pop(3): " << st.pop(3) << endl;               // 40
    cout << "pop(3) (Underflow): " << st.pop(3) << endl;   // -1
    cout << "pop(1): " << st.pop(1) << endl;               // 20
    cout << "pop(1): " << st.pop(1) << endl;               // 10
    cout << "pop(1) (Underflow): " << st.pop(1) << endl;   // -1
    cout << "pop(2): " << st.pop(2) << endl;               // 30

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Approach 1: Fixed Partitioning (N = 3, S = 6, partSize = 2) ===
push(10, 1): Success
push(20, 1): Success
push(30, 1): Failed (Overflow!)  <-- Even though 4 slots are still empty!

=== Approach 2: Optimal NStack (N = 3, S = 6) ===
push(10, 1): Success
push(20, 1): Success
push(30, 2): Success
push(40, 3): Success
push(50, 1): Success
push(60, 2): Success
push(70, 1): Failed (Overflow - Array is truly full!)

pop(1): 50
pop(2): 60
push(99, 3) (Reusing freed slot): Success

pop(3): 99
pop(3): 40
pop(3) (Underflow): -1
pop(1): 20
pop(1): 10
pop(1) (Underflow): -1
pop(2): 30
*/