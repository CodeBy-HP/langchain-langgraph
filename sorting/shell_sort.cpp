// Shell Sort optimizes this by comparing and swapping elements that are far apart (separated by a "gap").
// First, it might sort elements that are 5 spaces apart.
// Then, it sorts elements that are 3 spaces apart.
// Finally, the gap becomes 1, which is just a standard Insertion Sort.
// By moving elements across large distances early on, by the time the algorithm reaches the standard gap of 1, the array is already "nearly sorted." 
// Since standard Insertion Sort runs in $O(n)$ best-case time for nearly sorted arrays, Shell Sort flies through the final pass! 
// This optimization pushes the time complexity down to around $O(n \log^2 n)$ or $O(n^{3/2})$, depending on the gap sequence used.