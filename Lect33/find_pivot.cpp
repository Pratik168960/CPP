#include<iostream>
using namespace std ;

int pivot(int* arr, int start, int end){

    if(start == end){
        return start;
    }

    int mid = start + (end - start) / 2;

    if(arr[mid] > arr[mid+1]){
        return pivot(arr, mid + 1, end);
    } else {
        return pivot(arr, start, mid);
    }

}

int main (){

    int arr[5] = {7, 9, 1, 2, 3};
    int size = 5;

    cout << "Arr : {7, 9, 1, 2, 3}" << endl;

    int pivotIdx = pivot(arr, 0, size - 1);

    cout << "Pivot index: " << pivotIdx << " Value at pivot index: " << arr[pivotIdx] << endl;


    return 0;
}

// OUTPUT:
// Arr : {7, 9, 1, 2, 3}
// Pivot index: 2 Value at pivot index: 1