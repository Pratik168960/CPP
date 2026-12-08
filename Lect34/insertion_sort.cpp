
#include <iostream>

using namespace std;

void insertionSort(int *arr, int n, int i = 1) {
    // Base Case: All elements from index 1 to n-1 are placed
    if (i >= n) {
        return;
    }

    // Solve 1 Case: Insert arr[i] into its right position in [0 ... i-1]
    int temp = arr[i];
    int j = i - 1;

    while (j >= 0 && arr[j] > temp) {
        arr[j + 1] = arr[j]; // Shift element to the right
        j--;
    }
    arr[j + 1] = temp;

    // Recursive Call: Move to the next unsorted element
    insertionSort(arr, n, i + 1);
}

int main() {
    int arr[7] = {10, 1, 7, 4, 8, 2, 11};
    int size = 7;

    cout << "Original Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    insertionSort(arr, size);

    cout << "Sorted Array: ";
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    return 0;
}

/*
OUTPUT:
Original Array: 10 1 7 4 8 2 11 
Sorted Array: 1 2 4 7 8 10 11 
*/