/*
LECTURE 45 (PROBLEM 1): REVERSE A LINKED LIST

THE GOAL:
- Given the head of a Singly Linked List, reverse the list
  in-place and return the new head.
- Implement ALL THREE approaches covered in the lecture:
  1. Iterative Approach (3 Pointers: prev, curr, forward)
  2. Recursive Approach 1 (Using head, curr, and prev pointers)
  3. Recursive Approach 2 (Pure recursion using subHead)

THE APPROACH:
- Approach 1 (Iterative - Optimal):
  1. Handle edge case: if head == NULL or head->next == NULL, return head.
  2. Initialize prev = NULL, curr = head, forward = NULL.
  3. While curr != NULL:
     - Save the rest of the list: forward = curr->next
     - Reverse the current link:  curr->next = prev
     - Advance pointers:          prev = curr; curr = forward;
  4. Return 'prev' as the new head.

- Approach 2 (Recursive - Helper Function):
  1. Base Case: if curr == NULL -> set head = prev and return.
  2. Save forward = curr->next.
  3. Recursively reverse remaining nodes: solveRecursive(head, forward, curr).
  4. Reverse the link: curr->next = prev.

- Approach 3 (Recursive - Pure Recursion):
  1. Base Case: if head == NULL || head->next == NULL -> return head.
  2. Recursively reverse the remaining sublist starting at head->next
     and capture its new head in 'subHead'.
  3. Point the next node back to current head: head->next->next = head.
  4. Break the old forward link: head->next = NULL.
  5. Return 'subHead'.

HOMEWORK FROM VIDEO:
- Implement a function to reverse a Doubly Linked List.

COMPLEXITY:
- Approach 1 (Iterative):   Time O(N) | Space O(1)
- Approach 2 (Recursive 1): Time O(N) | Space O(N) (Call Stack)
- Approach 3 (Recursive 2): Time O(N) | Space O(N) (Call Stack)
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

// Helper function to insert a new node at the tail
void insertAtTail(Node* &head, Node* &tail, int d) {
    Node* temp = new Node(d);
    if (head == NULL) {
        head = temp;
        tail = temp;
        return;
    }
    tail->next = temp;
    tail = temp;
}

// Helper function to print the linked list
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// ========================================================
// APPROACH 1: ITERATIVE SOLUTION (Time: O(N), Space: O(1))
// ========================================================
Node* reverseIterative(Node* head) {
    // Empty list or single node is already reversed
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* prev = NULL;
    Node* curr = head;
    Node* forward = NULL;

    while (curr != NULL) {
        forward = curr->next; // Store next node before breaking link
        curr->next = prev;    // Reverse current node's pointer
        prev = curr;          // Move prev one step forward
        curr = forward;       // Move curr one step forward
    }

    return prev; // 'prev' is now pointing to the new head
}

// ========================================================
// APPROACH 2: RECURSIVE SOLUTION 1 (Time: O(N), Space: O(N))
// ========================================================
void solveRecursive(Node* &head, Node* curr, Node* prev) {
    // Base Case: Reached the end of the list
    if (curr == NULL) {
        head = prev;
        return;
    }

    Node* forward = curr->next;
    solveRecursive(head, forward, curr);
    curr->next = prev;
}

Node* reverseRecursive1(Node* head) {
    Node* curr = head;
    Node* prev = NULL;
    solveRecursive(head, curr, prev);
    return head;
}

// ========================================================
// APPROACH 3: RECURSIVE SOLUTION 2 (Time: O(N), Space: O(N))
// ========================================================
Node* reverseRecursive2(Node* head) {
    // Base Case: Empty list or single node
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // Recursively reverse the rest of the list and get its head
    Node* subHead = reverseRecursive2(head->next);

    // Reverse the link between head and head->next
    head->next->next = head;
    head->next = NULL;

    return subHead;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;

    // Build list: 3 -> 5 -> 7 -> 9 -> NULL
    insertAtTail(head, tail, 3);
    insertAtTail(head, tail, 5);
    insertAtTail(head, tail, 7);
    insertAtTail(head, tail, 9);

    cout << "Original Linked List:             ";
    printList(head);

    // Test Approach 1: Iterative
    head = reverseIterative(head);
    cout << "After Approach 1 (Iterative):     ";
    printList(head);

    // Test Approach 2: Recursive 1 (reverses it back to original order)
    head = reverseRecursive1(head);
    cout << "After Approach 2 (Recursive 1):   ";
    printList(head);

    // Test Approach 3: Recursive 2 (reverses it again)
    head = reverseRecursive2(head);
    cout << "After Approach 3 (Recursive 2):   ";
    printList(head);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Linked List:             3 -> 5 -> 7 -> 9 -> NULL
After Approach 1 (Iterative):     9 -> 7 -> 5 -> 3 -> NULL
After Approach 2 (Recursive 1):   3 -> 5 -> 7 -> 9 -> NULL
After Approach 3 (Recursive 2):   9 -> 7 -> 5 -> 3 -> NULL
*/