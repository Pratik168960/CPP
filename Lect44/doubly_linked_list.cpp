/*
LECTURE 44 (PART 2): DOUBLY LINKED LIST (COMPLETE)

THE GOAL:
- Understand the structure of a Doubly Linked List where every
  node links to both its previous and next nodes.
- Implement a complete Doubly Linked List from scratch with:
  1. Node class (prev pointer, data, next pointer, Constructor, Destructor)
  2. Forward Traversal (print), Reverse Traversal (printReverse), and Length (getLength)
  3. Insertion at Head, Tail, and Any Position (including Empty List handling)
  4. Deletion at Head, Middle, and Last Position (with proper 'prev' and 'tail' updates)

THE APPROACH:
- Node Structure:
  [ prev | data | next ]
  - First node has prev == NULL; last node has next == NULL.
- Insertion:
  1. insertAtHead:
     - If list is empty (head == NULL), set both head and tail to the new node.
     - Otherwise: temp->next = head; head->prev = temp; head = temp;
  2. insertAtTail:
     - If list is empty (tail == NULL), set both head and tail to the new node.
     - Otherwise: tail->next = temp; temp->prev = tail; tail = temp;
  3. insertAtPosition:
     - If position == 1 -> call insertAtHead().
     - Traverse to the (position - 1)th node.
     - If temp->next == NULL -> call insertAtTail() so 'tail' stays updated.
     - Otherwise, rewire all 4 pointers between temp, nodeToInsert, and temp->next.
- Deletion (by 1-based position):
  1. First Node (position == 1):
     - Move head = temp->next.
     - If head != NULL, set head->prev = NULL; else set tail = NULL.
     - Disconnect temp->next = NULL and delete temp.
  2. Middle or Last Node:
     - Traverse with 'prev' and 'curr' pointers to the target position.
     - Set curr->prev = NULL and link prev->next = curr->next.
     - If curr->next != NULL (middle node), update curr->next->prev = prev.
     - If curr->next == NULL (last node), update tail = prev.
     - Disconnect curr->next = NULL and delete curr.

HOMEWORK FROM VIDEO:
- Properly updating 'tail' when deleting the last node (implemented below).
- Updating backward links (curr->next->prev = prev) when deleting a middle node
  so reverse traversal remains completely intact.

COMPLEXITY:
- insertAtHead / insertAtTail: O(1) Time | O(1) Space
- insertAtPosition / deleteNode / print / getLength: O(N) Time | O(1) Space
*/

#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* prev;
    Node* next;

    // Constructor: Initializes data and sets both prev and next to NULL
    Node(int d) {
        this->data = d;
        this->prev = NULL;
        this->next = NULL;
    }

    // Destructor: Frees dynamic memory when 'delete' is called on a node
    ~Node() {
        int val = this->data;
        if (next != NULL) {
            delete next;
            next = NULL;
        }
        cout << "Memory free for node with data " << val << endl;
    }
};

// 1. Traverse and print the Doubly Linked List from Head to Tail
void print(Node* head, Node* tail) {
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
    cout << "Head: " << head->data << " | Tail: " << tail->data << endl;
}

// 2. Traverse and print the Doubly Linked List in reverse (Tail to Head)
void printReverse(Node* tail) {
    if (tail == NULL) {
        cout << "List is empty" << endl;
        return;
    }

    Node* temp = tail;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->prev;
    }
    cout << endl;
}

// 3. Calculate and return the total number of nodes in the list
int getLength(Node* head) {
    int len = 0;
    Node* temp = head;

    while (temp != NULL) {
        len++;
        temp = temp->next;
    }
    return len;
}

// 4. Insert a new node at the beginning (Head)
void insertAtHead(Node* &tail, Node* &head, int d) {
    // Empty list edge case
    if (head == NULL) {
        Node* temp = new Node(d);
        head = temp;
        tail = temp;
    } else {
        Node* temp = new Node(d);
        temp->next = head;
        head->prev = temp;
        head = temp;
    }
}

// 5. Insert a new node at the end (Tail)
void insertAtTail(Node* &tail, Node* &head, int d) {
    // Empty list edge case
    if (tail == NULL) {
        Node* temp = new Node(d);
        tail = temp;
        head = temp;
    } else {
        Node* temp = new Node(d);
        tail->next = temp;
        temp->prev = tail;
        tail = temp;
    }
}

