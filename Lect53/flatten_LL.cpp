/*
LECTURE 53 (PROBLEM 2 / HW): FLATTEN A LINKED LIST

THE GOAL:
- Given a Linked List of size N where every node represents a sub-list
  and contains two pointers:
  1. 'next'  -> points to the next sub-list on the right
  2. 'child' -> points to a sorted vertical sub-list below the current node
  Flatten all nodes into a single sorted vertical Linked List connected via
  'child' pointers (with all 'next' pointers set to NULL).

THE APPROACH (Recursion + Merge Two Sorted Lists):
- Base Case:
  If head == NULL || head->next == NULL -> return head (already a single sorted list).
- Recursive Step:
  1. Capture the current vertical sub-list:
       Node* down = head;
  2. Recursively flatten all remaining sub-lists on the right:
       Node* right = flattenLinkedList(head->next);
  3. Detach the horizontal 'next' pointer of the current head:
       down->next = NULL;
  4. Merge the two sorted vertical lists ('down' and 'right') using
     'child' pointers (same logic as Merge Two Sorted Linked Lists) and return.

TRACE EXAMPLE:
  1 ---> 4 ---> 7 ---> 9 ---> 20
  |      |      |      |
  2      5      8      12
  |      |
  3      6

  Flattened Output (via child pointers):
  1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> 12 -> 20 -> NULL

COMPLEXITY:
- Time Complexity:  O(N * M) — where N is the number of horizontal nodes and
                    M is the average length of each vertical child list.
- Space Complexity: O(N)     — recursion call stack depth across horizontal nodes.
*/

#include <iostream>
#include <vector>

using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* child;

    Node(int data) {
        this->data = data;
        this->next = NULL;
        this->child = NULL;
    }
};

// Helper: Build a vertical sub-list connected via 'child' pointers
Node* buildVerticalList(const vector<int>& values) {
    if (values.empty()) {
        return NULL;
    }

    Node* head = new Node(values[0]);
    Node* curr = head;

    for (size_t i = 1; i < values.size(); i++) {
        curr->child = new Node(values[i]);
        curr = curr->child;
    }
    return head;
}

// Helper: Print the flattened list following 'child' pointers
void printFlattenedList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->child;
    }
    cout << "NULL" << endl;
}

// Helper: Merge two sorted vertical lists connected via 'child' pointers
Node* mergeSortedChildLists(Node* down, Node* right) {
    if (down == NULL) {
        return right;
    }
    if (right == NULL) {
        return down;
    }

    Node* ans = new Node(-1);
    Node* temp = ans;

    while (down != NULL && right != NULL) {
        if (down->data < right->data) {
            temp->child = down;
            temp->next = NULL;
            temp = down;
            down = down->child;
        } else {
            temp->child = right;
            temp->next = NULL;
            temp = right;
            right = right->child;
        }
    }

    while (down != NULL) {
        temp->child = down;
        temp->next = NULL;
        temp = down;
        down = down->child;
    }

    while (right != NULL) {
        temp->child = right;
        temp->next = NULL;
        temp = right;
        right = right->child;
    }

    Node* result = ans->child;
    ans->child = NULL;
    delete ans;

    return result;
}

// Main function to flatten the multi-level Linked List
Node* flattenLinkedList(Node* head) {
    // Base Case: Empty list or single vertical sub-list
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // Step 1: Isolate current vertical list
    Node* down = head;

    // Step 2: Recursively flatten the rest of the lists on the right
    Node* right = flattenLinkedList(head->next);

    // Step 3: Disconnect horizontal 'next' link
    down->next = NULL;

    // Step 4: Merge the two sorted vertical lists
    Node* ans = mergeSortedChildLists(down, right);

    return ans;
}

int main() {
    // Construct the multi-level Linked List shown in the video:
    // 1 -> 4 -> 7 -> 9 -> 20
    // |    |    |    |
    // 2    5    8    12
    // |    |
    // 3    6
    Node* list1 = buildVerticalList({1, 2, 3});
    Node* list2 = buildVerticalList({4, 5, 6});
    Node* list3 = buildVerticalList({7, 8});
    Node* list4 = buildVerticalList({9, 12});
    Node* list5 = buildVerticalList({20});

    // Connect horizontal 'next' pointers
    list1->next = list2;
    list2->next = list3;
    list3->next = list4;
    list4->next = list5;

    Node* head = list1;

    cout << "Flattening Multi-Level Linked List..." << endl;
    head = flattenLinkedList(head);

    cout << "Flattened Sorted List: ";
    printFlattenedList(head);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Flattening Multi-Level Linked List...
Flattened Sorted List: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> 12 -> 20 -> NULL
*/