/*
LECTURE 49 (PROBLEM 1): SORT 0s, 1s, AND 2s IN A LINKED LIST

THE GOAL:
- Given a Singly Linked List containing only 0s, 1s, and 2s,
  sort the list in ascending order.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Count & Overwrite Data (Data Replacement)
  2. Approach 2: Separate Lists & Merge Links using Dummy Nodes
                 (When Data Replacement is NOT allowed)

THE APPROACH:
- Approach 1 (Data Replacement):
  1. Traverse the list once and count occurrences of 0, 1, and 2
     (zeroCount, oneCount, twoCount).
  2. Traverse the list a second time from head:
     - Overwrite node data with 0 while zeroCount > 0.
     - Overwrite node data with 1 while oneCount > 0.
     - Overwrite node data with 2 while twoCount > 0.

- Approach 2 (Pointer/Link Manipulation - No Data Replacement):
  1. Create 3 dummy nodes (-1) with head and tail pointers for 0s, 1s, and 2s:
     (zeroHead/zeroTail, oneHead/oneTail, twoHead/twoTail).
  2. Traverse the original list with 'curr'. Based on curr->data, attach
     'curr' to the tail of the matching sublist using insertAtTail().
  3. Merge the 3 sublists cleanly:
     - If the 1s list is non-empty (oneHead->next != NULL):
         zeroTail->next = oneHead->next;
     - Else (1s list is empty — crucial edge case!):
         zeroTail->next = twoHead->next;
     - Connect 1s tail to 2s start: oneTail->next = twoHead->next;
     - Terminate the final list:    twoTail->next = NULL;
  4. Update head = zeroHead->next.
  5. Delete all 3 dummy nodes to prevent memory leaks.

TRACE EXAMPLE:
- Input:  1 -> 0 -> 2 -> 1 -> 2 -> NULL
- Output: 0 -> 1 -> 1 -> 2 -> 2 -> NULL
- Edge Case (No 1s): 2 -> 0 -> 2 -> 0 -> NULL -> 0 -> 0 -> 2 -> 2 -> NULL

COMPLEXITY:
- Approach 1 (Counting):          Time O(N) | Space O(1)
- Approach 2 (Link Manipulation): Time O(N) | Space O(1)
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

// Helper: Insert a new node at the tail of a Linked List
void insertNodeAtTail(Node* &head, Node* &tail, int d) {
    Node* temp = new Node(d);
    if (head == NULL) {
        head = temp;
        tail = temp;
        return;
    }
    tail->next = temp;
    tail = temp;
}

// Helper: Print the Linked List
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// ========================================================
// APPROACH 1: COUNTING & DATA REPLACEMENT (Time: O(N), Space: O(1))
// ========================================================
Node* sortListDataReplacement(Node* head) {
    int zeroCount = 0;
    int oneCount = 0;
    int twoCount = 0;

    // Pass 1: Count 0s, 1s, and 2s
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == 0) {
            zeroCount++;
        } else if (temp->data == 1) {
            oneCount++;
        } else if (temp->data == 2) {
            twoCount++;
        }
        temp = temp->next;
    }

    // Pass 2: Overwrite node values in sorted order
    temp = head;
    while (temp != NULL) {
        if (zeroCount != 0) {
            temp->data = 0;
            zeroCount--;
        } else if (oneCount != 0) {
            temp->data = 1;
            oneCount--;
        } else if (twoCount != 0) {
            temp->data = 2;
            twoCount--;
        }
        temp = temp->next;
    }

    return head;
}

// ========================================================
// APPROACH 2: LINK MANIPULATION WITH DUMMY NODES (Time: O(N), Space: O(1))
//             (Used when Data Replacement is NOT allowed)
// ========================================================
void attachAtTail(Node* &tail, Node* curr) {
    tail->next = curr;
    tail = curr;
}

Node* sortListChangeLinks(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    // Step 1: Create dummy nodes for 0s, 1s, and 2s sublists
    Node* zeroHead = new Node(-1);
    Node* zeroTail = zeroHead;
    Node* oneHead = new Node(-1);
    Node* oneTail = oneHead;
    Node* twoHead = new Node(-1);
    Node* twoTail = twoHead;

    // Step 2: Populate the 3 separate sublists
    Node* curr = head;
    while (curr != NULL) {
        int value = curr->data;

        if (value == 0) {
            attachAtTail(zeroTail, curr);
        } else if (value == 1) {
            attachAtTail(oneTail, curr);
        } else if (value == 2) {
            attachAtTail(twoTail, curr);
        }

        curr = curr->next;
    }

    // Step 3: Merge the 3 sublists
    if (oneHead->next != NULL) {
        // 1s sublist is NOT empty
        zeroTail->next = oneHead->next;
    } else {
        // 1s sublist IS empty -> link 0s tail directly to 2s start
        zeroTail->next = twoHead->next;
    }

    oneTail->next = twoHead->next;
    twoTail->next = NULL;

    // Step 4: Set up new head
    head = zeroHead->next;

    // Step 5: Delete dummy nodes to avoid memory leaks
    delete zeroHead;
    delete oneHead;
    delete twoHead;

    return head;
}

int main() {
    int arr1[] = {1, 0, 2, 1, 2};

    // --- Test Approach 1: Data Replacement ---
    Node* head1 = NULL;
    Node* tail1 = NULL;
    for (int val : arr1) {
        insertNodeAtTail(head1, tail1, val);
    }

    cout << "=== Approach 1: Data Replacement ===" << endl;
    cout << "Original List: ";
    printList(head1);
    head1 = sortListDataReplacement(head1);
    cout << "Sorted List:   ";
    printList(head1);

    // --- Test Approach 2: Link Manipulation (Normal Case) ---
    Node* head2 = NULL;
    Node* tail2 = NULL;
    for (int val : arr1) {
        insertNodeAtTail(head2, tail2, val);
    }

    cout << "\n=== Approach 2: Link Manipulation (Normal Case) ===" << endl;
    cout << "Original List: ";
    printList(head2);
    head2 = sortListChangeLinks(head2);
    cout << "Sorted List:   ";
    printList(head2);

    // --- Test Approach 2: Edge Case (No 1s present in list) ---
    int arrNoOnes[] = {2, 0, 2, 0};
    Node* head3 = NULL;
    Node* tail3 = NULL;
    for (int val : arrNoOnes) {
        insertNodeAtTail(head3, tail3, val);
    }

    cout << "\n=== Approach 2: Edge Case (1s List is Empty) ===" << endl;
    cout << "Original List: ";
    printList(head3);
    head3 = sortListChangeLinks(head3);
    cout << "Sorted List:   ";
    printList(head3);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Approach 1: Data Replacement ===
Original List: 1 -> 0 -> 2 -> 1 -> 2 -> NULL
Sorted List:   0 -> 1 -> 1 -> 2 -> 2 -> NULL

=== Approach 2: Link Manipulation (Normal Case) ===
Original List: 1 -> 0 -> 2 -> 1 -> 2 -> NULL
Sorted List:   0 -> 1 -> 1 -> 2 -> 2 -> NULL

=== Approach 2: Edge Case (1s List is Empty) ===
Original List: 2 -> 0 -> 2 -> 0 -> NULL
Sorted List:   0 -> 0 -> 2 -> 2 -> NULL
*/