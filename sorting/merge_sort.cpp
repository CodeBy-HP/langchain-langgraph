#include<bits/stdc++.h>
using namespace std;

void merge(vector<int>&arr, int start, int mid , int end){

    // start -> mid 
    // mid+1 -> end

    int i = start;
    int j = mid + 1;

    vector<int>temp;

    while(i <= mid && j <= end){
        if(arr[i] <= arr[j]){
            temp.push_back(arr[i]);
            i++;
        }else{
            temp.push_back(arr[j]);
            j++;
        }
    }

    while(i <= mid){
        temp.push_back(arr[i]);
        i++;
    }

    while(j <= mid){
        temp.push_back(arr[j]);
        j++;
    }

    int ind = 0;

    for(int i = start; i <= end; i++){
        arr[start] = temp[ind];
    }
}

void split(vector<int>&arr, int start, int end){
    // base condition
    if(start >= end){
        return;
    }

    int mid = (start+end)/2;

    split(arr,start,mid);
    split(arr,mid+1,end);

    if (arr[mid] <= arr[mid + 1]) {
    return;
    }

    merge(arr,start,mid,end);
}

void merge_sort(vector<int>&arr){

    int n = arr.size();

    split(arr,0,n-1);
}


int main(){
    vector<int>arr = {5,4,3,2,1};

    merge_sort(arr);
}

// TC: best -> n log n, average  and worst same 

// TC: for optimised merge sort -> best case O(n)



// 1. The "Already Sorted" Early Exit (Making Best-Case $O(n)$)
// This is the single easiest and most effective optimization you can add.Because split recursively sorts the left half and the right half, by the time you are about to call merge, those two halves are perfectly sorted.
// What if the highest element in the left half is smaller than the lowest element in the right half? 
// That means the entire merged chunk is already in perfect order!The Fix: Before calling merge, just check the boundary.C++// Inside your split function:
// split(arr, start, mid);
// split(arr, mid + 1, end);

// // If the highest of the left half is <= the lowest of the right half, skip merging!
// if (arr[mid] <= arr[mid + 1]) {
//     return;
// }

// merge(arr, start, mid, end);
// With just three lines of code, if you pass an already sorted array into Merge Sort, it skips all the merging work. This brings the best-case time complexity down to $O(n)$.