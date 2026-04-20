#include<bits/stdc++.h>
using namespace std;

void bubble_sort(vector<int>&arr){

    int n = arr.size();
    for(int i = 0; i < n; i++){

        for(int j = 1; j < n-i; j++){
            if(arr[j] > arr[j-1]){
                swap(arr[j],arr[j-1]);
            }
        }
    }
}

// O (n)

void optimised_bubble_sort(vector<int>&arr){
    int n = arr.size();
    for(int i = 0; i < n; i++){
        bool swapped = false;
        for(int j = 1; j < n-i; j++){
            if(arr[j] > arr[j-1]){
                swap(arr[j],arr[j-1]);
                swapped = true;
            }
        }

        if(!swapped){
            break;
        }
    }
}

// TC : Best case : n , Worst case : n^2 , Average case: n^2

// Time complexity calculation

// 1 -> n
// 1 -> n-1
// 1 -> n-2


// 1 -> n-n

// n + n-1 + n-2 + n-3 ... n-n

// n + n-1 + n-2 ... 2 1 0

// n+(n+1)/2


int main(){
    vector<int>arr= {5,4,3,2,1};

    bubble_sort(arr);
}