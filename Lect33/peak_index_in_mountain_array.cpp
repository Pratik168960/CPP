#include<iostream>

using namespace std;


int peakIndexInMountain(int* arr, int start, int end){

    if(start == end){
        return start;
    }

    int mid = start + (end - start) / 2;


    if(arr[mid] < arr[mid+1]){
        return peakIndexInMountain(arr, mid + 1, end);
    } else {
        return peakIndexInMountain(arr, start, mid);
    }
}

int main(){

    int arr[7] = {0, 2, 5, 10, 8, 3, 1};
    int size = 7;

    cout << "Array : {0, 2, 5, 10, 8, 3, 1}" << endl;

    int peakIndex = peakIndexInMountain(arr, 0, size - 1);

    cout << "Peak index: " << peakIndex << " Value at peak index: " << arr[peakIndex]<< endl;

    return 0;
}

// OUTPUT:
// Array : {0, 2, 5, 10, 8, 3, 1}
// Peak index: 3 Value at peak index: 10