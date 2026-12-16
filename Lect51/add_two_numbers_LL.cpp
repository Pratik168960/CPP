/*
LECTURE 51: ADD TWO NUMBERS REPRESENTED BY LINKED LISTS

THE GOAL:
- Given two numbers represented by two Singly Linked Lists (where
  the Most Significant Digit is at the head), add the two numbers
  and return the sum as a new Singly Linked List.
- Implement BOTH code versions covered in the lecture:
  1. Approach 1: Step-by-Step 4-Loop Implementation
  2. Approach 2: Clean Generic Single-Loop Implementation

THE APPROACH:
- Why Reverse First?
  Standard arithmetic addition starts from the rightmost (least significant)
  digit so carry can propagate leftward. Since a Singly Linked List only
  allows forward traversal from head, we reverse both lists first.
- 3-Step Process:
  1. Reverse both input lists ('first' and 'second').
  2. Traverse from left to right with 'carry = 0':
     - Compute sum = carry + val1 + val2
     - Extract digit: digit = sum % 10 -> insert at tail of answer list
     - Update carry:  carry = sum / 10
     - Continue until BOTH lists are exhausted AND carry becomes 0.
  3. Reverse the resulting answer list so the Most Significant Digit
     is back at the head, and return it.

VARIATION / HOMEWORK FROM VIDEO:
- "Add 1 to a number represented by a Linked List":
  Simply pass the given list as 'first' and a single-node list (1 -> NULL)
  as 'second' to the exact same addTwoLists() function!

TRACE EXAMPLE (45 + 345 = 390):
- Input:  first = 4 -> 5 -> NULL, second = 3 -> 4 -> 5 -> NULL
- Step 1 (Reverse inputs):
          first = 5 -> 4 -> NULL, second = 5 -> 4 -> 3 -> NULL
- Step 2 (Digit-by-digit addition):
          * 5 + 5 + 0 = 10 -> digit = 0, carry = 1 -> ans: 0
          * 4 + 4 + 1 = 9  -> digit = 9, carry = 0 -> ans: 0 -> 9
          * 0 + 3 + 0 = 3  -> digit = 3, carry = 0 -> ans: 0 -> 9 -> 3
- Step 3 (Reverse answer):
          ans = 3 -> 9 -> 0 -> NULL

COMPLEXITY:
- Time Complexity:  O(M + N) — reversing takes O(M) + O(N), addition takes
                    O(max(M, N)), and reversing answer takes O(max(M, N)).
- Space Complexity: O(max(M, N)) — to store the newly created answer Linked List.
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

// Helper: Insert a new node at the tail of a Linked List
void insertAtTail(Node* &head, Node* &tail, int val) {
    Node* temp = new Node(val);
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

// Helper: Reverse a Linked List iteratively and return the new head
Node* reverseList(Node* head) {
    Node* curr = head;
    Node* prev = NULL;
    Node* next = NULL;

    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    return prev;
}

// ========================================================
// APPROACH 1: 4-LOOP STEP-BY-STEP ADDITION
// ========================================================
Node* addFourLoops(Node* first, Node* second) {
    int carry = 0;
    Node* ansHead = NULL;
    Node* ansTail = NULL;

    // Loop 1: Both lists have digits remaining
    while (first != NULL && second != NULL) {
        int sum = carry + first->data + second->data;
        int digit = sum % 10;

        insertAtTail(ansHead, ansTail, digit);
        carry = sum / 10;

        first = first->next;
        second = second->next;
    }

    // Loop 2: First list is longer than second list
    while (first != NULL) {
        int sum = carry + first->data;
        int digit = sum % 10;

        insertAtTail(ansHead, ansTail, digit);
        carry = sum / 10;

        first = first->next;
    }

    // Loop 3: Second list is longer than first list
    while (second != NULL) {
        int sum = carry + second->data;
        int digit = sum % 10;

        insertAtTail(ansHead, ansTail, digit);
        carry = sum / 10;

        second = second->next;
    }

    // Loop 4: Remaining carry after both lists are exhausted (e.g., 99 + 1 = 100)
    while (carry != 0) {
        int sum = carry;
        int digit = sum % 10;

        insertAtTail(ansHead, ansTail, digit);
        carry = sum / 10;
    }

    return ansHead;
}

Node* addTwoListsApproach1(Node* first, Node* second) {
    // Step 1: Reverse both input lists
    first = reverseList(first);
    second = reverseList(second);

    // Step 2: Add the two reversed lists
    Node* ans = addFourLoops(first, second);

    // Step 3: Reverse the answer list to restore MSB-first order
    ans = reverseList(ans);
    return ans;
}

// ========================================================
// APPROACH 2: GENERIC SINGLE WHILE-LOOP (CLEAN & OPTIMAL)
// ========================================================
Node* addGenericSingleLoop(Node* first, Node* second) {
    int carry = 0;
    Node* ansHead = NULL;
    Node* ansTail = NULL;

    // Single loop handles unequal lengths AND leftover carry cleanly
    while (first != NULL || second != NULL || carry != 0) {
        int val1 = 0;
        if (first != NULL) {
            val1 = first->data;
        }

        int val2 = 0;
        if (second != NULL) {
            val2 = second->data;
        }

        int sum = carry + val1 + val2;
        int digit = sum % 10;

        // Create node and add to answer Linked List
        insertAtTail(ansHead, ansTail, digit);

        carry = sum / 10;

        if (first != NULL) {
            first = first->next;
        }
        if (second != NULL) {
            second = second->next;
        }
    }

    return ansHead;
}

Node* addTwoListsApproach2(Node* first, Node* second) {
    // Step 1: Reverse both input lists
    first = reverseList(first);
    second = reverseList(second);

    // Step 2: Add using generic single while loop
    Node* ans = addGenericSingleLoop(first, second);

    // Step 3: Reverse the answer list
    ans = reverseList(ans);
    return ans;
}

// Helper to build a Linked List from a vector of digits
Node* buildList(const vector<int>& digits) {
    Node* head = NULL;
    Node* tail = NULL;
    for (int d : digits) {
        insertAtTail(head, tail, d);
    }
    return head;
}

int main() {
    // --- Test Case 1: 45 + 345 = 390 (Video Main Example) ---
    cout << "=== Test Case 1: 45 + 345 ===" << endl;
    Node* num1A = buildList({4, 5});
    Node* num2A = buildList({3, 4, 5});
    cout << "First Number:              ";
    printList(num1A);
    cout << "Second Number:             ";
    printList(num2A);

    Node* sum1 = addTwoListsApproach1(num1A, num2A);
    cout << "Sum (Approach 1 - 4 Loops): ";
    printList(sum1);

    // Build fresh copies for Approach 2 because reverseList() mutates input pointers
    Node* num1B = buildList({4, 5});
    Node* num2B = buildList({3, 4, 5});
    Node* sum2 = addTwoListsApproach2(num1B, num2B);
    cout << "Sum (Approach 2 - Generic): ";
    printList(sum2);

    // --- Test Case 2: 34 + 230 = 264 (Second Video Example) ---
    cout << "\n=== Test Case 2: 34 + 230 ===" << endl;
    Node* num3 = buildList({3, 4});
    Node* num4 = buildList({2, 3, 0});
    cout << "First Number:  ";
    printList(num3);
    cout << "Second Number: ";
    printList(num4);
    cout << "Sum:           ";
    printList(addTwoListsApproach2(num3, num4));

    // --- Test Case 3: Carry Overflow / "Add 1 to Linked List" (99 + 1 = 100) ---
    cout << "\n=== Test Case 3: Carry Overflow / Add 1 Variation (99 + 1) ===" << endl;
    Node* num5 = buildList({9, 9});
    Node* num6 = buildList({1});
    cout << "First Number:  ";
    printList(num5);
    cout << "Second Number: ";
    printList(num6);
    cout << "Sum:           ";
    printList(addTwoListsApproach2(num5, num6));

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: 45 + 345 ===
First Number:              4 -> 5 -> NULL
Second Number:             3 -> 4 -> 5 -> NULL
Sum (Approach 1 - 4 Loops): 3 -> 9 -> 0 -> NULL
Sum (Approach 2 - Generic): 3 -> 9 -> 0 -> NULL

=== Test Case 2: 34 + 230 ===
First Number:  3 -> 4 -> NULL
Second Number: 2 -> 3 -> 0 -> NULL
Sum:           2 -> 6 -> 4 -> NULL

=== Test Case 3: Carry Overflow / Add 1 Variation (99 + 1) ===
First Number:  9 -> 9 -> NULL
Second Number: 1 -> NULL
Sum:           1 -> 0 -> 0 -> NULL
*/