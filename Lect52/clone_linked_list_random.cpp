/*
LECTURE 52: CLONE A LINKED LIST WITH NEXT & RANDOM POINTERS

THE GOAL:
- Given the head of a Linked List where each node contains:
  1. 'data'   (integer value)
  2. 'next'   (pointer to the next node in sequence)
  3. 'random' (pointer to any arbitrary node in the list or NULL)
  Create a deep copy (clone) of the entire list with brand-new nodes
  and identical next/random connections.
- Implement ALL THREE approaches covered in the lecture:
  1. Approach 1: Brute Force Step-Counting (O(N^2) Time | O(1) Aux Space)
  2. Approach 2: Hash Map Mapping (O(N) Time | O(N) Space)
  3. Approach 3: In-Place Link Interleaving (O(N) Time | O(1) Aux Space)

THE APPROACH:
- Approach 1 (Brute Force):
  1. Clone the list using only 'next' pointers via insertAtTail().
  2. For each original node, count the distance (steps) from 'head' to
     originalNode->random, then walk the same number of steps from
     'cloneHead' to assign cloneNode->random.

- Approach 2 (Using unordered_map<Node*, Node*>):
  1. Clone the list using only 'next' pointers via insertAtTail().
  2. Traverse original and cloned lists together and store the mapping:
     oldToNewNode[originalNode] = cloneNode.
  3. Traverse again and assign:
     cloneNode->random = oldToNewNode[originalNode->random].

- Approach 3 (Optimal In-Place Interleaving - O(1) Auxiliary Space):
  1. Step 1: Create a basic clone list using 'next' pointers.
  2. Step 2: Interleave every clone node right after its original node:
             1 -> 1' -> 2 -> 2' -> 3 -> 3' -> NULL
  3. Step 3: Copy random pointers in a single pass:
             temp->next->random = (temp->random != NULL) ? temp->random->next : NULL;
             Advance temp by 2 steps (temp = temp->next->next).
  4. Step 4: Revert the interleaving done in Step 2 to restore the original
             list and separate the cloned list cleanly.
  5. Step 5: Return cloneHead.

TRACE EXAMPLE (1 -> 2 -> 3 -> 4 -> 5 -> NULL):
- Random links: 1->3, 2->1, 3->5, 4->3, 5->2
- Step 2: 1 -> 1' -> 2 -> 2' -> 3 -> 3' -> 4 -> 4' -> 5 -> 5' -> NULL
- Step 3: 1'->random = 1->random->next = 3' (and similarly for all nodes)
- Step 4: Original: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
          Cloned:   1' -> 2' -> 3' -> 4' -> 5' -> NULL (distinct memory addresses)

COMPLEXITY:
- Approach 1 (Brute Force):       Time O(N^2) | Aux Space O(1)
- Approach 2 (Hash Map):          Time O(N)   | Aux Space O(N)
- Approach 3 (Link Interleaving): Time O(N)   | Aux Space O(1)
*/

#include <iostream>
#include <unordered_map>

using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* random;

    Node(int data) {
        this->data = data;
        this->next = NULL;
        this->random = NULL;
    }
};

// Helper: Insert a new node at the tail of a Linked List
void insertAtTail(Node* &head, Node* &tail, int d) {
    Node* newNode = new Node(d);
    if (head == NULL) {
        head = newNode;
        tail = newNode;
        return;
    }
    tail->next = newNode;
    tail = newNode;
}

// Helper: Print each node's data, next, random, and memory address
void printListWithRandom(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << "Node(" << temp->data << ") [Addr: " << temp << "]"
             << " | Next: " << (temp->next ? to_string(temp->next->data) : "NULL")
             << " | Random: " << (temp->random ? to_string(temp->random->data) : "NULL")
             << endl;
        temp = temp->next;
    }
}

