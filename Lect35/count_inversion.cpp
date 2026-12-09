/*
LECTURE 35 (HW): COUNT INVERSIONS USING MERGE SORT

THE GOAL:
- Count the total number of inversions in an array in O(N log N) time.
- A pair (arr[i], arr[j]) is an inversion if: i < j AND arr[i] > arr[j].

THE APPROACH (Merge Sort + 1 Extra Line):
- Divide:
  1. Recursively count inversions in the Left Half:  mergeSort(arr, s, mid)
  2. Recursively count inversions in the Right Half: mergeSort(arr, mid + 1, e)
- Conquer (Count cross-inversions during merge):
  - Both 'first' (length len1) and 'second' (length len2) are already sorted.
  - If (first[index1] <= second[index2]):
      No inversion; copy first[index1++].
  - Else (first[index1] > second[index2]):
      Every remaining element in 'first' from index1 to (len1 - 1) is also
      greater than second[index2], forming (len1 - index1) inversions at once!
      -> invCount += (len1 - index1);
      -> Copy second[index2++].
- Trace for arr = {2, 4, 1, 3, 5}:
  - Left [2, 4, 1]: merging [2, 4] & [1] -> 2 > 1 adds (2 - 0) = 2 inversions: (2,1), (4,1)
  - Right [3, 5]:   0 inversions
  - Final merge [1, 2, 4] & [3, 5] -> 4 > 3 adds (3 - 2) = 1 inversion: (4,3)
  - Total Inversions = 2 + 0 + 1 = 3

COMPLEXITY:
- Time Complexity:  O(N log N) — identical to Merge Sort.
- Space Complexity: O(N) — for temporary arrays + O(log N) Call Stack.
*/

#include <iostream>

using namespace std;

long long mergeAndCount(int *arr, int s, int e) {
    int mid = s + (e - s) / 2;

    int len1 = mid - s + 1;
    int len2 = e - mid;

    // Dynamically allocate temporary arrays
    int *first = new int[len1];
    int *second = new int[len2];

    // Copy left half
    int mainArrayIndex = s;
    for (int i = 0; i < len1; i++) {
        first[i] = arr[mainArrayIndex++];
    }

    // Copy right half
    mainArrayIndex = mid + 1;
    for (int i = 0; i < len2; i++) {
        second[i] = arr[mainArrayIndex++];
    }

    // Merge both sorted halves and count cross-inversions
    int index1 = 0;
    int index2 = 0;
    mainArrayIndex = s;
    long long invCount = 0;

    while (index1 < len1 && index2 < len2) {
        if (first[index1] <= second[index2]) {
            arr[mainArrayIndex++] = first[index1++];
        } else {
            // THE 1-LINE MAGIC: All remaining elements in 'first' form inversions
            invCount += (len1 - index1);
            arr[mainArrayIndex++] = second[index2++];
        }
    }

    // Copy remaining elements from 'first'
    while (index1 < len1) {
        arr[mainArrayIndex++] = first[index1++];
    }

    // Copy remaining elements from 'second'
    while (index2 < len2) {
        arr[mainArrayIndex++] = second[index2++];
    }

    // Free dynamically allocated heap memory
    delete[] first;
    delete[] second;

    return invCount;
}

long long countInversions(int *arr, int s, int e) {
    // Base Case: 0 or 1 element has 0 inversions
    if (s >= e) {
        return 0;
    }

    int mid = s + (e - s) / 2;
    long long invCount = 0;

    // 1. Inversions in Left Half
    invCount += countInversions(arr, s, mid);

    // 2. Inversions in Right Half
    invCount += countInversions(arr, mid + 1, e);

    // 3. Cross-Inversions while merging both halves
    invCount += mergeAndCount(arr, s, e);

    return invCount;
}

int main() {
    int arr[5] = {2, 4, 1, 3, 5};
    int n = 5;

    cout << "Original Array: ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    long long totalInversions = countInversions(arr, 0, n - 1);

    cout << "Sorted Array:   ";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    cout << "Total Inversions: " << totalInversions << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Original Array: 2 4 1 3 5 
Sorted Array:   1 2 3 4 5 
Total Inversions: 3
*/