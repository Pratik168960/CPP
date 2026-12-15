/*
LECTURE 48 (PROBLEM 1): REMOVE DUPLICATES FROM A SORTED
LINKED LIST

THE GOAL:
- Given the head of a Singly Linked List sorted in ascending
  order, remove all duplicate nodes so that each element appears
  only once, and return the updated head.

THE APPROACH:
- Edge Case:
  If head == NULL -> return NULL (empty list).
- Initialize a pointer: Node* curr = head.
- Loop while (curr != NULL):
  1. Check if (curr->next != NULL && curr->data == curr->next->data):
     - Save the node after the duplicate: Node* next_next = curr->next->next
     - Save the duplicate node to free:   Node* nodeToDelete = curr->next
     - Free the duplicate node's memory:  delete nodeToDelete
     - Rewire the link:                   curr->next = next_next
     - IMPORTANT: Do NOT move 'curr' forward yet, because there could be
       more consecutive duplicates with the same value (e.g., 3 -> 3 -> 3).
  2. Else (values are different or curr is the last node):
     - Advance 'curr' one step forward: curr = curr->next.
- Return head.

TRACE EXAMPLE:
- Input:  1 -> 2 -> 2 -> 3 -> 3 -> 3 -> 4 -> NULL
- Output: 1 -> 2 -> 3 -> 4 -> NULL

COMPLEXITY:
- Time Complexity:  O(N) — single traversal of the entire list.
- Space Complexity: O(1) — only a few constant pointers are used.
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

// Remove duplicates from a Sorted Singly Linked List
Node* uniqueSortedList(Node* head) {
    // Empty list edge case
    if (head == NULL) {
        return NULL;
    }

    // Non-empty list
    Node* curr = head;

    while (curr != NULL) {
        if ((curr->next != NULL) && curr->data == curr->next->data) {
            Node* next_next = curr->next->next;
            Node* nodeToDelete = curr->next;
            delete nodeToDelete;
            curr->next = next_next;
        } else {
            // Not equal -> move forward
            curr = curr->next;
        }
    }

    return head;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;

    // Build sorted list with duplicates: 1 -> 2 -> 2 -> 3 -> 3 -> 3 -> 4 -> NULL
    int arr[] = {1, 2, 2, 3, 3, 3, 4};
    for (int val : arr) {
        insertAtTail(head, tail, val);
    }

    cout << "Original Sorted List: ";
    printList(head);

    head = uniqueSortedList(head);

    cout << "After Removing Duplicates: ";
    printList(head);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Sorted List: 1 -> 2 -> 2 -> 3 -> 3 -> 3 -> 4 -> NULL
After Removing Duplicates: 1 -> 2 -> 3 -> 4 -> NULL
*/