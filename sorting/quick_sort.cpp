#include<bits/stdc++.h>
using namespace std;

// The Simplest Partition Logic (Lomuto Scheme)
int partition(vector<int>& arr, int start, int end) {
    // 1. Pick the very last element as our pivot
    int pivot = arr[end]; 
    
    // 2. The 'i' pointer tracks the boundary of our "smaller elements" section
    int i = start; 

    // 3. Scan the array from start up to (but not including) the pivot
    for(int j = start; j < end; j++) {
        
        // If we find an element smaller than the pivot...
        if(arr[j] < pivot) {
            // ...swap it into the left section
            swap(arr[i], arr[j]);
            // Move our boundary one step forward
            i++; 
        }
    }

    // 4. Finally, swap the pivot into its correct, sorted spot right after the smaller elements
    swap(arr[i], arr[end]);

    // Return the final index where the pivot landed
    return i;
}

void quick_sort(vector<int>& arr, int start, int end) {
    // Base case: If the array has 1 or 0 elements, it's already sorted
    if(start >= end) {
        return;
    }

    // Partition the array and get the pivot's final resting index
    int pivot_index = partition(arr, start, end);

    // Recursively sort the left half (everything before the pivot)
    quick_sort(arr, start, pivot_index - 1);
    
    // Recursively sort the right half (everything after the pivot)
    quick_sort(arr, pivot_index + 1, end);
}

int main() {
    vector<int> arr = {5, 4, 3, 2, 1};
    int n = arr.size();
    
    quick_sort(arr, 0, n - 1);

    // Print out the sorted array to verify it worked!
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    
    return 0;
}


// TC
// 1. Best Case
// nlogn

// ⚡ 2. Average Case (Most practical)
// =nlogn

// ⚡ 3. Worst Case -> n^2

// Happens when pivot is always smallest or largest
// Example:
// Already sorted array


// median of three concept
// take the thrre element start, mid , end -> sort them and take the mid as pivot

// Worst case TC : n^2 of quick sort

// To understand why the **Median of Three** concept exists, we first have to talk about Quick Sort's biggest, fatal flaw: the $O(n^2)$ worst-case trap.

// ### The Problem: The "Already Sorted" Trap
// In the simple Lomuto scheme we just wrote, we blindly picked the very last element as the pivot (`int pivot = arr[end];`). 

// Imagine passing an array that is **already perfectly sorted**: `[1, 2, 3, 4, 5]`.
// 1. The algorithm picks `5` as the pivot. 
// 2. It scans the array and finds that *every* other element is smaller than `5`.
// 3. It recursively calls Quick Sort on the left side (`[1, 2, 3, 4]`) and the right side (empty).
// 4. Next round, it picks `4` as the pivot. Every element is smaller...

// Instead of chopping the array in half (which gives us that beautiful $O(n \log n)$ speed), it is just peeling off one element at a time. The recursion tree becomes a straight line, and the time complexity plummets to a disastrous **$O(n^2)$**. 

// ### The Solution: Median of Three
// To keep Quick Sort fast, we need a pivot that roughly cuts the array in half. The absolute best pivot would be the exact median of the entire array, but finding that takes too much time. 

// The **Median of Three** is a highly efficient compromise:
// 1. Look at the **first** element.
// 2. Look at the **middle** element.
// 3. Look at the **last** element.
// 4. Find which of those three values is the median (the one in the middle conceptually, not physically).
// 5. Swap that median value into the `end` position and use it as your pivot!


// // Helper function to find the median and put it at the end
// void set_median_of_three_pivot(vector<int>& arr, int start, int end) {
//     int mid = start + (end - start) / 2;

//     // Sort the first, middle, and last elements amongst themselves
//     if (arr[start] > arr[mid]) {
//         swap(arr[start], arr[mid]);
//     }
//     if (arr[start] > arr[end]) {
//         swap(arr[start], arr[end]);
//     }
//     if (arr[mid] > arr[end]) {
//         swap(arr[mid], arr[end]);
//     }

//     // Now, arr[mid] is guaranteed to be the median of the three.
//     // Swap it to the 'end' position so our standard Lomuto partition can use it!
//     swap(arr[mid], arr[end]); 
// }
