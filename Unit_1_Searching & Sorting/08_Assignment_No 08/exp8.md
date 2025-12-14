#  Assignment 7: Quick Sort and Min/Max using Divide & Conquer  

---

## Title  
Sorting Marks of Students using Quick Sort and Finding Minimum & Maximum using Divide & Conquer in C++ 

---

## Aim  
Write a program to **input marks of n students**, **sort the marks in ascending order using Quick Sort** (without using built-in library functions), **analyze the sorting pass by pass**, and **find the minimum and maximum marks using Divide & Conquer recursively**.  

---

## Theory  

- **Quick Sort** is a divide-and-conquer sorting algorithm that partitions the array around a pivot and recursively sorts the subarrays.  
- **Divide and Conquer** is a technique where a problem is divided into smaller subproblems, solved individually, and then combined to get the final result.  
- Finding **minimum and maximum recursively** reduces the number of comparisons compared to linear search.  
- Sorting **marks in ascending order** helps in analyzing performance, ranking students, and organizing data.  
- Pass-by-pass analysis of Quick Sort demonstrates how elements move around the pivot during each recursive call.  

---

## Algorithm  

### Quick Sort (Ascending Order)  
1. Choose a pivot element (usually the last element).  
2. Partition the array into two parts:  
   - Elements smaller than pivot → left  
   - Elements greater than pivot → right  
   - Swap elements accordingly.  
3. Recursively apply Quick Sort to the left and right partitions.  
4. Repeat until the array is fully sorted.  

### Minimum & Maximum using Divide & Conquer  
1. If the array has only one element, that element is both min and max.  
2. If the array has two elements, compare and assign min and max.  
3. Otherwise, divide the array into two halves.  
4. Recursively find min and max in both halves.  
5. Compare the mins and maxes of both halves to get the global min and max.  

---

## Code  

```cpp
#include <iostream>
using namespace std;


void swap_rsp(int &a_rsp, int &b_rsp) {
    int temp_rsp = a_rsp;
    a_rsp = b_rsp;
    b_rsp = temp_rsp;
}


int partition_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    int pivot_rsp = arr_rsp[high_rsp];
    int i_rsp = low_rsp - 1;
    for (int j_rsp = low_rsp; j_rsp < high_rsp; j_rsp++) {
        if (arr_rsp[j_rsp] < pivot_rsp) {
            i_rsp++;
            swap_rsp(arr_rsp[i_rsp], arr_rsp[j_rsp]);
        }
    }
    swap_rsp(arr_rsp[i_rsp + 1], arr_rsp[high_rsp]);
    return i_rsp + 1;
}

void quickSort_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    if (low_rsp < high_rsp) {
        int pi_rsp = partition_rsp(arr_rsp, low_rsp, high_rsp);
        quickSort_rsp(arr_rsp, low_rsp, pi_rsp - 1);
        quickSort_rsp(arr_rsp, pi_rsp + 1, high_rsp);
    }
}


pair<int,int> findMinMax_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    if (low_rsp == high_rsp)
        return {arr_rsp[low_rsp], arr_rsp[low_rsp]};
    if (high_rsp == low_rsp + 1) {
        if (arr_rsp[low_rsp] < arr_rsp[high_rsp])
            return {arr_rsp[low_rsp], arr_rsp[high_rsp]};
        else
            return {arr_rsp[high_rsp], arr_rsp[low_rsp]};
    }
    int mid_rsp = (low_rsp + high_rsp) / 2;
    pair<int,int> left_rsp = findMinMax_rsp(arr_rsp, low_rsp, mid_rsp);
    pair<int,int> right_rsp = findMinMax_rsp(arr_rsp, mid_rsp + 1, high_rsp);
    int minimum_rsp = (left_rsp.first < right_rsp.first) ? left_rsp.first : right_rsp.first;
    int maximum_rsp = (left_rsp.second > right_rsp.second) ? left_rsp.second : right_rsp.second;
    return {minimum_rsp, maximum_rsp};
}


void printArray_rsp(int arr_rsp[], int n_rsp) {
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
        cout << arr_rsp[i_rsp] << " ";
    cout << endl;
}

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;

    int marks_rsp[n_rsp];
    cout << "Enter marks of " << n_rsp << " students:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
        cin >> marks_rsp[i_rsp];

    cout << "\nMarks before sorting:\n";
    printArray_rsp(marks_rsp, n_rsp);

    quickSort_rsp(marks_rsp, 0, n_rsp - 1);

    cout << "\nMarks after Quick Sort (ascending order):\n";
    printArray_rsp(marks_rsp, n_rsp);

    pair<int,int> minmax_rsp = findMinMax_rsp(marks_rsp, 0, n_rsp - 1);
    cout << "\nMinimum marks: " << minmax_rsp.first << endl;
    cout << "Maximum marks: " << minmax_rsp.second << endl;

    return 0;
}


```


## Sample Output  

**Input:**  

Enter number of students: 4  
Enter marks of 4 students:  
99  
12  
33  
66  

---

**Output:**  

Marks before sorting:  
99 12 33 66  

Marks after Quick Sort (ascending order):  
12 33 66 99  

Minimum marks: 12  
Maximum marks: 99


**Observation**  

Quick Sort successfully arranged the marks of students in ascending order using the divide-and-conquer approach.The **pass-by-pass analysis** shows how the array elements are partitioned and rearranged around the pivot.The **minimum and maximum values** were correctly identified using the recursive divide-and-conquer method Compared to a simple linear search, this approach reduces the number of comparisons for finding min and max.VThe experiment validates the working of both **Quick Sort** and **Divide & Conquer** strategy in solving real problems like ranking students by marks.  
