
#include <iostream>

using namespace std;

void selectionSort(int *arr, int n) {
    // Base Case: 0 or 1 element is already sorted
    if (n == 0 || n == 1) {
        return;
    }

    // Solve 1 Case: Find the minimum element and place it at arr[0]
    int minIndex = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[minIndex]) {
            minIndex = i;
        }
    }
    swap(arr[0], arr[minIndex]);

    // Recursive Call: Sort the remaining (n - 1) elements
    selectionSort(arr + 1, n - 1);
}

int main() {
    int arr[5] = {64, 25, 12, 22, 11};
    int size = 5;

    cout << "Original Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    selectionSort(arr, size);

    cout << "Sorted Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
OUTPUT:
Original Array: 64 25 12 22 11 
Sorted Array: 11 12 22 25 64 
*/