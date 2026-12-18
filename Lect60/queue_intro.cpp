/*
LECTURE 60 (PART 1): QUEUES - STL & ARRAY IMPLEMENTATION

THE GOAL:
- Understand the Queue data structure and its FIFO (First In,
  First Out) principle.
- Practice standard C++ STL queue operations (push, pop, front,
  back, size, empty).
- Implement a custom 'Queue' class from scratch using a dynamic
  array supporting enqueue(), dequeue(), front(), and isEmpty()
  all in O(1) time.

THE APPROACH (Array-Based Simple Queue):
- Data Members:
  1. int* arr   -> dynamically allocated array of capacity 'size'
  2. int qfront -> index of the first element (initialized to 0)
  3. int rear   -> index where the next element will be inserted (0)
  4. int size   -> total capacity of the array
- Operations:
  1. enqueue(data):
     - If (rear == size): print "Queue is Full" and return.
     - Otherwise: store arr[rear] = data and increment rear.
  2. dequeue():
     - If (qfront == rear): queue is empty -> return -1.
     - Otherwise:
       * Save ans = arr[qfront], mark arr[qfront] = -1, increment qfront.
       * Crucial reset: if (qfront == rear), reset qfront = 0 and rear = 0
         so memory from the start can be reused once empty.
       * Return ans.
  3. front():
     - If (qfront == rear): return -1.
     - Else: return arr[qfront].
  4. isEmpty():
     - Return (qfront == rear).

LIMITATION OF SIMPLE ARRAY QUEUE:
- If elements are dequeued before the queue becomes completely empty
  (e.g., qfront = 1, rear = size), slots before 'qfront' cannot be
  reused until the queue empties completely. Circular Queue solves this!

COMPLEXITY:
- Time Complexity:  O(1) for enqueue(), dequeue(), front(), and isEmpty().
- Space Complexity: O(N) where N is the capacity of the queue array.
*/

#include <iostream>
#include <queue>

using namespace std;

// ========================================================
// CUSTOM SIMPLE QUEUE CLASS USING ARRAY
// ========================================================
class Queue {
    int* arr;
    int qfront;
    int rear;
    int size;

public:
    // Constructor: Allocate array and initialize front & rear to 0
    Queue(int s = 100001) {
        size = s;
        arr = new int[size];
        qfront = 0;
        rear = 0;
    }

    // Destructor: Free dynamically allocated memory
    ~Queue() {
        delete[] arr;
    }

    // Check if the queue is empty
    bool isEmpty() {
        if (qfront == rear) {
            return true;
        } else {
            return false;
        }
    }

    // Insert an element at the rear end
    void enqueue(int data) {
        if (rear == size) {
            cout << "Queue is Full" << endl;
        } else {
            arr[rear] = data;
            rear++;
        }
    }

    // Remove and return the front element (-1 if empty)
    int dequeue() {
        if (qfront == rear) {
            return -1;
        } else {
            int ans = arr[qfront];
            arr[qfront] = -1;
            qfront++;

            // Reset both pointers once the queue becomes completely empty
            if (qfront == rear) {
                qfront = 0;
                rear = 0;
            }
            return ans;
        }
    }

    // Return the front element without removing it (-1 if empty)
    int front() {
        if (qfront == rear) {
            return -1;
        } else {
            return arr[qfront];
        }
    }
};

// ========================================================
// DEMONSTRATION OF C++ STL QUEUE
// ========================================================
void demonstrateSTLQueue() {
    cout << "=== 1. C++ STL Queue Demo ===" << endl;

    queue<int> q;

    q.push(11);
    cout << "Front of q is: " << q.front() << endl;
    q.push(15);
    q.push(13);

    cout << "Front: " << q.front() << " | Back: " << q.back() << endl;
    cout << "Size of queue is: " << q.size() << endl;

    q.pop(); // Removes 11 (FIFO order)
    cout << "After 1 pop -> Size: " << q.size() << " | Front: " << q.front() << endl;

    if (q.empty()) {
        cout << "Queue is empty" << endl;
    } else {
        cout << "Queue is not empty" << endl;
    }

    q.pop(); // Removes 15
    q.pop(); // Removes 13
    cout << "After popping all -> " << (q.empty() ? "Queue is empty" : "Queue is not empty") << endl;
}

int main() {
    // Part A: C++ STL Queue
    demonstrateSTLQueue();

    // Part B: Custom Array-Based Queue (capacity 3 to show behavior clearly)
    cout << "\n=== 2. Custom Queue Class (Array Implementation, size = 3) ===" << endl;
    Queue q(3);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40); // Triggers "Queue is Full"

    cout << "Front element: " << q.front() << endl;
    cout << "Dequeued: " << q.dequeue() << endl; // Removes 10 (index 0 freed)
    cout << "New front: " << q.front() << endl;

    // Limitation demo: index 0 is free, yet rear == size reports full!
    cout << "Trying enqueue(40) after 1 dequeue: ";
    q.enqueue(40);

    cout << "Dequeued: " << q.dequeue() << endl; // 20
    cout << "Dequeued: " << q.dequeue() << endl; // 30 -> resets qfront & rear to 0
    cout << "Is empty? " << (q.isEmpty() ? "Yes" : "No") << endl;
    cout << "Dequeue on empty: " << q.dequeue() << endl;

    // After complete reset, index 0 is usable again
    q.enqueue(99);
    cout << "After full reset + enqueue(99) -> Front: " << q.front() << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. C++ STL Queue Demo ===
Front of q is: 11
Front: 11 | Back: 13
Size of queue is: 3
After 1 pop -> Size: 2 | Front: 15
Queue is not empty
After popping all -> Queue is empty

=== 2. Custom Queue Class (Array Implementation, size = 3) ===
Queue is Full
Front element: 10
Dequeued: 10
New front: 20
Trying enqueue(40) after 1 dequeue: Queue is Full
Dequeued: 20
Dequeued: 30
Is empty? Yes
Dequeue on empty: -1
After full reset + enqueue(99) -> Front: 99
*/