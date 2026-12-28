/*
LECTURE 76 (PROBLEM 3): MERGE K SORTED LINKED LISTS
(LeetCode 23 - Hard | CodeStudio: Merge K Sorted Lists)

THE GOAL:
- Given K sorted linked lists, merge them in-place into one
  single sorted linked list and return its head.

THE APPROACH (Min Heap + Custom Comparator):
1. Custom comparator 'compare' so priority_queue acts as a Min Heap:
       bool operator()(Node* a, Node* b) {
           return a->data > b->data;
       }
2. Step 1: Push the head of every non-empty list into 'minHeap'.
3. Step 2: Initialize head = NULL, tail = NULL.
   While (minHeap.size() > 0):
   - Pop 'top' = minHeap.top().
   - If (top->next != NULL) -> minHeap.push(top->next).
   - If (head == NULL):  head = top; tail = top;
   - Else:               tail->next = top; tail = top;
4. Return head.

NOTE FOR LEETCODE 23:
- Rename Node -> ListNode, data -> val, and listArray -> lists.
  Exact same logic submits directly!

SAMPLE INPUT (LeetCode 23 Example 1):
- k = 3
- List 0: 1 4 5 -1
- List 1: 1 3 4 -1
- List 2: 2 6 -1
- Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 -> NULL

COMPLEXITY (for K lists, average N nodes each; total = N*K):
- Time Complexity:  O(N * K * log K)
- Space Complexity: O(K) — in-place pointer rewiring, only minHeap uses memory
*/

#include <iostream>
#include <queue>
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

class compare {
public:
    bool operator()(Node* a, Node* b) {
        return a->data > b->data;
    }
};

Node* mergeKLists(vector<Node*> &listArray) {
    priority_queue<Node*, vector<Node*>, compare> minHeap;

    int k = listArray.size();
    if (k == 0) {
        return NULL;
    }

    // step 1: push head of each non-empty list
    for (int i = 0; i < k; i++) {
        if (listArray[i] != NULL) {
            minHeap.push(listArray[i]);
        }
    }

    Node* head = NULL;
    Node* tail = NULL;

    // step 2: pop minimum node, push its next, and attach to result list
    while (minHeap.size() > 0) {
        Node* top = minHeap.top();
        minHeap.pop();

        if (top->next != NULL) {
            minHeap.push(top->next);
        }

        if (head == NULL) {
            // answer LL is empty
            head = top;
            tail = top;
        } else {
            // insert at tail of answer LL
            tail->next = top;
            tail = top;
        }
    }

    return head;
}

void insertAtTail(Node* &head, Node* &tail, int data) {
    Node* temp = new Node(data);
    if (head == NULL) {
        head = temp;
        tail = temp;
    } else {
        tail->next = temp;
        tail = temp;
    }
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    int k;
    cout << "Enter number of sorted linked lists (k): ";
    cin >> k;

    vector<Node*> listArray(k, NULL);
    for (int i = 0; i < k; i++) {
        Node* head = NULL;
        Node* tail = NULL;

        cout << "Enter sorted elements for list " << i << " (-1 to stop): ";
        int val;
        cin >> val;
        while (val != -1) {
            insertAtTail(head, tail, val);
            cin >> val;
        }

        listArray[i] = head;
    }

    Node* mergedHead = mergeKLists(listArray);

    cout << "Merged Sorted Linked List: ";
    printList(mergedHead);

    return 0;
}

/*
EXPECTED OUTPUT (k=3; [1 4 5 -1], [1 3 4 -1], [2 6 -1]):
Merged Sorted Linked List: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6 -> NULL
*/