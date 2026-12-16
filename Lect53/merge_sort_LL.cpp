/*
LECTURE 53 (PROBLEM 1): MERGE SORT IN A LINKED LIST

THE GOAL:
- Sort an unsorted Singly Linked List in O(N log N) time
  without replacing node data (by rewiring next pointers).

THE APPROACH (Divide & Conquer):
- Base Case:
  If head == NULL || head->next == NULL -> list is already sorted, return head.
- Step 1 (Find Middle Node - findMid):
  Use Fast & Slow pointers (slow = head, fast = head->next).
  Advance slow by 1 and fast by 2 while (fast != NULL && fast->next != NULL).
  Return 'slow' as the middle node.
- Step 2 (Split List into Two Halves):
  - Node* left = head;
  - Node* right = mid->next;
  - mid->next = NULL; (detach the first half cleanly)
- Step 3 (Recursively Sort Both Halves):
  - left = mergeSort(left);
  - right = mergeSort(right);
- Step 4 (Merge Both Sorted Halves - merge):
  - If left == NULL  -> return right.
  - If right == NULL -> return left.
  - Create a dummy node 'ans = new Node(-1)' and 'temp = ans'.
  - Compare left->data and right->data, attach the smaller node to temp->next,
    and advance pointers until one list finishes.
  - Attach any remaining nodes from 'left' or 'right'.
  - Save result = ans->next, delete the dummy node, and return result.

INTERVIEW HOMEWORK QUESTION:
- Why is Merge Sort preferred over Quick Sort for Linked Lists?
  1. Quick Sort relies on O(1) random access (indexing) for fast pivot
     partitioning, which Linked Lists do not support (O(N) sequential access).
  2. Unlike Arrays, Merge Sort on Linked Lists needs NO O(N) auxiliary array
     because nodes are relinked in-place.
  3. Merge Sort is stable and guarantees O(N log N) even in the worst case,
     whereas Quick Sort can degrade to O(N^2).

TRACE EXAMPLE:
- Input:  3 -> 5 -> 1 -> 2 -> 9 -> NULL
- Split:  [3 -> 5 -> 1] and [2 -> 9]
- Output: 1 -> 2 -> 3 -> 5 -> 9 -> NULL

COMPLEXITY:
- Time Complexity:  O(N log N) — log N split levels, O(N) merge work per level.
- Space Complexity: O(log N)   — recursion call stack depth (no extra node array).
*/

#include <iostream>
#include <vector>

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

// Helper: Insert a new node at the tail of a Singly Linked List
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

// Helper: Print the Linked List
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// Step 1 Helper: Find the middle node using Fast & Slow pointers
Node* findMid(Node* head) {
    Node* slow = head;
    Node* fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Step 4 Helper: Merge two sorted Linked Lists using a dummy node
Node* merge(Node* left, Node* right) {
    if (left == NULL) {
        return right;
    }
    if (right == NULL) {
        return left;
    }

    // Create dummy node to simplify head handling
    Node* ans = new Node(-1);
    Node* temp = ans;

    // Merge both lists in ascending order
    while (left != NULL && right != NULL) {
        if (left->data < right->data) {
            temp->next = left;
            temp = left;
            left = left->next;
        } else {
            temp->next = right;
            temp = right;
            right = right->next;
        }
    }

    // Attach remaining elements from left sublist (if any)
    while (left != NULL) {
        temp->next = left;
        temp = left;
        left = left->next;
    }

    // Attach remaining elements from right sublist (if any)
    while (right != NULL) {
        temp->next = right;
        temp = right;
        right = right->next;
    }

    // Extract actual head and free dummy node
    Node* result = ans->next;
    ans->next = NULL;
    delete ans;

    return result;
}

// Main Merge Sort function for Linked List
Node* mergeSort(Node* head) {
    // Base Case: Empty list or single node
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // Step 1: Find middle node
    Node* mid = findMid(head);

    // Step 2: Break Linked List into two halves
    Node* left = head;
    Node* right = mid->next;
    mid->next = NULL;

    // Step 3: Recursively sort both halves
    left = mergeSort(left);
    right = mergeSort(right);

    // Step 4: Merge both sorted halves
    Node* result = merge(left, right);

    return result;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;

    vector<int> values = {3, 5, 1, 2, 9, 4};
    for (int val : values) {
        insertAtTail(head, tail, val);
    }

    cout << "Original Unsorted List: ";
    printList(head);

    head = mergeSort(head);

    cout << "Sorted List (MergeSort): ";
    printList(head);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Unsorted List: 3 -> 5 -> 1 -> 2 -> 9 -> 4 -> NULL
Sorted List (MergeSort): 1 -> 2 -> 3 -> 4 -> 5 -> 9 -> NULL
*/ 