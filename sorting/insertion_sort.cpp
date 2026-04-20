#include<bits/stdc++.h>
using namespace std;

void insertion_sort(vector<int>&arr){

    int n = arr.size();

    for(int i = 1; i < n; i++){

        int ind = i;
        for(int j = i; j > 0; j--){
            if(arr[j] < arr[j-1]){
                swap(arr[j],arr[j-1]);
            } else{
                break;
            } 
        }
    }
}

// Time complexity calculation
//  1
//  2
//  3

// n

// n * (n+1) / 2 - -> n^2/2 + n/2 -> n^2/2 -> n^2

// TC: Worst case : n^2 , Best case: n , Average Case: n^2

// Optimisation 

// Binary Insertion Sort
// the fact that left array is sorted , so we can use binary search to fine the right spot for our element

// Time Complexity will be: n * log(n)

// but there is a catch even we know the right postion of the element we still have to shift the element to the right , because array is stored on contigous memory

// thus causing the worst case to -> $ O(n \log n) + O(n^2)


// Other optimization of insertion sort -> shell sorting

int main(){

}