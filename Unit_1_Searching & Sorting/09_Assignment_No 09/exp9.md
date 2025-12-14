# Assignment 9: Bubble Sort for Student Ranking  

---

## Title  
Bubble Sort Implementation for Assigning Roll Numbers to Students Based on Previous Year Results

---

## Aim  
Write a program to input marks of students, sort them in **descending order using Bubble Sort**, and assign roll numbers such that the **topper gets Roll No. 1**. Also, analyze the **sorting algorithm pass by pass**.  

---

## Theory  

**Bubble Sort** is a simple comparison-based sorting algorithm where adjacent elements are compared and swapped if they are in the wrong order.  
It repeatedly passes through the list until it becomes sorted.  In each pass, the largest element "bubbles up" to its correct position at the end of the list.  
The algorithm continues until no swaps are needed, which means the array is sorted.  
- **Pass-by-pass analysis** helps visualize how the array gradually moves toward the sorted order.Bubble Sort is considered inefficient for large datasets due to its **O(n²)** time complexity.However, it is stable and preserves the relative order of equal elements.It is easy to implement and useful for small datasets or for teaching the concept of sorting.In this assignment, Bubble Sort is applied in **descending order** so the topper can be assigned Roll No. 1. Roll numbers are then distributed sequentially according to the sorted marks.  


---

## Algorithm  

1. Input the number of students `n`.  
2. Input the marks of `n` students.  
3. Apply **Bubble Sort** to sort the marks in **descending order**.  
4. After sorting, assign roll numbers based on the position in the sorted array.  
5. Print the array **pass by pass** for analysis.  
6. Display the final list with roll numbers assigned.  

---

## Program (C++)  

```cpp
#include <iostream>
using namespace std;

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;

    int marks_rsp[n_rsp];
    cout << "Enter marks of " << n_rsp << " students:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cin >> marks_rsp[i_rsp];
    }

    cout << "\nMarks before sorting:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << marks_rsp[i_rsp] << " ";
    }
    cout << "\n";

 
    for (int pass_rsp = 0; pass_rsp < n_rsp - 1; pass_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp - pass_rsp - 1; j_rsp++) {
            if (marks_rsp[j_rsp] < marks_rsp[j_rsp + 1]) {
                swap(marks_rsp[j_rsp], marks_rsp[j_rsp + 1]);
            }
        }

        cout << "After Pass " << pass_rsp + 1 << ": ";
        for (int k_rsp = 0; k_rsp < n_rsp; k_rsp++) {
            cout << marks_rsp[k_rsp] << " ";
        }
        cout << "\n";
    }

    cout << "\nFinal Roll Number Assignment:\n";
    cout << "Roll No\tMarks\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << i_rsp + 1 << "\t" << marks_rsp[i_rsp] << "\n";
    }
    
    return 0;
}

```


## Sample Output  

**Input:**  

Enter number of students: 4  
Enter marks of 4 students:  
55 66 88 77  

---

**Output:**  

Marks before sorting:  
55 66 88 77  

After Pass 1: 66 88 77 55  
After Pass 2: 88 77 66 55  
After Pass 3: 88 77 66 55  

---

**Final Roll Number Assignment:**  

| Roll No | Marks |
|---------|-------|
| 1       | 88    |
| 2       | 77    |
| 3       | 66    |
| 4       | 55    |


---
**Observation**

Bubble Sort successfully sorted the students’ marks in descending order. Roll numbers were then assigned such that the topper received Roll No. 1. The pass by pass analysis clearly demonstrated the intermediate steps of sorting and validated the working of the Bubble Sort algorithm.