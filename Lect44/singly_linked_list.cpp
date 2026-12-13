/*
LECTURE 44 (PART 1): SINGLY LINKED LIST (COMPLETE)

THE GOAL:
- Understand what a Linked List is and why it is preferred over
  fixed-size Arrays for dynamic insertions and deletions.
- Implement a complete Singly Linked List from scratch with:
  1. Node class (Constructor + Destructor for memory cleanup)
  2. Traversal (print)
  3. Insertion at Head, Tail, and Any Position
  4. Deletion at Head, Middle, and Last Position (with proper 'tail' update)

THE APPROACH:
- Node Structure:
  Each Node holds an integer 'data' and a pointer 'next' of type (Node*)
  that stores the address of the next Node (or NULL if it is the last node).
- Insertion:
  1. insertAtHead: Create a new node, point newNode->next = head, update head = newNode.
  2. insertAtTail: Create a new node, point tail->next = newNode, update tail = newNode.
  3. insertAtPosition:
     - If position == 1 -> delegate to insertAtHead().
     - Traverse to the (position - 1)th node using a temporary pointer.
     - If temp->next == NULL -> delegate to insertAtTail() so 'tail' stays valid.
     - Otherwise, link nodeToInsert->next = temp->next and temp->next = nodeToInsert.
- Deletion (by 1-based position):
  1. First Node (position == 1):
     Move head = head->next, set temp->next = NULL, and delete temp.
     (If the list becomes empty, also set tail = NULL.)
  2. Middle or Last Node:
     Maintain 'prev' and 'curr' pointers. Advance until 'curr' reaches 'position'.
     Link prev->next = curr->next. If curr->next == NULL, update tail = prev.
     Set curr->next = NULL and delete curr.


COMPLEXITY:
- insertAtHead / insertAtTail: O(1) Time | O(1) Space
- insertAtPosition / deleteNode / print: O(N) Time | O(1) Space
*/

#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* next;

    // Constructor: Initializes node data and sets next pointer to NULL
    Node(int data) {
        this->data = data;
        this->next = NULL;
    }

    // Destructor: Frees dynamic memory when 'delete' is called on a node
    ~Node() {
        int value = this->data;
        if (this->next != NULL) {
            delete next;
            this->next = NULL;
        }
        cout << "Memory is free for node with data " << value << endl;
    }
};

// 1. Insert a new node at the beginning (Head)
void insertAtHead(Node* &head, Node* &tail, int d) {
    Node* temp = new Node(d); // create a new node with data 'd'

    // Handle empty list edge case
    if (head == NULL) {
        head = temp;
        tail = temp;
        return;
    }

    temp->next = head;
    head = temp;
}

// 2. Insert a new node at the end (Tail)
void insertAtTail(Node* &head, Node* &tail, int d) {
    Node* temp = new Node(d);

    // Handle empty list edge case
    if (tail == NULL) {
        head = temp;
        tail = temp;
        return;
    }

    tail->next = temp;
    tail = temp;
}

// 3. Insert a new node at any 1-based position
void insertAtPosition(Node* &tail, Node* &head, int position, int d) {
    // Case 1: Inserting at the start (position 1)
    if (position == 1) {
        insertAtHead(head, tail, d);
        return;
    }

    Node* temp = head;
    int cnt = 1;

    // Traverse to the (position - 1)th node
    while (cnt < position - 1 && temp != NULL) {
        temp = temp->next;
        cnt++;
    }

    // Case 2: Inserting at the last position (update tail properly)
    if (temp->next == NULL) {
        insertAtTail(head, tail, d);
        return;
    }

    // Case 3: Inserting in the middle
    Node* nodeToInsert = new Node(d);
    nodeToInsert->next = temp->next;
    temp->next = nodeToInsert;
}