// 6. Insert a new node at any 1-based position
void insertAtPosition(Node* &tail, Node* &head, int position, int d) {
    // Case 1: Inserting at the start (position 1)
    if (position == 1) {
        insertAtHead(tail, head, d);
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
        insertAtTail(tail, head, d);
        return;
    }

    // Case 3: Inserting in the middle (update all 4 links)
    Node* nodeToInsert = new Node(d);
    nodeToInsert->next = temp->next;
    temp->next->prev = nodeToInsert;
    temp->next = nodeToInsert;
    nodeToInsert->prev = temp;
}

// 7. Delete a node at a given 1-based position
void deleteNode(int position, Node* &head, Node* &tail) {
    // Empty list check
    if (head == NULL) {
        cout << "List is already empty!" << endl;
        return;
    }

    // Case 1: Deleting the first (head) node
    if (position == 1) {
        Node* temp = head;
        head = temp->next;

        if (head != NULL) {
            head->prev = NULL;
        } else {
            // List became empty after deleting the only node
            tail = NULL;
        }

        // Disconnect before deleting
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

        curr->prev = NULL;
        prev->next = curr->next;

        if (curr->next != NULL) {
            // Middle node: link the next node's prev pointer back to 'prev'
            curr->next->prev = prev;
        } else {
            // Homework fix: Last node deleted, so update 'tail' to 'prev'
            tail = prev;
        }

        // Disconnect before deleting
        curr->next = NULL;
        delete curr;
    }
}

int main() {
    // Start with an empty list to demonstrate empty-list handling
    Node* head = NULL;
    Node* tail = NULL;

    cout << "--- 1. Insertion at Head (Starting from Empty List) ---" << endl;
    insertAtHead(tail, head, 11);
    print(head, tail);
    insertAtHead(tail, head, 13);
    print(head, tail);
    insertAtHead(tail, head, 8);
    print(head, tail);
    cout << "Current Length: " << getLength(head) << endl;

    cout << "\n--- 2. Insertion at Tail ---" << endl;
    insertAtTail(tail, head, 25);
    print(head, tail);

    cout << "\n--- 3. Insertion at Any Position ---" << endl;
    // Insert 100 at position 2 (Middle)
    insertAtPosition(tail, head, 2, 100);
    cout << "After inserting 100 at position 2: ";
    print(head, tail);

    // Insert 101 at position 1 (Start)
    insertAtPosition(tail, head, 1, 101);
    cout << "After inserting 101 at position 1: ";
    print(head, tail);

    // Insert 102 at position 7 (End)
    insertAtPosition(tail, head, 7, 102);
    cout << "After inserting 102 at position 7: ";
    print(head, tail);
    cout << "Current Length: " << getLength(head) << endl;

    cout << "\n--- 4. Deletion (Head, Middle, and Last Node) ---" << endl;
    // Delete Head (position 1 -> 101)
    deleteNode(1, head, tail);
    cout << "After deleting position 1 (Head):   ";
    print(head, tail);

    // Delete Middle (position 3 -> 13)
    deleteNode(3, head, tail);
    cout << "After deleting position 3 (Middle): ";
    print(head, tail);

    // Delete Last Node (position 5 -> 102)
    deleteNode(5, head, tail);
    cout << "After deleting position 5 (Last):   ";
    print(head, tail);

    cout << "\n--- 5. Reverse Traversal Check (Verifying 'prev' Links) ---" << endl;
    cout << "Reverse Order: ";
    printReverse(tail);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- 1. Insertion at Head (Starting from Empty List) ---
11 
13 11 
8 13 11 
Head: 8 | Tail: 11
Current Length: 3

--- 2. Insertion at Tail ---
8 13 11 25 
Head: 8 | Tail: 25

--- 3. Insertion at Any Position ---
After inserting 100 at position 2: 8 100 13 11 25 
After inserting 101 at position 1: 101 8 100 13 11 25 
After inserting 102 at position 7: 101 8 100 13 11 25 102 
Head: 101 | Tail: 102
Current Length: 7

--- 4. Deletion (Head, Middle, and Last Node) ---
Memory free for node with data 101
After deleting position 1 (Head):   8 100 13 11 25 102 
Head: 8 | Tail: 102
Memory free for node with data 13
After deleting position 3 (Middle): 8 100 11 25 102 
Head: 8 | Tail: 102
Memory free for node with data 102
After deleting position 5 (Last):   8 100 11 25 
Head: 8 | Tail: 25

--- 5. Reverse Traversal Check (Verifying 'prev' Links) ---
Reverse Order: 25 11 100 8 
*/