// ========================================================
// APPROACH 1: BRUTE FORCE STEP-COUNTING (Time: O(N^2), Space: O(1))
// ========================================================
Node* copyListBruteForce(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    // Step 1: Create a clone list using 'next' pointers
    Node* cloneHead = NULL;
    Node* cloneTail = NULL;

    Node* temp = head;
    while (temp != NULL) {
        insertAtTail(cloneHead, cloneTail, temp->data);
        temp = temp->next;
    }

    // Step 2: For each node, find distance to random target and mirror it in clone
    Node* origCurr = head;
    Node* cloneCurr = cloneHead;

    while (origCurr != NULL) {
        if (origCurr->random != NULL) {
            // Count steps from head to origCurr->random
            int steps = 0;
            Node* walker = head;
            while (walker != origCurr->random) {
                walker = walker->next;
                steps++;
            }

            // Walk the exact same number of steps from cloneHead
            Node* cloneTarget = cloneHead;
            while (steps > 0) {
                cloneTarget = cloneTarget->next;
                steps--;
            }

            cloneCurr->random = cloneTarget;
        }

        origCurr = origCurr->next;
        cloneCurr = cloneCurr->next;
    }

    return cloneHead;
}

// ========================================================
// APPROACH 2: USING UNORDERED MAP (Time: O(N), Space: O(N))
// ========================================================
Node* copyListUsingMap(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    // Step 1: Create a clone list using 'next' pointers
    Node* cloneHead = NULL;
    Node* cloneTail = NULL;

    Node* temp = head;
    while (temp != NULL) {
        insertAtTail(cloneHead, cloneTail, temp->data);
        temp = temp->next;
    }

    // Step 2: Build mapping from original nodes to cloned nodes
    unordered_map<Node*, Node*> oldToNewNode;

    Node* originalNode = head;
    Node* cloneNode = cloneHead;
    while (originalNode != NULL && cloneNode != NULL) {
        oldToNewNode[originalNode] = cloneNode;
        originalNode = originalNode->next;
        cloneNode = cloneNode->next;
    }

    // Step 3: Copy random pointers using the map
    originalNode = head;
    cloneNode = cloneHead;
    while (originalNode != NULL) {
        cloneNode->random = oldToNewNode[originalNode->random];
        originalNode = originalNode->next;
        cloneNode = cloneNode->next;
    }

    return cloneHead;
}

// ========================================================
// APPROACH 3: IN-PLACE LINK INTERLEAVING (Time: O(N), Aux Space: O(1))
// ========================================================
Node* copyListOptimized(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    // Step 1: Create a clone list using 'next' pointers
    Node* cloneHead = NULL;
    Node* cloneTail = NULL;

    Node* temp = head;
    while (temp != NULL) {
        insertAtTail(cloneHead, cloneTail, temp->data);
        temp = temp->next;
    }

    // Step 2: Add cloneNodes in between originalList nodes
    Node* originalNode = head;
    Node* cloneNode = cloneHead;

    while (originalNode != NULL && cloneNode != NULL) {
        Node* next = originalNode->next;
        originalNode->next = cloneNode;
        originalNode = next;

        next = cloneNode->next;
        cloneNode->next = originalNode;
        cloneNode = next;
    }

    // Step 3: Copy random pointers using the interleaved structure
    temp = head;
    while (temp != NULL) {
        if (temp->next != NULL) {
            temp->next->random = (temp->random != NULL) ? temp->random->next : NULL;
        }
        temp = (temp->next != NULL) ? temp->next->next : NULL;
    }

    // Step 4: Revert changes done in Step 2 to separate original & cloned lists
    originalNode = head;
    cloneNode = cloneHead;

    while (originalNode != NULL && cloneNode != NULL) {
        originalNode->next = cloneNode->next;
        originalNode = originalNode->next;

        if (originalNode != NULL) {
            cloneNode->next = originalNode->next;
        }
        cloneNode = cloneNode->next;
    }

    // Step 5: Return head of the cloned list
    return cloneHead;
}

