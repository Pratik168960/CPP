
#include <iostream>

using namespace std;

// Step 1: Recursive function to find Pivot (minimum element index)
int getPivot(int* arr, int start, int end) {
    if (start == end) {
        return start;
    }

    int mid = start + (end - start) / 2;

    if (arr[mid] > arr[end]) {
        return getPivot(arr, mid + 1, end);
    } else {
        return getPivot(arr, start, mid);
    }
}

// Step 3: Standard Recursive Binary Search (returns index or -1)
int binarySearch(int* arr, int start, int end, int key) {
    if (start > end) {
        return -1;
    }

    int mid = start + (end - start) / 2;

    if (arr[mid] == key) {
        return mid;
    } else if (arr[mid] < key) {
        return binarySearch(arr, mid + 1, end, key);
    } else {
        return binarySearch(arr, start, mid - 1, key);
    }
}

// Step 2: Wrapper function to route search to Line 1 or Line 2
int searchRotatedArray(int* arr, int n, int key) {
    int pivot = getPivot(arr, 0, n - 1);

    if (key >= arr[pivot] && key <= arr[n - 1]) {
        // Key lies on Line 2 (pivot to end)
        return binarySearch(arr, pivot, n - 1, key);
    } else {
        // Key lies on Line 1 (start to pivot - 1)
        return binarySearch(arr, 0, pivot - 1, key);
    }
}

int main() {
    int arr[5] = {7, 9, 1, 2, 3};
    int size = 5;

    cout << "Array: {7, 9, 1, 2, 3}" << endl;

    int key1 = 2;
    int key2 = 9;
    int key3 = 5;

    cout << "Index of " << key1 << ": " << searchRotatedArray(arr, size, key1) << endl;
    cout << "Index of " << key2 << ": " << searchRotatedArray(arr, size, key2) << endl;
    cout << "Index of " << key3 << ": " << searchRotatedArray(arr, size, key3) << endl;

    return 0;
}

/*
EXPECTED CONSOLE OUTPUT:
Array: {7, 9, 1, 2, 3}
Index of 2: 3
Index of 9: 1
Index of 5: -1
*/