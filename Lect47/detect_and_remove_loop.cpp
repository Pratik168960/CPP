/*
LECTURE 47: DETECT & REMOVE LOOP IN A LINKED LIST

THE GOAL:
- Solve all three classic Linked List cycle interview questions:
  1. Detect if a loop/cycle exists in a Linked List
     - Approach 1: Using a Visited Map (O(N) Space)
     - Approach 2: Floyd's Cycle Detection Algorithm (O(1) Space)
  2. Find the exact Starting (Beginning) Node of the loop
  3. Remove the loop cleanly without losing any nodes

THE APPROACH:
- 1. Map Approach -> detectLoop(head):
     Maintain map<Node*, bool> visited. Traverse the list; if any node
     is already marked true, a loop exists (return true). If NULL is
     reached, no loop exists (return false).

- 2. Floyd's Cycle Detection -> floydDetectLoop(head):
     Start both 'slow' and 'fast' at head. Move 'slow' by 1 step and
     'fast' by 2 steps.
     - If they meet (slow == fast), return that Point of Intersection.
     - If 'fast' hits NULL, no cycle exists -> return NULL.

- 3. Starting Node of Loop -> getStartingNode(head):
     - Call floydDetectLoop(head) to get 'intersection'.
     - Edge Case: If intersection == NULL, no loop exists -> return NULL.
     - Reset 'slow' back to head.
     - Move both 'slow' and 'intersection' 1 step at a time until
       slow == intersection.
     - Mathematical Proof:
       Let A = distance from head to loop start,
           B = distance from loop start to intersection,
           C = length of the cycle.
       Since Distance(fast) = 2 * Distance(slow):
           A + x*C + B = 2 * (A + y*C + B)
           => A + B = k * C (a multiple of the full cycle length)
       Therefore, moving A steps from 'intersection' completes the cycle
       and meets 'slow' (moving A steps from head) right at the loop start.

- 4. Remove Loop -> removeLoop(head):
     - Get startOfLoop = getStartingNode(head).
     - Edge Case: If startOfLoop == NULL, list has no loop -> return head.
     - Start temp = startOfLoop and traverse while (temp->next != startOfLoop).
     - Break the loop by setting temp->next = NULL and return head.
     - Works for standard loops, full circular lists, AND 1-node self-loops.

HOMEWORK FROM VIDEO:
- Explore all 3 ways to detect a cycle and all 5 ways to remove a loop
  in a Linked List.

COMPLEXITY:
- Map Approach (detectLoop): Time O(N) | Space O(N)
- Floyd's Algorithm (Detect, Find Start, & Remove): Time O(N) | Space O(1)
*/

#include <iostream>
#include <map>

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

// Helper: Print a normal (non-looped) Linked List
void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// ========================================================
// 1. DETECT LOOP USING MAP (Time: O(N), Space: O(N))
// ========================================================
bool detectLoopMap(Node* head) {
    if (head == NULL) {
        return false;
    }

    map<Node*, bool> visited;
    Node* temp = head;

    while (temp != NULL) {
        // If this node was already visited, a cycle is present
        if (visited[temp] == true) {
            cout << "[Map Approach] Loop detected at node with data: " << temp->data << endl;
            return true;
        }

        visited[temp] = true;
        temp = temp->next;
    }

    return false;
}

// ========================================================
// 2. FLOYD'S CYCLE DETECTION (Time: O(N), Space: O(1))
//    Returns the Point of Intersection if a loop exists, else NULL.
// ========================================================
Node* floydDetectLoop(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    Node* slow = head;
    Node* fast = head;

    while (slow != NULL && fast != NULL) {
        // Move fast pointer 2 steps (safely checking for NULL after step 1)
        fast = fast->next;
        if (fast != NULL) {
            fast = fast->next;
        }

        // Move slow pointer 1 step
        slow = slow->next;

        // If slow and fast collide, a loop is guaranteed
        if (slow == fast) {
            return slow;
        }
    }

    return NULL;
}

// ========================================================
// 3. FIND STARTING NODE OF LOOP (Time: O(N), Space: O(1))
// ========================================================
Node* getStartingNode(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    Node* intersection = floydDetectLoop(head);

    // Crucial Edge Case: If no loop exists, return NULL safely
    if (intersection == NULL) {
        return NULL;
    }

    Node* slow = head;

    // Move both pointers at the same speed (1 step each) until they meet
    while (slow != intersection) {
        slow = slow->next;
        intersection = intersection->next;
    }

    return slow;
}

