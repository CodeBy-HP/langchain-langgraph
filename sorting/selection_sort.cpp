#include <bits/stdc++.h>
using namespace std;

void selection_sort(vector<int>&arr){
    int n = arr.size();

    for(int i = 0; i < n; i++){
        int mini = arr[i];
        int ind = i;
        for(int j = i+1; j < n; j++){
            if(arr[j]<mini){
                mini = arr[j];
                ind = j;
            }
        }
        swap(arr[i],arr[ind]);
    }
}

// 0 -> 1->n
// 1 -> 2->n

// n-1 + n-2 + n-3 + n-4 ... + n-n

//  n*n -1-2-3-4

// n*n -(1+2+3+4+5+ .. n)
// n*n - (n*(n+1)/ 2)

void selection_sort_optimised(vector<int>&arr){
    int n = arr.size();

    int l = n;
    for(int i = 0; i < n; i++){
        int mini = arr[i];
        int min_i = i;
        int max = arr[i];
        int max_i = i;
        for(int j = i+1; j < l; j++){
            if(arr[j]<mini){
                mini = arr[j];
                min_i = j;
            }
        }
        swap(arr[i],arr[min_i]);
        swap(arr[l-1],arr[max_i]);

        l--;
    }
}



int main()
{
    vector<int> arr = {5, 4, 3, 2, 1};

    selection_sort(arr);
}



// TC: Best -> n^2 , Average -> n^2 , Worst -> n^2

