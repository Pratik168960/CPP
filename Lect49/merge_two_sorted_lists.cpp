/*
LECTURE 49 (PROBLEM 2): MERGE TWO SORTED LINKED LISTS

THE GOAL:
- Given the heads of two sorted Singly Linked Lists ('first' and 'second'),
  merge them in-place into a single sorted Linked List using O(1) extra space
  and return the head of the merged list.

THE APPROACH (In-Place Window Insertion):
- Step 1 (Handle Empty Lists):
  - If first == NULL  -> return second.
  - If second == NULL -> return first.

- Step 2 (Ensure 'first' always starts with the smaller head):
  - If (first->data <= second->data) -> return solve(first, second);
  - Else                             -> return solve(second, first);

- Step 3 (Inside solve(first, second)):
  1. Crucial Single-Node Edge Case:
     If 'first' has only ONE element (first->next == NULL):
     Simply attach 'second' directly after 'first' (first->next = second)
     and return 'first'.
  2. Maintain 4 pointers:
     - curr1 = first, next1 = curr1->next (current window in first list)
     - curr2 = second, next2 = curr2->next (current node in second list)
  3. Loop while (next1 != NULL && curr2 != NULL):
     - If curr2->data lies within [curr1->data, next1->data]:
       * Insert curr2 between curr1 and next1:
           curr1->next = curr2;
           next2 = curr2->next;
           curr2->next = next1;
       * Advance pointers:
           curr1 = curr2;
           curr2 = next2;
     - Else (curr2->data is larger than next1->data):
       * Shift window one step forward in the first list:
           curr1 = next1;
           next1 = next1->next;
       * If next1 == NULL (reached end of first list):
           Attach all remaining nodes of second list (curr1->next = curr2)
           and return first.
  4. Return first.

TRACE EXAMPLE:
- List 1: 1 -> 3 -> 5 -> NULL
- List 2: 2 -> 4 -> 5 -> NULL
- Merged: 1 -> 2 -> 3 -> 4 -> 5 -> 5 -> NULL

COMPLEXITY:
- Time Complexity:  O(N + M) — each node in both lists is visited at most once.
- Space Complexity: O(1)     — merged in-place using only constant pointers.
*/

#include <iostream>

using namespace std;

// Template Node class (matches CodeStudio's generic Node<T> shown in the video)
template <typename T>
class Node {
public:
    T data;
    Node* next;

    Node(T data) {
        this->data = data;
        this->next = NULL;
    }
};

// Helper: Insert a new node at the tail of a Linked List
void insertAtTail(Node<int>* &head, Node<int>* &tail, int d) {
    Node<int>* temp = new Node<int>(d);
    if (head == NULL) {
        head = temp;
        tail = temp;
        return;
    }
    tail->next = temp;
    tail = temp;
}

// Helper: Print the Linked List
void printList(Node<int>* head) {
    Node<int>* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// Core merge helper assuming first->data <= second->data
Node<int>* solve(Node<int>* first, Node<int>* second) {
    // Crucial Edge Case: If only 1 element is present in the first list
    if (first->next == NULL) {
        first->next = second;
        return first;
    }

    Node<int>* curr1 = first;
    Node<int>* next1 = curr1->next;
    Node<int>* curr2 = second;
    Node<int>* next2 = curr2->next;

    while (next1 != NULL && curr2 != NULL) {
        if ((curr2->data >= curr1->data) && (curr2->data <= next1->data)) {
            // Insert curr2 node between curr1 and next1
            curr1->next = curr2;
            next2 = curr2->next;
            curr2->next = next1;

            // Update pointers
            curr1 = curr2;
            curr2 = next2;
        } else {
            // Move window one step ahead in the first list
            curr1 = next1;
            next1 = next1->next;

            // If first list is exhausted, attach remaining second list
            if (next1 == NULL) {
                curr1->next = curr2;
                return first;
            }
        }
    }

    return first;
}

// Main function to merge two sorted linked lists
Node<int>* sortTwoLists(Node<int>* first, Node<int>* second) {
    if (first == NULL) {
        return second;
    }
    if (second == NULL) {
        return first;
    }

    if (first->data <= second->data) {
        return solve(first, second);
    } else {
        return solve(second, first);
    }
}

int main() {
    // --- Test Case 1: Standard Merge (Video Example) ---
    Node<int>* head1 = NULL;
    Node<int>* tail1 = NULL;
    insertAtTail(head1, tail1, 1);
    insertAtTail(head1, tail1, 3);
    insertAtTail(head1, tail1, 5);

    Node<int>* head2 = NULL;
    Node<int>* tail2 = NULL;
    insertAtTail(head2, tail2, 2);
    insertAtTail(head2, tail2, 4);
    insertAtTail(head2, tail2, 5);

    cout << "=== Test Case 1: Standard Merge ===" << endl;
    cout << "List 1: ";
    printList(head1);
    cout << "List 2: ";
    printList(head2);

    Node<int>* merged1 = sortTwoLists(head1, head2);
    cout << "Merged: ";
    printList(merged1);

    // --- Test Case 2: Edge Case (Single Element in Smaller List) ---
    Node<int>* singleHead = NULL;
    Node<int>* singleTail = NULL;
    insertAtTail(singleHead, singleTail, 5);

    Node<int>* multiHead = NULL;
    Node<int>* multiTail = NULL;
    insertAtTail(multiHead, multiTail, 6);
    insertAtTail(multiHead, multiTail, 8);

    cout << "\n=== Test Case 2: Single-Node First List Edge Case ===" << endl;
    cout << "List 1: ";
    printList(singleHead);
    cout << "List 2: ";
    printList(multiHead);

    Node<int>* merged2 = sortTwoLists(singleHead, multiHead);
    cout << "Merged: ";
    printList(merged2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Standard Merge ===
List 1: 1 -> 3 -> 5 -> NULL
List 2: 2 -> 4 -> 5 -> NULL
Merged: 1 -> 2 -> 3 -> 4 -> 5 -> 5 -> NULL

=== Test Case 2: Single-Node First List Edge Case ===
List 1: 5 -> NULL
List 2: 6 -> 8 -> NULL
Merged: 5 -> 6 -> 8 -> NULL
*/