// ========================================================
// 4. REMOVE LOOP FROM LINKED LIST (Time: O(N), Space: O(1))
// ========================================================
Node* removeLoop(Node* head) {
    if (head == NULL) {
        return NULL;
    }

    Node* startOfLoop = getStartingNode(head);

    // Crucial Edge Case: If no loop exists, simply return head unchanged
    if (startOfLoop == NULL) {
        return head;
    }

    Node* temp = startOfLoop;

    // Traverse until 'temp' reaches the node right before 'startOfLoop'
    while (temp->next != startOfLoop) {
        temp = temp->next;
    }

    // Break the cycle
    temp->next = NULL;
    return head;
}

int main() {
    // --------------------------------------------------------
    // TEST CASE 1: Linked List WITH a Loop (Video Example)
    // List: 10 -> 12 -> 15 -> 22 -> (loops back to 12)
    // --------------------------------------------------------
    cout << "=== Test Case 1: Linked List WITH a Loop ===" << endl;
    Node* head1 = NULL;
    Node* tail1 = NULL;
    insertAtTail(head1, tail1, 10);
    insertAtTail(head1, tail1, 12);
    insertAtTail(head1, tail1, 15);
    insertAtTail(head1, tail1, 22);

    // Create a loop: point tail (22) back to head->next (12)
    tail1->next = head1->next;

    // 1. Test Map Approach
    detectLoopMap(head1);

    // 2. Test Floyd's Cycle Detection
    Node* intersection = floydDetectLoop(head1);
    if (intersection != NULL) {
        cout << "[Floyd's Algo] Loop is present (Intersection at node " << intersection->data << ")" << endl;
    } else {
        cout << "[Floyd's Algo] No loop present" << endl;
    }

    // 3. Find Starting Node of the Loop
    Node* loopStart = getStartingNode(head1);
    if (loopStart != NULL) {
        cout << "Loop starts at node: " << loopStart->data << endl;
    }

    // 4. Remove Loop and verify by printing the list
    head1 = removeLoop(head1);
    cout << "After removing loop: ";
    printList(head1);

    // --------------------------------------------------------
    // TEST CASE 2: Linked List WITHOUT a Loop (Edge Case)
    // List: 1 -> 2 -> 3 -> 4 -> NULL
    // --------------------------------------------------------
    cout << "\n=== Test Case 2: Linked List WITHOUT a Loop ===" << endl;
    Node* head2 = NULL;
    Node* tail2 = NULL;
    insertAtTail(head2, tail2, 1);
    insertAtTail(head2, tail2, 2);
    insertAtTail(head2, tail2, 3);
    insertAtTail(head2, tail2, 4);

    cout << "Floyd's Detect Loop: " << (floydDetectLoop(head2) != NULL ? "Present" : "Not Present") << endl;
    head2 = removeLoop(head2); // Safely returns head without crashing
    cout << "List remains intact: ";
    printList(head2);

    // --------------------------------------------------------
    // TEST CASE 3: Single-Node Self-Loop (Edge Case)
    // List: 99 -> (loops back to 99)
    // --------------------------------------------------------
    cout << "\n=== Test Case 3: Single-Node Self-Loop ===" << endl;
    Node* singleNode = new Node(99);
    singleNode->next = singleNode; // Points to itself

    cout << "Loop starts at node: " << getStartingNode(singleNode)->data << endl;
    singleNode = removeLoop(singleNode);
    cout << "After removing self-loop: ";
    printList(singleNode);

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== Test Case 1: Linked List WITH a Loop ===
[Map Approach] Loop detected at node with data: 12
[Floyd's Algo] Loop is present (Intersection at node 22)
Loop starts at node: 12
After removing loop: 10 -> 12 -> 15 -> 22 -> NULL

=== Test Case 2: Linked List WITHOUT a Loop ===
Floyd's Detect Loop: Not Present
List remains intact: 1 -> 2 -> 3 -> 4 -> NULL

=== Test Case 3: Single-Node Self-Loop ===
Loop starts at node: 99
After removing self-loop: 99 -> NULL
*/