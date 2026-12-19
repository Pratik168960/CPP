/*
LECTURE 60 (HOMEWORK): QUEUE IMPLEMENTATION USING LINKED LIST

THE GOAL:
- Implement a dynamic Queue using a Singly Linked List supporting
  enqueue(), dequeue(), getFront(), getRear(), isEmpty(), and
  getSize() all in O(1) time without a fixed array size limit.

THE APPROACH:
- Maintain 'front' (head), 'rear' (tail), and 'count':
  1. enqueue(data):
     - Create newNode = new Node(data).
     - If empty (rear == NULL): set front = rear = newNode.
     - Else: link rear->next = newNode and update rear = newNode.
     - Increment count.
  2. dequeue():
     - If empty (front == NULL): return -1.
     - Save temp = front and val = temp->data.
     - Move front = front->next.
     - Crucial edge case: if front becomes NULL, also set rear = NULL.
     - Delete temp, decrement count, return val.

COMPLEXITY:
- Time Complexity:  O(1) for all operations.
- Space Complexity: O(N) — grows dynamically with the number of elements.
*/

#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
};

class QueueLL {
    Node* front;
    Node* rear;
    int count;

public:
    QueueLL() {
        front = NULL;
        rear = NULL;
        count = 0;
    }

    ~QueueLL() {
        while (front != NULL) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = NULL;
    }

    bool isEmpty() {
        return (front == NULL);
    }

    int getSize() {
        return count;
    }

    void enqueue(int data) {
        Node* newNode = new Node(data);
        if (rear == NULL) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    int dequeue() {
        if (front == NULL) {
            return -1;
        }

        Node* temp = front;
        int val = temp->data;
        front = front->next;

        // If the queue just became empty, reset rear too
        if (front == NULL) {
            rear = NULL;
        }

        delete temp;
        count--;
        return val;
    }

    int getFront() {
        if (front == NULL) {
            return -1;
        }
        return front->data;
    }

    int getRear() {
        if (rear == NULL) {
            return -1;
        }
        return rear->data;
    }
};

int main() {
    QueueLL q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    cout << "Front: " << q.getFront() << " | Rear: " << q.getRear()
         << " | Size: " << q.getSize() << endl;

    cout << "Dequeued: " << q.dequeue() << " | New Front: " << q.getFront() << endl;
    cout << "Dequeued: " << q.dequeue() << " | New Front: " << q.getFront() << endl;
    cout << "Dequeued: " << q.dequeue() << endl;
    cout << "Is empty? " << (q.isEmpty() ? "Yes" : "No") << endl;
    cout << "Dequeue (Empty): " << q.dequeue() << endl;

    // Verify clean re-insertion after becoming completely empty
    q.enqueue(40);
    cout << "After enqueue(40) -> Front: " << q.getFront()
         << " | Rear: " << q.getRear() << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Front: 10 | Rear: 30 | Size: 3
Dequeued: 10 | New Front: 20
Dequeued: 20 | New Front: 30
Dequeued: 30
Is empty? Yes
Dequeue (Empty): -1
After enqueue(40) -> Front: 40 | Rear: 40
*/