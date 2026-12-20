/*
LECTURE 61 (PROBLEM 7): "K" QUEUES IN A SINGLE ARRAY

THE GOAL:
- Implement K independent queues inside a single array of size N
  with optimal space utilization (zero wasted slots) and O(1)
  enqueue(data, qn) and dequeue(qn) operations (1-based queue number).

THE APPROACH (Optimal Free-List Design - Similar to Lecture 58):
- Why Not Split Array Into K Equal Slices (N/K each)?
  Static partitioning triggers overflow in one queue even when
  other queues sit completely empty.
- Data Structures:
  1. arr[n]   -> Stores actual queue elements.
  2. front[k] -> Index of the front element for each queue (init -1).
  3. rear[k]  -> Index of the rear element for each queue (init -1).
  4. next[n]  -> Dual purpose:
                 (a) If slot 'i' is FREE: index of next free slot.
                 (b) If slot 'i' is OCCUPIED: index of the next element
                     behind it in the same queue (-1 at the rear).
  5. freeSpot -> Head index of the free list (init 0).

- enqueue(data, qn):
  1. Check overflow: if (freeSpot == -1) return.
  2. index = freeSpot;
  3. freeSpot = next[index];
  4. If first element (front[qn - 1] == -1):
       front[qn - 1] = index;
     Else (link previous rear to new element):
       next[rear[qn - 1]] = index;
  5. next[index] = -1;
  6. rear[qn - 1] = index;
  7. arr[index] = data;

- dequeue(qn):
  1. Check underflow: if (front[qn - 1] == -1) return -1.
  2. index = front[qn - 1];
  3. front[qn - 1] = next[index];
  4. If queue just became empty, also reset rear[qn - 1] = -1.
  5. Return freed slot to head of free list:
       next[index] = freeSpot;
       freeSpot = index;
  6. return arr[index];

COMPLEXITY:
- Time Complexity:  Constructor O(N + K) | enqueue() O(1) | dequeue() O(1)
- Space Complexity: O(N + K) -> arr[N] + next[N] + front[K] + rear[K]
*/

#include <iostream>

using namespace std;

class kQueue {
public:
    int n;
    int k;
    int* front;
    int* rear;
    int* arr;
    int freeSpot;
    int* next;

    kQueue(int n, int k) {
        this->n = n;
        this->k = k;

        front = new int[k];
        rear = new int[k];
        for (int i = 0; i < k; i++) {
            front[i] = -1;
            rear[i] = -1;
        }

        next = new int[n];
        for (int i = 0; i < n; i++) {
            next[i] = i + 1;
        }
        if (n > 0) {
            next[n - 1] = -1;
            freeSpot = 0;
        } else {
            freeSpot = -1;
        }

        arr = new int[n];
    }

    ~kQueue() {
        delete[] front;
        delete[] rear;
        delete[] next;
        delete[] arr;
    }

    // Push 'data' into queue number 'qn' (1-based)
    void enqueue(int data, int qn) {
        // Validate queue number
        if (qn < 1 || qn > k) {
            cout << "Invalid queue number" << endl;
            return;
        }

        // Check overflow
        if (freeSpot == -1) {
            cout << "No empty space is present" << endl;
            return;
        }

        // Step 1: Find first free index
        int index = freeSpot;

        // Step 2: Update freeSpot
        freeSpot = next[index];

        // Step 3: Check whether this is the first element of queue 'qn'
        if (front[qn - 1] == -1) {
            front[qn - 1] = index;
        } else {
            // Link new element to previous rear of queue 'qn'
            next[rear[qn - 1]] = index;
        }

        // Step 4: Mark end of queue 'qn'
        next[index] = -1;

        // Step 5: Update rear
        rear[qn - 1] = index;

        // Step 6: Store element
        arr[index] = data;
    }

    // Pop front element from queue number 'qn' (1-based). Returns -1 if empty.
    int dequeue(int qn) {
        // Validate queue number
        if (qn < 1 || qn > k) {
            cout << "Invalid queue number" << endl;
            return -1;
        }

        // Check underflow
        if (front[qn - 1] == -1) {
            cout << "Queue UnderFlow" << endl;
            return -1;
        }

        // Step 1: Get index to pop
        int index = front[qn - 1];

        // Step 2: Advance front using next[]
        front[qn - 1] = next[index];

        // Reset rear cleanly if this queue just became empty
        if (front[qn - 1] == -1) {
            rear[qn - 1] = -1;
        }

        // Step 3: Return the freed slot back to the free list
        next[index] = freeSpot;
        freeSpot = index;

        return arr[index];
    }
};

int main() {
    // --- Test 1: Video Main Example (N = 10, K = 3) ---
    cout << "=== Test 1: kQueue (N = 10, K = 3) ===" << endl;
    kQueue q(10, 3);
    q.enqueue(10, 1);
    q.enqueue(15, 1);
    q.enqueue(20, 2);
    q.enqueue(25, 1);

    cout << "dequeue(1): " << q.dequeue(1) << endl; // 10
    cout << "dequeue(2): " << q.dequeue(2) << endl; // 20
    cout << "dequeue(1): " << q.dequeue(1) << endl; // 15
    cout << "dequeue(1): " << q.dequeue(1) << endl; // 25
    cout << "dequeue(1): " << q.dequeue(1) << endl; // UnderFlow -> -1

    // --- Test 2: Full Capacity & Dynamic Slot Reuse (N = 3, K = 2) ---
    cout << "\n=== Test 2: Dynamic Slot Reuse (N = 3, K = 2) ===" << endl;
    kQueue smallQ(3, 2);
    smallQ.enqueue(100, 1);
    smallQ.enqueue(200, 1);
    smallQ.enqueue(300, 1); // Uses all 3 slots for Queue 1 alone!
    smallQ.enqueue(400, 2); // Full

    cout << "dequeue(1): " << smallQ.dequeue(1) << " (frees slot 0)" << endl;
    smallQ.enqueue(400, 2); // Immediately reuses slot 0 for Queue 2!
    cout << "dequeue(2): " << smallQ.dequeue(2) << endl; // 400

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test 1: kQueue (N = 10, K = 3) ===
dequeue(1): 10
dequeue(2): 20
dequeue(1): 15
dequeue(1): 25
Queue UnderFlow
dequeue(1): -1

=== Test 2: Dynamic Slot Reuse (N = 3, K = 2) ===
No empty space is present
dequeue(1): 100 (frees slot 0)
dequeue(2): 400
*/