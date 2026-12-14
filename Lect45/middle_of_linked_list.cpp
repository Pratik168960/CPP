/*
LECTURE 45 (PROBLEM 2): MIDDLE OF A LINKED LIST

THE GOAL:
- Given the head of a Singly Linked List, find and return
  the middle node.
- If the list has an even number of nodes, return the second
  (right-side) middle node.
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Length-Based Traversal (Two-Pass)
  2. Approach 2: Fast & Slow Pointer (Single-Pass Optimized)

THE APPROACH:
- Approach 1 (Length-Based):
  1. Traverse the entire list to compute its total length 'len'.
  2. Calculate the 0-based steps to the middle: steps = len / 2.
     - Odd length 5  -> 5 / 2 = 2 steps from head -> 3rd node.
     - Even length 6 -> 6 / 2 = 3 steps from head -> 4th node (right middle).
  3. Start at head, move 'steps' times, and return the node.

- Approach 2 (Fast & Slow Pointer - Optimal Single Pass):
  1. Edge Cases:
     - Empty list or 1 node (head == NULL || head->next == NULL) -> return head.
     - 2 nodes (head->next->next == NULL) -> return head->next.
  2. Initialize slow = head and fast = head->next.
  3. While fast != NULL:
     - Move fast 1 step: fast = fast->next.
     - If fast != NULL, move fast 1 more step: fast = fast->next.
     - Move slow 1 step: slow = slow->next.
  4. When fast reaches NULL, slow is guaranteed to be at the middle node.

COMPLEXITY:
- Approach 1 (Length-Based): Time O(N) [O(N) + O(N/2)] | Space O(1)
- Approach 2 (Fast & Slow):  Time O(N) [O(N/2) single pass] | Space O(1)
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
// APPROACH 1: LENGTH-BASED APPROACH (Time: O(N), Space: O(1))
// ========================================================
int getLength(Node* head) {
    int len = 0;
    while (head != NULL) {
        len++;
        head = head->next;
    }
    return len;
}

Node* findMiddleByLength(Node* head) {
    int len = getLength(head);
    int steps = len / 2;

    Node* temp = head;
    int cnt = 0;
    while (cnt < steps) {
        temp = temp->next;
        cnt++;
    }
    return temp;
}

// ========================================================
// APPROACH 2: FAST & SLOW POINTERS (Time: O(N/2), Space: O(1))
// ========================================================
Node* findMiddleTwoPointer(Node* head) {
    // Edge Case 1: Empty list or single node
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // Edge Case 2: Only 2 nodes -> return the second node
    if (head->next->next == NULL) {
        return head->next;
    }

    Node* slow = head;
    Node* fast = head->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            fast = fast->next;
        }
        slow = slow->next;
    }

    return slow;
}

int main() {
    // --- Test Case 1: Odd Length List (1 -> 2 -> 3 -> 4 -> 5) ---
    Node* oddHead = NULL;
    Node* oddTail = NULL;
    for (int i = 1; i <= 5; i++) {
        insertAtTail(oddHead, oddTail, i);
    }

    cout << "=== Test Case 1: Odd Length List ===" << endl;
    cout << "List: ";
    printList(oddHead);
    cout << "Middle (Approach 1 - Length):      " << findMiddleByLength(oddHead)->data << endl;
    cout << "Middle (Approach 2 - Fast & Slow): " << findMiddleTwoPointer(oddHead)->data << endl;

    // --- Test Case 2: Even Length List (1 -> 2 -> 3 -> 4 -> 5 -> 6) ---
    Node* evenHead = NULL;
    Node* evenTail = NULL;
    for (int i = 1; i <= 6; i++) {
        insertAtTail(evenHead, evenTail, i);
    }

    cout << "\n=== Test Case 2: Even Length List ===" << endl;
    cout << "List: ";
    printList(evenHead);
    cout << "Middle (Approach 1 - Length):      " << findMiddleByLength(evenHead)->data << endl;
    cout << "Middle (Approach 2 - Fast & Slow): " << findMiddleTwoPointer(evenHead)->data << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Odd Length List ===
List: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
Middle (Approach 1 - Length):      3
Middle (Approach 2 - Fast & Slow): 3

=== Test Case 2: Even Length List ===
List: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL
Middle (Approach 1 - Length):      4
Middle (Approach 2 - Fast & Slow): 4
*/