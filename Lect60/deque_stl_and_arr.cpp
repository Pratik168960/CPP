/*
LECTURE 60 (PART 3): TYPES OF QUEUES & DEQUE (STL + ARRAY)

THE GOAL:
- Summarize all queue variants taught in Lecture 60:
  1. Simple / Normal Queue    -> Insert at rear, pop at front.
  2. Circular Queue           -> Reuses freed front slots cyclically.
  3. Input-Restricted Queue   -> Push at rear only; pop at front & rear.
  4. Output-Restricted Queue  -> Push at front & rear; pop at front only.
  5. Doubly Ended Queue (Deque) -> Push & pop allowed at BOTH ends.
     (Can implement both a Stack and a Queue!)
- Practice C++ STL deque operations.
- Implement a custom circular 'Deque' class supporting all 8 operations
  in O(1) time.

THE APPROACH (Circular Array-Based Deque):
- Data Members: int* arr, int front = -1, int rear = -1, int size.
- isEmpty(): (front == -1)
- isFull():  (size <= 0) || ((rear + 1) % size == front)
  (Handles front == 0, front > 0, and size == 1 safely — avoiding the
   negative-modulo edge case when front == 0 discussed in the video.)
- pushFront(x):
  1. If isFull() -> return false.
  2. If isEmpty() -> front = rear = 0.
  3. Else if (front == 0) -> front = size - 1 (wrap backward).
  4. Else -> front--.
  5. arr[front] = x; return true.
- pushRear(x): Same cyclic enqueue logic as CircularQueue.
- popFront():  Same cyclic dequeue logic as CircularQueue.
- popRear():
  1. If isEmpty() -> return -1.
  2. Save ans = arr[rear]; mark arr[rear] = -1.
  3. If (front == rear) -> front = rear = -1.
  4. Else if (rear == 0) -> rear = size - 1 (wrap backward).
  5. Else -> rear--.
  6. Return ans.

COMPLEXITY:
- Time Complexity:  O(1) for all operations.
- Space Complexity: O(N) where N is the deque capacity.
*/

#include <deque>
#include <iostream>

using namespace std;

// ========================================================
// CUSTOM CIRCULAR DEQUE CLASS USING ARRAY
// ========================================================
class Deque {
    int* arr;
    int front;
    int rear;
    int size;

public:
    Deque(int n) {
        size = n;
        arr = new int[size];
        front = -1;
        rear = -1;
    }

    ~Deque() {
        delete[] arr;
    }

    // Returns true if the deque is empty
    bool isEmpty() {
        return (front == -1);
    }

    // Returns true if the deque is full
    bool isFull() {
        if (size <= 0) {
            return true;
        }
        return ((rear + 1) % size == front);
    }

    // Push element 'x' onto the front of the deque
    bool pushFront(int x) {
        if (isFull()) {
            return false;
        } else if (isEmpty()) {
            front = rear = 0;
        } else if (front == 0) {
            // Wrap backward from index 0 to the end of array
            front = size - 1;
        } else {
            front--;
        }

        arr[front] = x;
        return true;
    }

    // Push element 'x' onto the rear (back) of the deque
    bool pushRear(int x) {
        if (isFull()) {
            return false;
        } else if (isEmpty()) {
            front = rear = 0;
        } else if (rear == size - 1) {
            // Wrap forward from last index to index 0
            rear = 0;
        } else {
            rear++;
        }

        arr[rear] = x;
        return true;
    }

    // Pop and return the front element (-1 if empty)
    int popFront() {
        if (isEmpty()) {
            return -1;
        }

        int ans = arr[front];
        arr[front] = -1;

        if (front == rear) {
            front = rear = -1;
        } else if (front == size - 1) {
            front = 0;
        } else {
            front++;
        }

        return ans;
    }

    // Pop and return the rear element (-1 if empty)
    int popRear() {
        if (isEmpty()) {
            return -1;
        }

        int ans = arr[rear];
        arr[rear] = -1;

        if (front == rear) {
            front = rear = -1;
        } else if (rear == 0) {
            rear = size - 1;
        } else {
            rear--;
        }

        return ans;
    }

    // Return the first element without removing it (-1 if empty)
    int getFront() {
        if (isEmpty()) {
            return -1;
        }
        return arr[front];
    }

    // Return the last element without removing it (-1 if empty)
    int getRear() {
        if (isEmpty()) {
            return -1;
        }
        return arr[rear];
    }
};

// ========================================================
// DEMONSTRATION OF C++ STL DEQUE (Video Example)
// ========================================================
void demonstrateSTLDeque() {
    cout << "=== 1. C++ STL Deque Demo ===" << endl;

    deque<int> d;

    d.push_front(12);
    d.push_back(14);

    cout << "Front: " << d.front() << " | Back: " << d.back() << endl;

    d.pop_front(); // Removes 12
    cout << "After pop_front -> Front: " << d.front() << " | Back: " << d.back() << endl;

    d.pop_back(); // Removes 14
    if (d.empty()) {
        cout << "Queue is empty" << endl;
    } else {
        cout << "Queue is not empty" << endl;
    }
}

int main() {
    // Part A: C++ STL Deque
    demonstrateSTLDeque();

    // Part B: Custom Circular Deque (size = 4)
    cout << "\n=== 2. Custom Circular Deque Class (size = 4) ===" << endl;
    Deque dq(4);

    cout << "pushFront(10): " << (dq.pushFront(10) ? "Success" : "Full") << endl;
    cout << "pushFront(20) (wraps to index 3): " << (dq.pushFront(20) ? "Success" : "Full") << endl;
    cout << "pushRear(30):  " << (dq.pushRear(30) ? "Success" : "Full") << endl;
    cout << "pushRear(40):  " << (dq.pushRear(40) ? "Success" : "Full") << endl;

    cout << "Is full? " << (dq.isFull() ? "Yes" : "No") << endl;
    cout << "pushFront(50): " << (dq.pushFront(50) ? "Success" : "Full") << endl;
    cout << "Front: " << dq.getFront() << " | Rear: " << dq.getRear() << endl;

    cout << "\npopFront(): " << dq.popFront() << endl; // 20 (front wraps to 0)
    cout << "popRear():  " << dq.popRear() << endl;  // 40
    cout << "popRear():  " << dq.popRear() << endl;  // 30
    cout << "popRear():  " << dq.popRear() << endl;  // 10 (becomes empty)

    cout << "Is empty? " << (dq.isEmpty() ? "Yes" : "No") << endl;
    cout << "popFront() (Empty): " << dq.popFront() << endl;
    cout << "popRear()  (Empty): " << dq.popRear() << endl;
    cout << "getFront() (Empty): " << dq.getFront() << endl;
    cout << "getRear()  (Empty): " << dq.getRear() << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. C++ STL Deque Demo ===
Front: 12 | Back: 14
After pop_front -> Front: 14 | Back: 14
Queue is empty

=== 2. Custom Circular Deque Class (size = 4) ===
pushFront(10): Success
pushFront(20) (wraps to index 3): Success
pushRear(30):  Success
pushRear(40):  Success
Is full? Yes
pushFront(50): Full
Front: 20 | Rear: 40

popFront(): 20
popRear():  40
popRear():  30
popRear():  10
Is empty? Yes
popFront() (Empty): -1
popRear()  (Empty): -1
getFront() (Empty): -1
getRear()  (Empty): -1
*/