int main() {
    // Build sample list: 1 -> 2 -> 3 -> 4 -> 5 -> NULL
    Node* head = NULL;
    Node* tail = NULL;
    for (int i = 1; i <= 5; i++) {
        insertAtTail(head, tail, i);
    }

    // Grab pointers to all 5 nodes to wire random links
    Node* n1 = head;
    Node* n2 = n1->next;
    Node* n3 = n2->next;
    Node* n4 = n3->next;
    Node* n5 = n4->next;

    // Assign random pointers (matches video example)
    n1->random = n3; // 1 -> 3
    n2->random = n1; // 2 -> 1
    n3->random = n5; // 3 -> 5
    n4->random = n3; // 4 -> 3
    n5->random = n2; // 5 -> 2

    cout << "=== Original Linked List ===" << endl;
    printListWithRandom(head);

    cout << "\n=== Approach 1: Brute Force Clone (O(N^2) Time, O(1) Aux Space) ===" << endl;
    Node* clone1 = copyListBruteForce(head);
    printListWithRandom(clone1);

    cout << "\n=== Approach 2: Hash Map Clone (O(N) Time, O(N) Space) ===" << endl;
    Node* clone2 = copyListUsingMap(head);
    printListWithRandom(clone2);

    cout << "\n=== Approach 3: Optimized Interleaved Clone (O(N) Time, O(1) Aux Space) ===" << endl;
    Node* clone3 = copyListOptimized(head);
    printListWithRandom(clone3);

    cout << "\n=== Verify Original List Remained Unchanged After Step 4 ===" << endl;
    printListWithRandom(head);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT (Addresses will vary per run):
=== Original Linked List ===
Node(1) [Addr: 0x...] | Next: 2 | Random: 3
Node(2) [Addr: 0x...] | Next: 3 | Random: 1
Node(3) [Addr: 0x...] | Next: 4 | Random: 5
Node(4) [Addr: 0x...] | Next: 5 | Random: 3
Node(5) [Addr: 0x...] | Next: NULL | Random: 2

=== Approach 1: Brute Force Clone (O(N^2) Time, O(1) Aux Space) ===
Node(1) [Addr: 0x...] | Next: 2 | Random: 3
Node(2) [Addr: 0x...] | Next: 3 | Random: 1
Node(3) [Addr: 0x...] | Next: 4 | Random: 5
Node(4) [Addr: 0x...] | Next: 5 | Random: 3
Node(5) [Addr: 0x...] | Next: NULL | Random: 2

=== Approach 2: Hash Map Clone (O(N) Time, O(N) Space) ===
Node(1) [Addr: 0x...] | Next: 2 | Random: 3
Node(2) [Addr: 0x...] | Next: 3 | Random: 1
Node(3) [Addr: 0x...] | Next: 4 | Random: 5
Node(4) [Addr: 0x...] | Next: 5 | Random: 3
Node(5) [Addr: 0x...] | Next: NULL | Random: 2

=== Approach 3: Optimized Interleaved Clone (O(N) Time, O(1) Aux Space) ===
Node(1) [Addr: 0x...] | Next: 2 | Random: 3
Node(2) [Addr: 0x...] | Next: 3 | Random: 1
Node(3) [Addr: 0x...] | Next: 4 | Random: 5
Node(4) [Addr: 0x...] | Next: 5 | Random: 3
Node(5) [Addr: 0x...] | Next: NULL | Random: 2

=== Verify Original List Remained Unchanged After Step 4 ===
Node(1) [Addr: 0x...] | Next: 2 | Random: 3
Node(2) [Addr: 0x...] | Next: 3 | Random: 1
Node(3) [Addr: 0x...] | Next: 4 | Random: 5
Node(4) [Addr: 0x...] | Next: 5 | Random: 3
Node(5) [Addr: 0x...] | Next: NULL | Random: 2
*/