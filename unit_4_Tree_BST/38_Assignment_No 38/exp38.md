# Assignment 38: Employee Record Search and Sorting Using BST  

---

## Title  
Program to Efficiently Search an Employee Record Using Tree Data Structure and Sort Data by Employee ID in Ascending Order  

---

## Aim  
To design and implement a C++ program that stores employee records in a Binary Search Tree (BST), allowing efficient search by employee ID and displaying all records sorted in ascending order of employee ID.  

---

## Theory  

A Binary Search Tree (BST) is ideal for storing records where each node has a unique key (here, employee ID). BST properties ensure:  
- **Left subtree** contains nodes with smaller keys.  
- **Right subtree** contains nodes with larger keys.  

This enables efficient searching (average O(log n)) and sorted display using inorder traversal. Each employee record can contain details like **employee ID, name, and salary**. Insertion maintains BST properties, and searching traverses the tree based on the ID. Inorder traversal outputs records in **ascending employee ID order**.  

---

## Algorithm  

1. Start the program.  
2. Define a `Node` class with **employee ID, name, salary, left, and right pointers**.  
3. Define a `BST` class with functions:  
   - `insertEmployee` — insert an employee record into BST.  
   - `searchEmployee` — search for an employee by ID.  
   - `inorder` — display all employee records sorted by ID.  
4. Input the number of employees and their **ID, name, and salary**.  
5. Insert each employee into the BST.  
6. Search for a specific employee ID using `searchEmployee_rsp()`.  
7. Display all employee records in ascending order of ID using `inorder_rsp()`.  
8. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int empId_rsp;
    string name_rsp;
    double salary_rsp;
    Node* left_rsp;
    Node* right_rsp;

    Node(int id_rsp, string n_rsp, double s_rsp) {
        empId_rsp = id_rsp;
        name_rsp = n_rsp;
        salary_rsp = s_rsp;
        left_rsp = right_rsp = NULL;
    }
};

class BST {
public:
    Node* root_rsp;

    BST() {
        root_rsp = NULL;
    }

    Node* insertEmployee_rsp(Node* root_rsp, int empId_rsp, string name_rsp, double salary_rsp) {
        if (root_rsp == NULL)
            return new Node(empId_rsp, name_rsp, salary_rsp);

        if (empId_rsp < root_rsp->empId_rsp)
            root_rsp->left_rsp = insertEmployee_rsp(root_rsp->left_rsp, empId_rsp, name_rsp, salary_rsp);
        else if (empId_rsp > root_rsp->empId_rsp)
            root_rsp->right_rsp = insertEmployee_rsp(root_rsp->right_rsp, empId_rsp, name_rsp, salary_rsp);

        return root_rsp;
    }

    Node* searchEmployee_rsp(Node* root_rsp, int empId_rsp) {
        if (root_rsp == NULL || root_rsp->empId_rsp == empId_rsp)
            return root_rsp;

        if (empId_rsp < root_rsp->empId_rsp)
            return searchEmployee_rsp(root_rsp->left_rsp, empId_rsp);
        else
            return searchEmployee_rsp(root_rsp->right_rsp, empId_rsp);
    }

    void inorder_rsp(Node* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorder_rsp(root_rsp->left_rsp);
        cout << "Employee ID: " << root_rsp->empId_rsp 
             << " | Name: " << root_rsp->name_rsp 
             << " | Salary: " << root_rsp->salary_rsp << endl;
        inorder_rsp(root_rsp->right_rsp);
    }
};

int main() {
    BST tree_rsp;
    int n_rsp;
    cout << "Enter number of employees: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        int empId_rsp;
        string name_rsp;
        double salary_rsp;
        cout << "\nEnter Employee ID: ";
        cin >> empId_rsp;
        cin.ignore(); 
        cout << "Enter Employee Name: ";
        getline(cin, name_rsp);
        cout << "Enter Employee Salary: ";
        cin >> salary_rsp;

        tree_rsp.root_rsp = tree_rsp.insertEmployee_rsp(tree_rsp.root_rsp, empId_rsp, name_rsp, salary_rsp);
    }

    int searchId_rsp;
    cout << "\nEnter Employee ID to search: ";
    cin >> searchId_rsp;

    Node* emp_rsp = tree_rsp.searchEmployee_rsp(tree_rsp.root_rsp, searchId_rsp);
    if (emp_rsp != NULL)
        cout << "Employee Found: ID=" << emp_rsp->empId_rsp << ", Name=" << emp_rsp->name_rsp 
             << ", Salary=" << emp_rsp->salary_rsp << endl;
    else
        cout << "Employee with ID " << searchId_rsp << " not found." << endl;

    cout << "\n--- All Employees Sorted by ID ---\n";
    tree_rsp.inorder_rsp(tree_rsp.root_rsp);

    return 0;
}
```
# Sample Output  

Enter number of employees: 3  

Enter Employee ID: 103  
Enter Employee Name: XYZ  
Enter Employee Salary: 45000  

Enter Employee ID: 101  
Enter Employee Name: LMN  
Enter Employee Salary: 25000  

Enter Employee ID: 102  
Enter Employee Name: ABC  
Enter Employee Salary: 35000  

Enter Employee ID to search: 101  
Employee Found: ID=101, Name=LMN, Salary=25000  

--- All Employees Sorted by ID ---  
Employee ID: 101 | Name: LMN | Salary: 25000  
Employee ID: 102 | Name: ABC | Salary: 35000  
Employee ID: 103 | Name: XYZ | Salary: 45000


## Observation

The BST efficiently stores employee records based on employee ID and allows quick searching. Using inorder traversal, all employee records are displayed in ascending order of ID. The program dynamically handles multiple employee entries, correctly finds a specific employee, and maintains sorted order, demonstrating the usefulness of tree structures for record management.