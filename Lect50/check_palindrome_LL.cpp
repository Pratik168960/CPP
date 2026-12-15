/*
LECTURE 50: CHECK PALINDROME IN A LINKED LIST

THE GOAL:
- Given the head of a Singly Linked List, determine whether
  the list is a Palindrome (reads the same forward and backward).
- Implement BOTH approaches covered in the lecture:
  1. Approach 1: Copy to Array/Vector + Two-Pointer Check (O(N) Space)
  2. Approach 2: Find Middle + Reverse Second Half + Compare + Restore (O(1) Space)

THE APPROACH:
- Approach 1 (Using Vector - Extra Space):
  1. Traverse the Linked List and push every node's data into a vector<int> arr.
  2. Run a standard two-pointer palindrome check on 'arr':
     - Initialize s = 0, e = arr.size() - 1.
     - While (s <= e): if arr[s] != arr[e] -> return false; else s++, e--.
  3. Return true.

- Approach 2 (In-Place Optimal - O(1) Space):
  1. Edge Case:
     If head == NULL || head->next == NULL -> return true.
  2. Step 1 (Find Middle):
     Use slow = head and fast = head->next.
     Advance slow by 1 and fast by 2 while (fast != NULL && fast->next != NULL).
     When the loop ends, 'slow' points to the middle node.
  3. Step 2 (Reverse Second Half):
     Reverse the sublist starting at middle->next and reattach it to middle->next.
  4. Step 3 (Compare Both Halves):
     Set head1 = head and head2 = middle->next.
     While (head2 != NULL):
     - If head1->data != head2->data -> mark result as false and break.
     - Advance head1 and head2.
  5. Step 4 (Restore Original List):
     Repeat Step 2 to reverse the second half back to its original order
     so the input Linked List is not permanently modified.
  6. Return the boolean result.

TRACE EXAMPLE (Even Length: 1 -> 2 -> 2 -> 1 -> NULL):
- Step 1: middle = first '2'
- Step 2: Second half (2 -> 1) reversed to (1 -> 2) -> List: 1 -> 2 -> 1 -> 2 -> NULL
- Step 3: Compare (1 -> 2) with (1 -> 2) -> All match -> Palindrome (true)
- Step 4: Reverse second half again -> List restored to: 1 -> 2 -> 2 -> 1 -> NULL

COMPLEXITY:
- Approach 1 (Vector):   Time O(N) | Space O(N)
- Approach 2 (In-Place): Time O(N) | Space O(1)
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

// ========================================================
// APPROACH 1: USING VECTOR / ARRAY (Time: O(N), Space: O(N))
// ========================================================
bool checkArrayPalindrome(const vector<int>& arr) {
    int n = arr.size();
    int s = 0;
    int e = n - 1;

    while (s <= e) {
        if (arr[s] != arr[e]) {
            return false;
        }
        s++;
        e--;
    }
    return true;
}

bool isPalindromeUsingArray(Node* head) {
    vector<int> arr;
    Node* temp = head;

    // Copy all linked list elements into the vector
    while (temp != NULL) {
        arr.push_back(temp->data);
        temp = temp->next;
    }

    return checkArrayPalindrome(arr);
}

// ========================================================
// APPROACH 2: OPTIMAL IN-PLACE (Time: O(N), Space: O(1))
// ========================================================

// Helper 1: Find the middle node using Fast & Slow pointers
Node* getMid(Node* head) {
    Node* slow = head;
    Node* fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        fast = fast->next->next;
        slow = slow->next;
    }

    return slow;
}

// Helper 2: Reverse a Linked List iteratively and return its new head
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

bool isPalindromeOptimized(Node* head) {
    // Edge Case: Empty list or single node is always a palindrome
    if (head == NULL || head->next == NULL) {
        return true;
    }

    // Step 1: Find the middle node
    Node* middle = getMid(head);

    // Step 2: Reverse the list after the middle node
    Node* temp = middle->next;
    middle->next = reverseList(temp);

    // Step 3: Compare both halves
    Node* head1 = head;
    Node* head2 = middle->next;
    bool isPalin = true;

    while (head2 != NULL) {
        if (head1->data != head2->data) {
            isPalin = false;
            break;
        }
        head1 = head1->next;
        head2 = head2->next;
    }

    // Step 4: Repeat Step 2 to restore the original Linked List structure
    temp = middle->next;
    middle->next = reverseList(temp);

    return isPalin;
}

// Helper: Run both approaches on a given array of values and print results
void runTestCase(const string& title, const vector<int>& values) {
    Node* head = NULL;
    Node* tail = NULL;
    for (int val : values) {
        insertAtTail(head, tail, val);
    }

    cout << "=== " << title << " ===" << endl;
    cout << "Input List:               ";
    printList(head);

    cout << "Approach 1 (Array):       " << (isPalindromeUsingArray(head) ? "Palindrome" : "Not Palindrome") << endl;
    cout << "Approach 2 (Optimized):   " << (isPalindromeOptimized(head) ? "Palindrome" : "Not Palindrome") << endl;

    cout << "List After Approach 2:    ";
    printList(head); // Verify the list was restored to its exact original state
    cout << endl;
}

int main() {
    runTestCase("Test Case 1: Odd-Length Palindrome",  {1, 2, 1});
    runTestCase("Test Case 2: Even-Length Palindrome", {1, 2, 2, 1});
    runTestCase("Test Case 3: Non-Palindrome",         {1, 2, 3, 4});
    runTestCase("Test Case 4: Single-Node List",       {5});

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Odd-Length Palindrome ===
Input List:               1 -> 2 -> 1 -> NULL
Approach 1 (Array):       Palindrome
Approach 2 (Optimized):   Palindrome
List After Approach 2:    1 -> 2 -> 1 -> NULL

=== Test Case 2: Even-Length Palindrome ===
Input List:               1 -> 2 -> 2 -> 1 -> NULL
Approach 1 (Array):       Palindrome
Approach 2 (Optimized):   Palindrome
List After Approach 2:    1 -> 2 -> 2 -> 1 -> NULL

=== Test Case 3: Non-Palindrome ===
Input List:               1 -> 2 -> 3 -> 4 -> NULL
Approach 1 (Array):       Not Palindrome
Approach 2 (Optimized):   Not Palindrome
List After Approach 2:    1 -> 2 -> 3 -> 4 -> NULL

=== Test Case 4: Single-Node List ===
Input List:               5 -> NULL
Approach 1 (Array):       Palindrome
Approach 2 (Optimized):   Palindrome
List After Approach 2:    5 -> NULL
*/