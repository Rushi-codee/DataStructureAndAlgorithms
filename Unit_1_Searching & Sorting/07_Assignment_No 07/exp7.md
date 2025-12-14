# 📘 Assignment 7: Sorting Students using Bubble Sort and Quick Sort  

---

## Title  
**Implementation of Bubble Sort and Quick Sort on a 1D Array of Student Structures in C++**  

---

## Aim  
Write a program to **sort a 1D array of Student structures** (containing `student_name`, `student_roll_no`, `total_marks`) using **Bubble Sort** and **Quick Sort**, with the **key as `student_roll_no`**, and **count the number of swaps** performed by each sorting method.  

---

## Theory  

- **Sorting** is the process of arranging elements in a particular order (ascending or descending).  
- **Bubble Sort** repeatedly compares adjacent elements and swaps them if they are in the wrong order.  
- **Quick Sort** is a divide-and-conquer algorithm that partitions the array around a pivot and recursively sorts the subarrays.  
- Using **structures** allows storing all student details together, making sorting and accessing data easier.  
- Counting swaps helps analyze the **efficiency** of each sorting method.  
- Sorting by `student_roll_no` ensures students are organized based on their roll numbers.  

---

## Algorithm  

### Bubble Sort  
1. Start with the first element of the array.  
2. Compare the current element with the next element.  
3. If the current element’s `roll_no` is greater than the next, swap them and increment the swap counter.  
4. Move to the next element and repeat steps 2–3 until the end of the array.  
5. Repeat the process for all elements until the array is sorted.  

### Quick Sort  
1. Choose a pivot element (usually the last element of the array).  
2. Partition the array into two subarrays:  
   - Elements smaller than pivot to the left  
   - Elements greater than pivot to the right  
   - Swap elements as needed and increment swap counter.  
3. Recursively apply Quick Sort on the left and right subarrays.  
4. Continue until the entire array is sorted.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int roll_no;
    int total_marks;
};

void bubbleSort_rsp(Student arr_rsp[], int n_rsp, int &swapCount_rsp) {
    swapCount_rsp = 0;
    for (int i_rsp = 0; i_rsp < n_rsp - 1; i_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp - i_rsp - 1; j_rsp++) {
            if (arr_rsp[j_rsp].roll_no > arr_rsp[j_rsp + 1].roll_no) {
                swap(arr_rsp[j_rsp], arr_rsp[j_rsp + 1]);
                swapCount_rsp++;
            }
        }
    }
}

int partition_rsp(Student arr_rsp[], int low_rsp, int high_rsp, int &swapCount_rsp) {
    int pivot_rsp = arr_rsp[high_rsp].roll_no;
    int i_rsp = low_rsp - 1;
    for (int j_rsp = low_rsp; j_rsp < high_rsp; j_rsp++) {
        if (arr_rsp[j_rsp].roll_no < pivot_rsp) {
            i_rsp++;
            swap(arr_rsp[i_rsp], arr_rsp[j_rsp]);
            swapCount_rsp++;
        }
    }
    swap(arr_rsp[i_rsp + 1], arr_rsp[high_rsp]);
    swapCount_rsp++;
    return i_rsp + 1;
}

void quickSort_rsp(Student arr_rsp[], int low_rsp, int high_rsp, int &swapCount_rsp) {
    if (low_rsp < high_rsp) {
        int pi_rsp = partition_rsp(arr_rsp, low_rsp, high_rsp, swapCount_rsp);
        quickSort_rsp(arr_rsp, low_rsp, pi_rsp - 1, swapCount_rsp);
        quickSort_rsp(arr_rsp, pi_rsp + 1, high_rsp, swapCount_rsp);
    }
}


void display_rsp(Student arr_rsp[], int n_rsp) {
    cout << "Roll No\tName\tTotal Marks\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << arr_rsp[i_rsp].roll_no << "\t"
             << arr_rsp[i_rsp].name << "\t"
             << arr_rsp[i_rsp].total_marks << "\n";
    }
}

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;
    cin.ignore();

    Student students_rsp[n_rsp], temp_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "\nEnter details of student " << i_rsp + 1 << ":\n";
        cout << "Name: ";
        getline(cin, students_rsp[i_rsp].name);
        cout << "Roll No: ";
        cin >> students_rsp[i_rsp].roll_no;
        cout << "Total Marks: ";
        cin >> students_rsp[i_rsp].total_marks;
        cin.ignore();
        temp_rsp[i_rsp] = students_rsp[i_rsp]; 
    }

    int bubbleSwaps_rsp = 0;
    bubbleSort_rsp(students_rsp, n_rsp, bubbleSwaps_rsp);
    cout << "\nAfter Bubble Sort (by Roll No):\n";
    display_rsp(students_rsp, n_rsp);
    cout << "Number of swaps in Bubble Sort: " << bubbleSwaps_rsp << "\n";

    int quickSwaps_rsp = 0;
    quickSort_rsp(temp_rsp, 0, n_rsp - 1, quickSwaps_rsp);
    cout << "\nAfter Quick Sort (by Roll No):\n";
    display_rsp(temp_rsp, n_rsp);
    cout << "Number of swaps in Quick Sort: " << quickSwaps_rsp << "\n";

    return 0;
}


```

## Sample Output  

**Input:**  

Enter number of students: 3  

Enter details of student 1:  
Name: XYZ  
Roll No: 25  
Total Marks: 95  

Enter details of student 2:  
Name: PQR  
Roll No: 12  
Total Marks: 65  

Enter details of student 3:  
Name: ABC  
Roll No: 78  
Total Marks: 75  

---

**Output:**  

After Bubble Sort (by Roll No):  

| Roll No | Name | Total Marks |
|---------|------|-------------|
| 12      | PQR  | 65          |
| 25      | XYZ  | 95          |
| 78      | ABC  | 75          |

Number of swaps in Bubble Sort: 1  

After Quick Sort (by Roll No):  

| Roll No | Name | Total Marks |
|---------|------|-------------|
| 12      | PQR  | 65          |
| 25      | XYZ  | 95          |
| 78      | ABC  | 75          |

Number of swaps in Quick Sort: 4


**Observation**  

Both **Bubble Sort** and **Quick Sort** successfully arranged the student records in ascending order based on their roll numbers. Bubble Sort performed fewer swaps for this small dataset but has a higher time complexity of **O(n²)**, making it inefficient for larger arrays.Quick Sort performed more swaps here but generally provides better performance with an average time complexity of **O(n log n)**. The use of a **structure** ensured that complete student information (name, roll number, and marks) was moved correctly during sorting.Counting the number of swaps provided a clear understanding of the relative efficiency of both algorithms on the same dataset.  

