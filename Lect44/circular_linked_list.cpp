/*
LECTURE 44 (PART 3): CIRCULAR LINKED LIST (COMPLETE)

THE GOAL:
- Understand the structure of a Circular Linked List where the
  last node points back to the first node instead of NULL.
- Implement a complete Circular Singly Linked List using ONLY a
  'tail' pointer (no separate 'head' pointer required) with:
  1. Node class (data, next pointer, Constructor, Destructor)
  2. Insertion after a given element (including Empty List handling)
  3. Traversal using a do-while loop (handles 1-node & multi-node lists)
  4. Deletion by value (handling Empty, 1-Node, and >=2-Node edge cases)

THE APPROACH:
- Why Only 'tail'?
  Because the list is circular, 'tail' directly accesses the last node,
  and 'tail->next' directly accesses the first node.
- Insertion -> insertNode(tail, element, d):
  1. Empty List (tail == NULL):
     Create newNode, point newNode->next = newNode (self-loop), set tail = newNode.
  2. Non-Empty List:
     Start 'curr' at tail and search until curr->data == element.
     Create temp = new Node(d), link temp->next = curr->next, and curr->next = temp.
- Traversal -> print(tail):
  - If tail == NULL -> print "List is empty" and return.
  - Save starting address in 'temp = tail'.
  - Use a do-while loop to print tail->data and advance tail = tail->next
    until tail returns back to 'temp'.
- Deletion -> deleteNode(tail, value):
  1. Empty List (tail == NULL): print error message and return.
  2. Non-Empty List:
     Maintain 'prev = tail' and 'curr = prev->next'.
     Advance both until curr->data == value.
     Link prev->next = curr->next.
     - 1-Node Edge Case (curr == prev): set tail = NULL.
     - >=2-Node Edge Case (tail == curr): move tail = prev so tail stays valid.
     Disconnect curr->next = NULL and delete curr.

HOMEWORK / SELF-PRACTICE:
- Implement a Circular Doubly Linked List (where head->prev = tail and tail->next = head).

COMPLEXITY:
- insertNode (empty list): O(1) Time | O(1) Space
- insertNode (search by value) / deleteNode / print: O(N) Time | O(1) Space
*/

#include <iostream>

using namespace std;

class Node {
public:
    int data;
    Node* next;

    // Constructor: Initializes node data and sets next pointer to NULL
    Node(int d) {
        this->data = d;
        this->next = NULL;
    }

    // Destructor: Frees dynamic memory when 'delete' is called on a node
    ~Node() {
        int value = this->data;
        if (this->next != NULL) {
            delete next;
            next = NULL;
        }
        cout << "Memory is free for node with data " << value << endl;
    }
};

// 1. Insert a new node with data 'd' immediately after the node containing 'element'
void insertNode(Node* &tail, int element, int d) {
    // Case 1: Empty list
    if (tail == NULL) {
        Node* newNode = new Node(d);
        tail = newNode;
        newNode->next = newNode; // Point to itself to form a circle
    } else {
        // Case 2: Non-empty list (assuming 'element' is present in the list)
        Node* curr = tail;

        while (curr->data != element) {
            curr = curr->next;
        }

        // 'element' found -> 'curr' is now pointing to the node with 'element'
        Node* temp = new Node(d);
        temp->next = curr->next;
        curr->next = temp;
    }
}

// 2. Traverse and print the Circular Linked List using a do-while loop
void print(Node* tail) {
    if (tail == NULL) {
        cout << "List is Empty" << endl;
        return;
    }

    Node* temp = tail;

    // do-while guarantees at least one execution, properly handling a 1-node list
    do {
        cout << tail->data << " ";
        tail = tail->next;
    } while (tail != temp);

    cout << endl;
}

// 3. Delete the node containing 'value' from the Circular Linked List
void deleteNode(Node* &tail, int value) {
    // Case 1: Empty list
    if (tail == NULL) {
        cout << "List is empty, please check again!" << endl;
        return;
    }

    // Case 2: Non-empty list (assuming 'value' is present in the list)
    Node* prev = tail;
    Node* curr = prev->next;

    while (curr->data != value) {
        prev = curr;
        curr = curr->next;
    }

    // Unlink 'curr' from the circle
    prev->next = curr->next;

    // Edge Case A: Only 1 node was present in the list
    if (curr == prev) {
        tail = NULL;
    }
    // Edge Case B: >= 2 nodes present and we are deleting the node pointed to by 'tail'
    else if (tail == curr) {
        tail = prev;
    }

    // Disconnect before deleting so destructor frees only this single node
    curr->next = NULL;
    delete curr;
}

int main() {
    Node* tail = NULL;

    cout << "--- 1. Insertion into Empty List ---" << endl;
    // Element value (5) is ignored when the list is empty
    insertNode(tail, 5, 3);
    print(tail);

    cout << "\n--- 2. Insertion into Non-Empty Circular List ---" << endl;
    insertNode(tail, 3, 5);
    print(tail);

    insertNode(tail, 5, 7);
    print(tail);

    insertNode(tail, 7, 9);
    print(tail);

    // Insert in the middle (after 5)
    insertNode(tail, 5, 6);
    print(tail);

    // Insert after 9
    insertNode(tail, 9, 10);
    print(tail);

    // Insert right after tail (3)
    insertNode(tail, 3, 4);
    print(tail);

    cout << "\n--- 3. Deletion (Middle Node, Tail Node, and Single Node) ---" << endl;
    // Delete a middle node (value 6)
    deleteNode(tail, 6);
    cout << "After deleting 6 (Middle): ";
    print(tail);

    // Delete the node currently pointed to by 'tail' (value 3)
    deleteNode(tail, 3);
    cout << "After deleting 3 (Tail):   ";
    print(tail);

    // Delete remaining nodes to test 1-node deletion edge case
    deleteNode(tail, 4);
    deleteNode(tail, 5);
    deleteNode(tail, 7);
    deleteNode(tail, 9);
    cout << "Only 1 node left:          ";
    print(tail);

    deleteNode(tail, 10);
    cout << "After deleting last node:  ";
    print(tail);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
--- 1. Insertion into Empty List ---
3 

--- 2. Insertion into Non-Empty Circular List ---
3 5 
3 5 7 
3 5 7 9 
3 5 6 7 9 
3 5 6 7 9 10 
3 4 5 6 7 9 10 

--- 3. Deletion (Middle Node, Tail Node, and Single Node) ---
Memory is free for node with data 6
After deleting 6 (Middle): 3 4 5 7 9 10 
Memory is free for node with data 3
After deleting 3 (Tail):   10 4 5 7 9 
Memory is free for node with data 4
Memory is free for node with data 5
Memory is free for node with data 7
Memory is free for node with data 9
Only 1 node left:          10 
Memory is free for node with data 10
After deleting last node:  List is Empty
*/