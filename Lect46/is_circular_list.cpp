/*
LECTURE 46 (PROBLEM 2): CHECK IF LINKED LIST IS CIRCULAR

THE GOAL:
- Given the head of a Linked List, determine whether the list
  is Circular (last node points back to head) or Non-Circular.
- Implement BOTH approaches discussed in the lecture:
  1. Approach 1: Pointer Traversal (Optimal - O(1) Space)
  2. Approach 2: Visited Map (Using map<Node*, bool> - O(N) Space)

THE APPROACH:
- Edge Case (Empty List):
  If head == NULL -> return true (an empty list is considered circular).

- Approach 1 (Optimal Pointer Traversal):
  1. Start a pointer at the second node: Node* temp = head->next.
  2. Traverse while (temp != NULL && temp != head):
     - Move forward: temp = temp->next.
  3. After the loop terminates:
     - If temp == head -> we looped back to the start -> return true.
     - Otherwise (temp == NULL) -> list ended -> return false.

- Approach 2 (Using Map):
  1. Maintain a map<Node*, bool> visited.
  2. Mark head as visited and move temp = head->next.
  3. Traverse while (temp != NULL):
     - If visited[temp] is true -> return (temp == head).
     - Mark visited[temp] = true and advance temp = temp->next.
  4. If NULL is reached -> return false.

COMPLEXITY:
- Approach 1 (Pointer Traversal): Time O(N) | Space O(1)
- Approach 2 (Map Approach):      Time O(N) | Space O(N)
*/

#include <iostream>
#include <map>

using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int d) {
        this->data = d;
        this->next = NULL;
    }
};

// Helper: Insert into a Circular Linked List (from Lecture 44)
void insertCircularNode(Node* &tail, int element, int d) {
    if (tail == NULL) {
        Node* newNode = new Node(d);
        tail = newNode;
        newNode->next = newNode;
    } else {
        Node* curr = tail;
        while (curr->data != element) {
            curr = curr->next;
        }
        Node* temp = new Node(d);
        temp->next = curr->next;
        curr->next = temp;
    }
}

// Helper: Insert into a Normal (Singly) Linked List
void insertSinglyTail(Node* &head, Node* &tail, int d) {
    Node* temp = new Node(d);
    if (head == NULL) {
        head = temp;
        tail = temp;
        return;
    }
    tail->next = temp;
    tail = temp;
}

//
// APPROACH 1: OPTIMAL POINTER TRAVERSAL (Time: O(N), Space: O(1))
//
bool isCircularList(Node* head) {
    // Empty list is considered circular
    if (head == NULL) {
        return true;
    }

    Node* temp = head->next;

    // Traverse until we either hit NULL or return back to head
    while (temp != NULL && temp != head) {
        temp = temp->next;
    }

    if (temp == head) {
        return true;
    }

    return false;
}

//
// APPROACH 2: USING MAP (Time: O(N), Space: O(N))
//
bool isCircularUsingMap(Node* head) {
    // Empty list is considered circular
    if (head == NULL) {
        return true;
    }

    map<Node*, bool> visited;
    visited[head] = true;

    Node* temp = head->next;
    while (temp != NULL) {
        if (visited[temp] == true) {
            // Circular only if the repeated node is the starting 'head'
            return (temp == head);
        }
        visited[temp] = true;
        temp = temp->next;
    }

    return false;
}

int main() {
    // --- Test Case 1: Empty List ---
    Node* emptyList = NULL;
    cout << "=== Test Case 1: Empty List ===" << endl;
    cout << "Pointer Approach: " << (isCircularList(emptyList) ? "Circular" : "Not Circular") << endl;
    cout << "Map Approach:     " << (isCircularUsingMap(emptyList) ? "Circular" : "Not Circular") << endl;

    // --- Test Case 2: Circular Linked List (3 -> 5 -> 7 -> back to 3) ---
    Node* circularTail = NULL;
    insertCircularNode(circularTail, 5, 3);
    insertCircularNode(circularTail, 3, 5);
    insertCircularNode(circularTail, 5, 7);

    cout << "\n=== Test Case 2: Circular Linked List ===" << endl;
    cout << "Pointer Approach: " << (isCircularList(circularTail) ? "Circular" : "Not Circular") << endl;
    cout << "Map Approach:     " << (isCircularUsingMap(circularTail) ? "Circular" : "Not Circular") << endl;

    // --- Test Case 3: Singly (Non-Circular) Linked List (3 -> 5 -> 7 -> NULL) ---
    Node* singlyHead = NULL;
    Node* singlyTail = NULL;
    insertSinglyTail(singlyHead, singlyTail, 3);
    insertSinglyTail(singlyHead, singlyTail, 5);
    insertSinglyTail(singlyHead, singlyTail, 7);

    cout << "\n=== Test Case 3: Singly (Non-Circular) Linked List ===" << endl;
    cout << "Pointer Approach: " << (isCircularList(singlyHead) ? "Circular" : "Not Circular") << endl;
    cout << "Map Approach:     " << (isCircularUsingMap(singlyHead) ? "Circular" : "Not Circular") << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Empty List ===
Pointer Approach: Circular
Map Approach:     Circular

=== Test Case 2: Circular Linked List ===
Pointer Approach: Circular
Map Approach:     Circular

=== Test Case 3: Singly (Non-Circular) Linked List ===
Pointer Approach: Not Circular
Map Approach:     Not Circular
*/