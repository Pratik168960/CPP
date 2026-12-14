/*
LECTURE 46 (PROBLEM 1): REVERSE LINKED LIST IN K-GROUPS

THE GOAL:
- Given the head of a Singly Linked List and an integer 'k',
  reverse the nodes of the list in groups of size 'k' and
  return the new head of the modified list.

THE APPROACH (Iteration + Recursion):
- Base Case:
  If head == NULL -> return NULL.
- Step 1 (Reverse the first 'k' nodes iteratively):
  1. Initialize next = NULL, curr = head, prev = NULL, count = 0.
  2. Loop while (curr != NULL && count < k):
     - Save next node:  next = curr->next
     - Reverse pointer: curr->next = prev
     - Advance:         prev = curr; curr = next;
     - Increment:       count++
- Step 2 (Recursively reverse the remaining list):
  - After reversing the first 'k' nodes, the original 'head' is now the
    LAST node of this reversed group.
  - If (next != NULL), recursively reverse the remaining list starting
    at 'next' and connect it to head->next:
      head->next = kReverse(next, k);
- Step 3 (Return the new head of this group):
  - Return 'prev', which now points to the first node of the reversed group.

TRACE EXAMPLE (List: 3 -> 2 -> 7 -> 8 -> 9 -> 11):
- For k = 2: [3, 2] [7, 8] [9, 11] -> 2 -> 3 -> 8 -> 7 -> 11 -> 9 -> NULL
- For k = 3: [3, 2, 7] [8, 9, 11]  -> 7 -> 2 -> 3 -> 11 -> 9 -> 8 -> NULL

COMPLEXITY:
- Time Complexity:  O(N) — each node is visited and reversed exactly once.
- Space Complexity: O(N) — recursion call stack takes O(N / k) frames -> O(N).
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

// Reverse the Linked List in groups of size 'k'
Node* kReverse(Node* head, int k) {
    // Base Case: Empty list
    if (head == NULL) {
        return NULL;
    }

    // Step 1: Reverse first 'k' nodes iteratively
    Node* next = NULL;
    Node* curr = head;
    Node* prev = NULL;
    int count = 0;

    while (curr != NULL && count < k) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
        count++;
    }

    // Step 2: Recursion handles the remaining list and links it to original 'head'
    if (next != NULL) {
        head->next = kReverse(next, k);
    }

    // Step 3: Return the new head of the reversed list
    return prev;
}

int main() {
    // --- Test Case 1: k = 2 ---
    Node* head1 = NULL;
    Node* tail1 = NULL;
    int arr[] = {3, 2, 7, 8, 9, 11};

    for (int val : arr) {
        insertAtTail(head1, tail1, val);
    }

    cout << "=== Test Case 1 (k = 2) ===" << endl;
    cout << "Original List: ";
    printList(head1);

    head1 = kReverse(head1, 2);
    cout << "Reversed (k=2): ";
    printList(head1);

    // --- Test Case 2: k = 3 ---
    Node* head2 = NULL;
    Node* tail2 = NULL;

    for (int val : arr) {
        insertAtTail(head2, tail2, val);
    }

    cout << "\n=== Test Case 2 (k = 3) ===" << endl;
    cout << "Original List: ";
    printList(head2);

    head2 = kReverse(head2, 3);
    cout << "Reversed (k=3): ";
    printList(head2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1 (k = 2) ===
Original List: 3 -> 2 -> 7 -> 8 -> 9 -> 11 -> NULL
Reversed (k=2): 2 -> 3 -> 8 -> 7 -> 11 -> 9 -> NULL

=== Test Case 2 (k = 3) ===
Original List: 3 -> 2 -> 7 -> 8 -> 9 -> 11 -> NULL
Reversed (k=3): 7 -> 2 -> 3 -> 11 -> 9 -> 8 -> NULL
*/