/*
LECTURE 75 (PROBLEM 3): MERGE TWO BINARY MAX HEAPS
(Free on GeeksforGeeks | Not standalone on LeetCode)

THE GOAL:
- Given two binary Max Heaps as arrays a[] (size n) and b[] (size m),
  merge them into a single valid Max Heap array.

THE APPROACH (Merge Arrays + 0-Based Bottom-Up Heapify):
- Step 1: Copy all elements of a[] and b[] into vector<int> ans.
- Step 2: Build Max Heap on 'ans' using 0-based heapify():
          * left  = 2 * i + 1
          * right = 2 * i + 2
          * Loop i from (size / 2 - 1) down to 0 calling heapify(ans, size, i).

SAMPLE INPUT:
- n = 4, a = 10 5 6 2
- m = 3, b = 12 7 9
- Output (valid Max Heap): 12 10 9 2 5 7 6

COMPLEXITY:
- Time Complexity:  O(m + n) — O(m + n) copy + O(m + n) build heap
- Space Complexity: O(m + n) — merged array (+ O(log(m + n)) stack)
*/

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// 0-based indexing heapify for Max Heap
void heapify(vector<int> &arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[largest] < arr[left]) {
        largest = left;
    }
    if (right < n && arr[largest] < arr[right]) {
        largest = right;
    }

    if (largest != i) {
        swap(arr[largest], arr[i]);
        heapify(arr, n, largest);
    }
}

vector<int> mergeHeaps(vector<int> &a, vector<int> &b, int n, int m) {
    // step 1: merge both arrays into one
    vector<int> ans;
    for (auto i : a) {
        ans.push_back(i);
    }
    for (auto i : b) {
        ans.push_back(i);
    }

    // step 2: build max heap using merged array
    int size = ans.size();
    for (int i = size / 2 - 1; i >= 0; i--) {
        heapify(ans, size, i);
    }

    return ans;
}

int main() {
    int n, m;
    cout << "Enter size of first Max Heap: ";
    cin >> n;
    vector<int> a(n);
    cout << "Enter elements of first Max Heap: ";
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    cout << "Enter size of second Max Heap: ";
    cin >> m;
    vector<int> b(m);
    cout << "Enter elements of second Max Heap: ";
    for (int i = 0; i < m; i++) {
        cin >> b[i];
    }

    vector<int> ans = mergeHeaps(a, b, n, m);

    cout << "Merged Max Heap: ";
    for (int i = 0; i < ans.size(); i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
EXPECTED OUTPUT (n=4: 10 5 6 2, m=3: 12 7 9):
Merged Max Heap: 12 10 9 2 5 7 6 
*/