
// C++ program to implement Selection Sort
#include <bits/stdc++.h>
#include<iostream>
using namespace std;

void selectionSort(vector<int> &arr) {
    int n = arr.size();
     for (int i = 0; i < n - 1; ++i) {
    if(arr[i]>arr[i+1]){
        //swap
    }

   
    }


void printArray(vector<int> &arr) {
    for (int &val : arr) {
        cout << val << " ";
    }
    cout << endl;
}

int main() {
    vector<int> arr = {64, 25, 12, 22, 11};

    cout << "Original array: ";
    printArray(arr); 

    selectionSort(arr);

    cout << "Sorted array: ";
    printArray(arr);

    return 0;
}