// 4. Delete a node at a given 1-based position
void deleteNode(int position, Node* &head, Node* &tail) {
    // Empty list check
    if (head == NULL) {
        cout << "List is already empty!" << endl;
        return;
    }

    // Case 1: Deleting the first (head) node
    if (position == 1) {
        Node* temp = head;
        head = head->next;

        // If the deleted node was the only node in the list, update tail
        if (head == NULL) {
            tail = NULL;
        }

        // Disconnect before deleting so destructor only frees this single node
        temp->next = NULL;
        delete temp;
    } else {
        // Case 2: Deleting any middle or last node
        Node* curr = head;
        Node* prev = NULL;

        int cnt = 1;
        while (cnt < position && curr != NULL) {
            prev = curr;
            curr = curr->next;
            cnt++;
        }

        if (curr == NULL) {
            cout << "Position out of bounds!" << endl;
            return;
        }

        prev->next = curr->next;

        // Homework fix: If deleting the last node, update 'tail' to 'prev'
        if (curr->next == NULL) {
            tail = prev;
        }

        // Disconnect before deleting
        curr->next = NULL;
        delete curr;
    }
}

// 5. Traverse and print the entire Singly Linked List
void print(Node* &head) {
    if (head == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main() {
    // Create the first node dynamically
    Node* node1 = new Node(10);

    // Point both head and tail to the first node
    Node* head = node1;
    Node* tail = node1;

    cout << "Initial List: ";
    print(head);

    cout << "\n--- 1. Insertion at Tail ---" << endl;
    insertAtTail(head, tail, 12);
    print(head);
    insertAtTail(head, tail, 15);
    print(head);

    cout << "\n--- 2. Insertion at Head ---" << endl;
    insertAtHead(head, tail, 5);
    print(head);

    cout << "\n--- 3. Insertion at Any Position ---" << endl;
    // Insert 22 at position 4 (Middle)
    insertAtPosition(tail, head, 4, 22);
    cout << "After inserting 22 at position 4: ";
    print(head);

    // Insert 1 at position 1 (Start)
    insertAtPosition(tail, head, 1, 1);
    cout << "After inserting 1 at position 1:  ";
    print(head);

    // Insert 99 at position 7 (End)
    insertAtPosition(tail, head, 7, 99);
    cout << "After inserting 99 at position 7: ";
    print(head);

    cout << "Head: " << head->data << " | Tail: " << tail->data << endl;

    cout << "\n--- 4. Deletion (Head, Middle, and Last Node) ---" << endl;
    // Delete Head (position 1)
    deleteNode(1, head, tail);
    cout << "After deleting position 1 (Head):   ";
    print(head);
    cout << "Head: " << head->data << " | Tail: " << tail->data << endl;

    // Delete Middle (position 3 -> node with data 12)
    deleteNode(3, head, tail);
    cout << "After deleting position 3 (Middle): ";
    print(head);
    cout << "Head: " << head->data << " | Tail: " << tail->data << endl;

    // Delete Last Node (position 5 -> node with data 99)
    deleteNode(5, head, tail);
    cout << "After deleting position 5 (Last):   ";
    print(head);
    cout << "Head: " << head->data << " | Tail: " << tail->data << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Initial List: 10 

--- 1. Insertion at Tail ---
10 12 
10 12 15 

--- 2. Insertion at Head ---
5 10 12 15 

--- 3. Insertion at Any Position ---
After inserting 22 at position 4: 5 10 12 22 15 
After inserting 1 at position 1:  1 5 10 12 22 15 
After inserting 99 at position 7: 1 5 10 12 22 15 99 
Head: 1 | Tail: 99

--- 4. Deletion (Head, Middle, and Last Node) ---
Memory is free for node with data 1
After deleting position 1 (Head):   5 10 12 22 15 99 
Head: 5 | Tail: 99
Memory is free for node with data 12
After deleting position 3 (Middle): 5 10 22 15 99 
Head: 5 | Tail: 99
Memory is free for node with data 99
After deleting position 5 (Last):   5 10 22 15 
Head: 5 | Tail: 15
*/