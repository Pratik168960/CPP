/*
LECTURE 60 (PART 2): CIRCULAR QUEUE IMPLEMENTATION

THE GOAL:
- Implement a Circular Queue using a fixed-size array so that
  empty slots freed by dequeue() at the beginning of the array
  are reused automatically in O(1) time.

THE APPROACH:
- Initialize front = -1 and rear = -1.
- Full Condition Check:
  * In the video: (front == 0 && rear == size - 1) || (rear == (front - 1) % (size - 1))
  * Bug-free equivalent for ALL sizes (including front == 0 and size == 1):
      (size == 0) || ((rear + 1) % size == front)
    (Avoids negative modulo when front == 0 and divide-by-zero when size == 1.)

- enqueue(value):
  1. Full Check  -> if full, return false.
  2. First Push  -> else if (front == -1): set front = rear = 0.
  3. Wrap-Around -> else if (rear == size - 1 && front != 0): set rear = 0.
  4. Normal Flow -> else: rear++.
  5. Store arr[rear] = value and return true.

- dequeue():
  1. Empty Check -> if (front == -1): return -1.
  2. Save ans = arr[front]; mark arr[front] = -1.
  3. Single Node -> if (front == rear): reset front = rear = -1.
  4. Wrap-Around -> else if (front == size - 1): set front = 0.
  5. Normal Flow -> else: front++.
  6. Return ans.

COMPLEXITY:
- Time Complexity:  O(1) for enqueue(), dequeue(), getFront(), isEmpty(), isFull().
- Space Complexity: O(N) where N is the array size.
*/

#include <iostream>

using namespace std;

class CircularQueue {
    int* arr;
    int front;
    int rear;
    int size;

public:
    // Initialize circular queue with capacity 'n'
    CircularQueue(int n) {
        size = n;
        arr = new int[size];
        front = -1;
        rear = -1;
    }

    // Destructor: Free dynamically allocated memory
    ~CircularQueue() {
        delete[] arr;
    }

    bool isEmpty() {
        return (front == -1);
    }

    bool isFull() {
        if (size <= 0) {
            return true;
        }
        return ((rear + 1) % size == front);
    }

    // Insert 'value' into the circular queue. Returns true on success.
    bool enqueue(int value) {
        // Case 1: Queue is full
        if (isFull()) {
            return false;
        }
        // Case 2: First element being pushed
        else if (front == -1) {
            front = rear = 0;
        }
        // Case 3: Maintain cyclic nature (rear hit end, slot 0 is free)
        else if (rear == size - 1 && front != 0) {
            rear = 0;
        }
        // Case 4: Normal flow
        else {
            rear++;
        }

        // Push element inside the queue
        arr[rear] = value;
        return true;
    }

    // Dequeue and return the front element (-1 if empty)
    int dequeue() {
        // Case 1: Queue is empty
        if (front == -1) {
            return -1;
        }

        int ans = arr[front];
        arr[front] = -1;

        // Case 2: Single element was present
        if (front == rear) {
            front = rear = -1;
        }
        // Case 3: Maintain cyclic nature (front hit end)
        else if (front == size - 1) {
            front = 0;
        }
        // Case 4: Normal flow
        else {
            front++;
        }

        return ans;
    }

    int getFront() {
        if (isEmpty()) {
            return -1;
        }
        return arr[front];
    }
};

int main() {
    CircularQueue cq(3);

    cout << "=== Circular Queue Demo (size = 3) ===" << endl;
    cout << "enqueue(10): " << (cq.enqueue(10) ? "Success" : "Full") << endl;
    cout << "enqueue(20): " << (cq.enqueue(20) ? "Success" : "Full") << endl;
    cout << "enqueue(30): " << (cq.enqueue(30) ? "Success" : "Full") << endl;
    cout << "enqueue(40): " << (cq.enqueue(40) ? "Success" : "Full") << endl;

    cout << "\nDequeue: " << cq.dequeue() << " (frees index 0)" << endl;

    // Unlike simple Queue, index 0 is immediately reused!
    cout << "enqueue(40) (wrap-around to index 0): "
         << (cq.enqueue(40) ? "Success" : "Full") << endl;
    cout << "enqueue(50): " << (cq.enqueue(50) ? "Success" : "Full") << endl;

    cout << "\nFront element: " << cq.getFront() << endl;
    cout << "Dequeue: " << cq.dequeue() << endl; // 20
    cout << "Dequeue: " << cq.dequeue() << endl; // 30 (front wraps to 0)
    cout << "Dequeue: " << cq.dequeue() << endl; // 40 (queue becomes empty)
    cout << "Dequeue (Empty): " << cq.dequeue() << endl;
    cout << "Is empty? " << (cq.isEmpty() ? "Yes" : "No") << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Circular Queue Demo (size = 3) ===
enqueue(10): Success
enqueue(20): Success
enqueue(30): Success
enqueue(40): Full

Dequeue: 10 (frees index 0)
enqueue(40) (wrap-around to index 0): Success
enqueue(50): Full

Front element: 20
Dequeue: 20
Dequeue: 30
Dequeue: 40
Dequeue (Empty): -1
Is empty? Yes
*/