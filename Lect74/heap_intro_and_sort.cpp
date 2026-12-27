/*
LECTURE 74 (PART 1): HEAPS, HEAPIFY, HEAP SORT &
PRIORITY QUEUE STL (1-BASED INDEXING)

THE GOAL:
- Implement a Max Heap from scratch using a 1-based array:
  1. insert(val)
  2. deleteFromHeap()  (deletes root)
  3. print()
- Implement heapify() to convert any array into a Max Heap.
- Implement heapSort() to sort the array in ascending order.
- Practice C++ STL priority_queue for both Max Heap and Min Heap.

THE APPROACH:
- 1-Based Array Rules (arr[0] = -1):
  * left child  = 2 * i
  * right child = 2 * i + 1
  * parent      = i / 2
  * leaf nodes  = indices (n/2 + 1) to n (already valid heaps!)

- insert(val):
  1. size++; arr[size] = val;
  2. Bubble UP while (index > 1 && arr[parent] < arr[index]):
     swap with parent and move index = parent.

- deleteFromHeap():
  1. If size == 0 -> print "Nothing to delete" and return.
  2. arr[1] = arr[size];  (copy last element to root)
  3. size--;              (remove last element)
  4. Bubble DOWN by comparing with the LARGER of left & right children
     (using <= size so the last valid element is also checked).

- heapify(arr, n, i):
  1. Assume largest = i; compare with left (2*i) and right (2*i + 1).
  2. If largest != i: swap(arr[largest], arr[i]) and recurse on 'largest'.

- heapSort(arr, n):
  1. Assumes arr[1..n] is already a Max Heap.
  2. While (size > 1):
     * swap(arr[size], arr[1]);
     * size--;
     * heapify(arr, size, 1);

HOMEWORK FROM VIDEO:
- Derive why building a heap via bottom-up heapify (i = n/2 down to 1)
  runs in O(N) time rather than O(N log N).
  (Hint: nodes near the bottom have tiny heights; sum converges to O(N).)

COMPLEXITY:
- insert():          Time O(log N)   | Space O(1)
- deleteFromHeap():  Time O(log N)   | Space O(1)
- heapify():         Time O(log N)   | Space O(log N) stack
- Build Heap:        Time O(N)       | Space O(log N) stack
- heapSort():        Time O(N log N) | Space O(log N) stack
- priority_queue:    push/pop O(log N), top/size/empty O(1)
*/

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// ========================================================
// 1. CUSTOM MAX HEAP CLASS (1-BASED INDEXING)
// ========================================================
class heap {
public:
    int arr[100];
    int size;

    heap() {
        arr[0] = -1;
        size = 0;
    }

    void insert(int val) {
        size = size + 1;
        int index = size;
        arr[index] = val;

        while (index > 1) {
            int parent = index / 2;

            if (arr[parent] < arr[index]) {
                swap(arr[parent], arr[index]);
                index = parent;
            } else {
                return;
            }
        }
    }

    void print() {
        for (int i = 1; i <= size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    void deleteFromHeap() {
        if (size == 0) {
            cout << "Nothing to delete" << endl;
            return;
        }

        // Step 1: Put last element into first index
        arr[1] = arr[size];

        // Step 2: Remove last element
        size--;

        // Step 3: Take root node to its correct position
        // (Compares against the larger child and uses <= size to cover
        //  both edge cases missed by the naive if/else-if check in the video.)
        int i = 1;
        while (i <= size) {
            int leftIndex = 2 * i;
            int rightIndex = 2 * i + 1;
            int largest = i;

            if (leftIndex <= size && arr[largest] < arr[leftIndex]) {
                largest = leftIndex;
            }
            if (rightIndex <= size && arr[largest] < arr[rightIndex]) {
                largest = rightIndex;
            }

            if (largest != i) {
                swap(arr[i], arr[largest]);
                i = largest;
            } else {
                return;
            }
        }
    }
};

// ========================================================
// 2. HEAPIFY ALGORITHM (1-BASED MAX HEAP)
// ========================================================
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i;
    int right = 2 * i + 1;

    if (left <= n && arr[largest] < arr[left]) {
        largest = left;
    }
    if (right <= n && arr[largest] < arr[right]) {
        largest = right;
    }

    if (largest != i) {
        swap(arr[largest], arr[i]);
        heapify(arr, n, largest);
    }
}

// ========================================================
// 3. HEAP SORT (ASCENDING, USING MAX HEAP)
// ========================================================
void heapSort(int arr[], int n) {
    int size = n;

    while (size > 1) {
        // Step 1: Swap root (max) with last element
        swap(arr[size], arr[1]);
        size--;

        // Step 2: Restore Max Heap property at root
        heapify(arr, size, 1);
    }
}

int main() {
    // --- Part A: Custom Max Heap Class (Video Example) ---
    cout << "=== 1. Custom Max Heap (Insert & Delete) ===" << endl;
    heap h;
    h.insert(50);
    h.insert(55);
    h.insert(53);
    h.insert(52);
    h.insert(54);

    cout << "After insertions: ";
    h.print();

    h.deleteFromHeap();
    cout << "After deletion:   ";
    h.print();

    // --- Part B: Heapify (Build Max Heap) ---
    cout << "\n=== 2. Build Max Heap via heapify ===" << endl;
    int arr[6] = {-1, 54, 53, 55, 52, 50};
    int n = 5;

    for (int i = n / 2; i > 0; i--) {
        heapify(arr, n, i);
    }

    cout << "Printing the heapified array: ";
    for (int i = 1; i <= n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // --- Part C: Heap Sort ---
    cout << "\n=== 3. Heap Sort ===" << endl;
    heapSort(arr, n);

    cout << "Printing sorted array:        ";
    for (int i = 1; i <= n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // --- Part D: C++ STL Priority Queue ---
    cout << "\n=== 4. Using Priority Queue STL ===" << endl;

    // Max Heap (default)
    priority_queue<int> pq;
    pq.push(4);
    pq.push(2);
    pq.push(5);
    pq.push(3);

    cout << "Max Heap top: " << pq.top() << endl;
    pq.pop();
    cout << "Max Heap top after pop: " << pq.top() << endl;
    cout << "Max Heap size: " << pq.size() << endl;
    cout << (pq.empty() ? "pq is empty" : "pq is not empty") << endl;

    // Min Heap
    priority_queue<int, vector<int>, greater<int>> minheap;
    minheap.push(4);
    minheap.push(2);
    minheap.push(5);
    minheap.push(3);

    cout << "\nMin Heap top: " << minheap.top() << endl;
    minheap.pop();
    cout << "Min Heap top after pop: " << minheap.top() << endl;
    cout << "Min Heap size: " << minheap.size() << endl;
    cout << (minheap.empty() ? "minheap is empty" : "minheap is not empty") << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
=== 1. Custom Max Heap (Insert & Delete) ===
After insertions: 55 54 53 50 52 
After deletion:   54 52 53 50 

=== 2. Build Max Heap via heapify ===
Printing the heapified array: 55 53 54 52 50 

=== 3. Heap Sort ===
Printing sorted array:        50 52 53 54 55 

=== 4. Using Priority Queue STL ===
Max Heap top: 5
Max Heap top after pop: 4
Max Heap size: 3
pq is not empty

Min Heap top: 2
Min Heap top after pop: 3
Min Heap size: 3
minheap is not empty
*/