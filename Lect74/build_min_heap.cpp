/*
LECTURE 74 (PART 2): BUILD MIN HEAP (0-BASED INDEXING)
(CodeStudio: Build Min Heap)

THE GOAL:
- Given an unsorted array 'arr' of size N (0-based indexing),
  rearrange its elements in-place so that it forms a valid Min Heap
  (every parent <= both of its children).

THE APPROACH (0-Based Indexing Rules):
- left child   = 2 * i + 1
- right child  = 2 * i + 2
- leaf nodes   = indices (n/2) to (n - 1)
- non-leaf     = indices (n/2 - 1) down to 0
- Call heapify(arr, n, i) from i = n/2 - 1 down to 0, comparing
  with '>' to push the smallest element upward.

SAMPLE INPUT 1:
- n = 5
- arr: 9 3 2 6 7
- Output (Min Heap): 2 3 9 6 7

SAMPLE INPUT 2:
- n = 6
- arr: 54 53 55 52 50 51
- Output (Min Heap): 50 52 51 54 53 55

COMPLEXITY:
- Time Complexity:  O(N) (bottom-up heap construction)
- Space Complexity: O(log N) recursion stack
*/

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void heapify(vector<int> &arr, int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[smallest] > arr[left]) {
        smallest = left;
    }
    if (right < n && arr[smallest] > arr[right]) {
        smallest = right;
    }

    if (smallest != i) {
        swap(arr[smallest], arr[i]);
        heapify(arr, n, smallest);
    }
}

vector<int> buildMinHeap(vector<int> &arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    return arr;
}

int main() {
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter array elements: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    arr = buildMinHeap(arr);

    cout << "Min Heap array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (Input: n = 5, arr = 9 3 2 6 7):
Min Heap array: 2 3 9 6 7 
*/