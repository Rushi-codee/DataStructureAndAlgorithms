# Assignment 10: Merge Sort and Selection Sort on Employee Records  

---

## Title  
Sorting Employees Based on Average of Height and Weight using Merge Sort and Selection Sort  

---

## Aim  
Write a program to arrange the list of employees as per the average of their height and weight by using **Merge Sort** and **Selection Sort**. Analyze their time complexities and conclude which algorithm takes less time.  

---

## Theory  

**Merge Sort** is a divide-and-conquer algorithm that splits the array into halves, recursively sorts them, and merges the sorted halves back together. It is efficient for large datasets and guarantees a time complexity of **O(n log n)**.It is a stable algorithm and maintains the relative order of equal elements.  

**Selection Sort** repeatedly selects the minimum (or maximum) element from the unsorted part and places it in its correct position. It is simple to implement but inefficient for large datasets due to its **O(n²)** time complexity. It is not a stable sort and may change the relative order of equal elements.  

When comparing both algorithms, **Merge Sort** is significantly faster on large datasets, while **Selection Sort** is only suitable for small arrays or when simplicity matters more than performance.  

---

## Algorithm  

1. Input the number of employees `n`.  
2. For each employee, input height and weight.  
3. Compute the **average = (height + weight) / 2**.  
4. Store employee records (height, weight, average) in an array.  
5. Apply **Selection Sort** to arrange employees by average.  
6. Apply **Merge Sort** to arrange employees by average.  
7. Print sorted results for both methods.  
8. Analyze the **time complexity** of both sorting algorithms.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

struct Employee {
    float height;
    float weight;
    float average;
};


void selectionSort_rsp(Employee arr_rsp[], int n_rsp) {
    for (int i_rsp = 0; i_rsp < n_rsp - 1; i_rsp++) {
        int minIdx_rsp = i_rsp;
        for (int j_rsp = i_rsp + 1; j_rsp < n_rsp; j_rsp++) {
            if (arr_rsp[j_rsp].average < arr_rsp[minIdx_rsp].average) {
                minIdx_rsp = j_rsp;
            }
        }
        swap(arr_rsp[i_rsp], arr_rsp[minIdx_rsp]);
    }
}


void merge_rsp(Employee arr_rsp[], int l_rsp, int m_rsp, int r_rsp) {
    int n1_rsp = m_rsp - l_rsp + 1;
    int n2_rsp = r_rsp - m_rsp;
    Employee L_rsp[n1_rsp], R_rsp[n2_rsp];

    for (int i_rsp = 0; i_rsp < n1_rsp; i_rsp++) L_rsp[i_rsp] = arr_rsp[l_rsp + i_rsp];
    for (int j_rsp = 0; j_rsp < n2_rsp; j_rsp++) R_rsp[j_rsp] = arr_rsp[m_rsp + 1 + j_rsp];

    int i_rsp = 0, j_rsp = 0, k_rsp = l_rsp;
    while (i_rsp < n1_rsp && j_rsp < n2_rsp) {
        if (L_rsp[i_rsp].average <= R_rsp[j_rsp].average) {
            arr_rsp[k_rsp++] = L_rsp[i_rsp++];
        } else {
            arr_rsp[k_rsp++] = R_rsp[j_rsp++];
        }
    }
    while (i_rsp < n1_rsp) arr_rsp[k_rsp++] = L_rsp[i_rsp++];
    while (j_rsp < n2_rsp) arr_rsp[k_rsp++] = R_rsp[j_rsp++];
}


void mergeSort_rsp(Employee arr_rsp[], int l_rsp, int r_rsp) {
    if (l_rsp < r_rsp) {
        int m_rsp = (l_rsp + r_rsp) / 2;
        mergeSort_rsp(arr_rsp, l_rsp, m_rsp);
        mergeSort_rsp(arr_rsp, m_rsp + 1, r_rsp);
        merge_rsp(arr_rsp, l_rsp, m_rsp, r_rsp);
    }
}

int main() {
    int n_rsp;
    cout << "Enter number of employees: ";
    cin >> n_rsp;

    Employee emp_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "Enter height and weight of employee " << i_rsp + 1 << ": ";
        cin >> emp_rsp[i_rsp].height >> emp_rsp[i_rsp].weight;
        emp_rsp[i_rsp].average = (emp_rsp[i_rsp].height + emp_rsp[i_rsp].weight) / 2.0f;
    }


    Employee empSel_rsp[n_rsp], empMer_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        empSel_rsp[i_rsp] = emp_rsp[i_rsp];
        empMer_rsp[i_rsp] = emp_rsp[i_rsp];
    }


    selectionSort_rsp(empSel_rsp, n_rsp);
    cout << "\nEmployees sorted by Selection Sort (Average):\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << empSel_rsp[i_rsp].height << " " << empSel_rsp[i_rsp].weight
             << " Avg=" << empSel_rsp[i_rsp].average << "\n";
    }

    mergeSort_rsp(empMer_rsp, 0, n_rsp - 1);
    cout << "\nEmployees sorted by Merge Sort (Average):\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << empMer_rsp[i_rsp].height << " " << empMer_rsp[i_rsp].weight
             << " Avg=" << empMer_rsp[i_rsp].average << "\n";
    }

    return 0;
}


```

## Sample Output  

**Input:**  

Enter number of employees: 4  
Enter height and weight of employee 1: 155 65  
Enter height and weight of employee 2: 165 70  
Enter height and weight of employee 3: 140 55  
Enter height and weight of employee 4: 150 62  

---

**Output (Selection Sort):**  

Employees sorted by Selection Sort (Average):  
140   55   Avg = 97.5  
150   62   Avg = 106  
155   65   Avg = 110  
165   70   Avg = 117.5  

---

**Output (Merge Sort):**  

Employees sorted by Merge Sort (Average):  
140   55   Avg = 97.5  
150   62   Avg = 106  
155   65   Avg = 110  
165   70   Avg = 117.5  

---

**Observation**  

Both **Selection Sort** and **Merge Sort** produced the same correctly sorted order based on the average of height and weight.
 Selection Sort is **O(n²)**, making it inefficient for larger datasets.
 Merge Sort is **O(n log n)**, which is faster and more efficient for large inputs.  
Hence, **Merge Sort will take less time to sort the list** compared to Selection Sort.  
