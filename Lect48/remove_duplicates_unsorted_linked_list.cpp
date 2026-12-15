/*
LECTURE 48 (PROBLEM 2): REMOVE DUPLICATES FROM AN
UNSORTED LINKED LIST

THE GOAL:
- Given the head of an Unsorted Singly Linked List, remove all
  duplicate nodes while preserving the first occurrence of each
  element, and return the updated head.
- Implement the approaches discussed in the lecture:
  1. Approach 1: Nested Loops (O(N^2) Time | O(1) Space)
  2. Approach 2: Sort + Sorted Duplicate Removal (O(N log N) Time — noted)
  3. Approach 3: Visited Map (O(N) Time | O(N) Space — Optimal Time)

THE APPROACH:
- Approach 1 (Nested Loops - No Extra Space):
  1. Fix an outer pointer 'curr = head'.
  2. For each 'curr', scan all subsequent nodes using 'prev = curr'
     and 'temp = curr->next'.
  3. Whenever temp->data == curr->data:
     - Unlink 'temp': prev->next = temp->next
     - Delete 'temp' and move 'temp = prev->next'
  4. Otherwise, advance both 'prev = temp' and 'temp = temp->next'.
  5. Advance 'curr = curr->next' and repeat until curr == NULL.

- Approach 2 (Sort + Remove Duplicates from Sorted List):
  1. Sort the linked list in O(N log N) using Merge Sort.
  2. Apply the O(N) sorted duplicate removal logic from Problem 1.
  - Note: This approach does NOT preserve the original relative order.

- Approach 3 (Using unordered_map<int, bool> - Single Pass):
  1. Maintain an unordered_map<int, bool> visited to track seen values.
  2. Use two pointers: 'prev = NULL' and 'curr = head'.
  3. Traverse while (curr != NULL):
     - If visited[curr->data] is true (duplicate found):
       * Unlink 'curr': prev->next = curr->next
       * Delete 'curr' and move 'curr = prev->next'
     - Else (first time seeing this value):
       * Mark visited[curr->data] = true
       * Advance 'prev = curr' and 'curr = curr->next'

TRACE EXAMPLE:
- Input:  4 -> 2 -> 5 -> 4 -> 2 -> 2 -> NULL
- Output: 4 -> 2 -> 5 -> NULL

COMPLEXITY:
- Approach 1 (Nested Loops): Time O(N^2)     | Space O(1)
- Approach 2 (Sort + Scan):  Time O(N log N) | Space O(1) / O(log N)
- Approach 3 (Hash Map):     Time O(N)       | Space O(N)
*/

#include <iostream>
#include <unordered_map>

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

//
// APPROACH 1: NESTED LOOPS (Time: O(N^2), Space: O(1))
//
Node* removeDuplicatesNestedLoop(Node* head) {
    if(head == NULL){
        return NULL;
    }

    Node *curr = head;

    while(curr != NULL){
        Node *temp = curr->next;
        Node *prev = curr;

        while(temp != NULL){
            if(curr->data == temp->data){
                Node *nodeToDelete = temp;
                prev->next = temp->next;
                temp = temp->next;
                delete nodeToDelete;
            }
            else {
                temp = temp->next;
                prev = prev->next;
            }
        }

        curr = curr->next;
    }

    return head;
}

//
// APPROACH 3: USING UNORDERED MAP (Time: O(N), Space: O(N))
//
Node* removeDuplicatesUsingMap(Node* head) {
    if(head == NULL){
        return NULL;
    }

    unordered_map<int, bool> visited;

    Node *curr = head;
    Node *prev = NULL;


    while(curr != NULL){
        if(visited[curr->data] == true){
            prev->next = curr->next;
            Node *nodeToDelete = curr;
            curr = prev->next;
            delete nodeToDelete;
        } else {
            visited[curr->data] = true;
            prev = curr;
            curr = curr->next;

        }
    }

    return head;
}

int main() {
    int arr[] = {4, 2, 5, 4, 2, 2};

    // --- Test Approach 1: Nested Loops ---
    Node* head1 = NULL;
    Node* tail1 = NULL;
    for (int val : arr) {
        insertAtTail(head1, tail1, val);
    }

    cout << "=== Approach 1: Nested Loops (O(N^2) Time, O(1) Space) ===" << endl;
    cout << "Original Unsorted List: ";
    printList(head1);
    head1 = removeDuplicatesNestedLoop(head1);
    cout << "After Removing Duplicates: ";
    printList(head1);

    // --- Test Approach 3: Hash Map ---
    Node* head2 = NULL;
    Node* tail2 = NULL;
    for (int val : arr) {
        insertAtTail(head2, tail2, val);
    }

    cout << "\n=== Approach 3: Hash Map (O(N) Time, O(N) Space) ===" << endl;
    cout << "Original Unsorted List: ";
    printList(head2);
    head2 = removeDuplicatesUsingMap(head2);
    cout << "After Removing Duplicates: ";
    printList(head2);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Approach 1: Nested Loops (O(N^2) Time, O(1) Space) ===
Original Unsorted List: 4 -> 2 -> 5 -> 4 -> 2 -> 2 -> NULL
After Removing Duplicates: 4 -> 2 -> 5 -> NULL

=== Approach 3: Hash Map (O(N) Time, O(N) Space) ===
Original Unsorted List: 4 -> 2 -> 5 -> 4 -> 2 -> 2 -> NULL
After Removing Duplicates: 4 -> 2 -> 5 -> NULL
*/