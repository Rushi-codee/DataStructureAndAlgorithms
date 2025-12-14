# Assignment 58: Employee Database Using Hash Table with Mid-Square Hash Function and Linear Probing

---

## Title  
Simulation of Employee Database Using Hash Table with Mid-Square Hash Function and Linear Probing

---

## Aim  
To simulate an employee database using a hash table and search a particular employee by applying the Mid-Square method as the hash function with linear probing for collision handling.

---

## Theory  

A hash table stores data efficiently for quick access using keys such as employee IDs.  
- The Mid-Square method is used as the hash function: the key is squared, and middle digits of the result are extracted to generate the hash index.  
- This method distributes keys uniformly and reduces clustering.  
- Collisions are handled using linear probing, where the next slot is checked sequentially until an empty one is found.  
- Searching involves computing the same hash index and probing sequentially until the required record is found or the table ends.  
- The `Employee` struct stores details such as employee ID, name, and department.  
- Hash tables offer average O(1) insertion and search, making them efficient for database management.  

---

## Algorithm  

1. Start the program.  
2. Define an `Employee` struct with empID, name, department.  
3. Compute hash index using Mid-Square method.  
4. If collision occurs, apply linear probing to find next empty slot.  
5. Insert and display records.  
6. Search for an employee by ID using same hash computation.  
7. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <cmath>
using namespace std;

struct Employee {
    int empID;
    string name;
    string department;
};

int midSquareHash_rsp(int key_rsp, int size_rsp) {
    long long square_rsp = (long long)key_rsp * key_rsp;
    int mid_rsp = (square_rsp / 100) % 1000; 
    return mid_rsp % size_rsp;
}

void insertEmployee_rsp(Employee hashTable_rsp[], int size_rsp, Employee emp_rsp) {
    int index_rsp = midSquareHash_rsp(emp_rsp.empID, size_rsp);
    int start_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].empID != -1) {
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == start_rsp) {
            cout << "Hash table full! Cannot insert " << emp_rsp.empID << endl;
            return;
        }
    }
    hashTable_rsp[index_rsp] = emp_rsp;
}

Employee* searchEmployee_rsp(Employee hashTable_rsp[], int size_rsp, int id_rsp) {
    int index_rsp = midSquareHash_rsp(id_rsp, size_rsp);
    int start_rsp = index_rsp;

    while (hashTable_rsp[index_rsp].empID != -1) {
        if (hashTable_rsp[index_rsp].empID == id_rsp)
            return &hashTable_rsp[index_rsp];
        index_rsp = (index_rsp + 1) % size_rsp;
        if (index_rsp == start_rsp)
            break;
    }
    return nullptr;
}

void displayTable_rsp(Employee hashTable_rsp[], int size_rsp) {
    cout << "\nIndex\tEmployeeID\tName\t\tDepartment\n";
    cout << "------------------------------------------------\n";
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++) {
        cout << i_rsp << "\t" 
             << hashTable_rsp[i_rsp].empID << "\t\t"
             << (hashTable_rsp[i_rsp].empID == -1 ? "-" : hashTable_rsp[i_rsp].name)
             << "\t\t"
             << (hashTable_rsp[i_rsp].empID == -1 ? "-" : hashTable_rsp[i_rsp].department)
             << endl;
    }
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Employee hashTable_rsp[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable_rsp[i_rsp].empID = -1;

    cout << "Enter number of employees: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        Employee emp_rsp;
        cout << "\nEnter Employee ID: ";
        cin >> emp_rsp.empID;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, emp_rsp.name);
        cout << "Enter Department: ";
        getline(cin, emp_rsp.department);

        insertEmployee_rsp(hashTable_rsp, size_rsp, emp_rsp);
    }

    displayTable_rsp(hashTable_rsp, size_rsp);

    int id_rsp;
    cout << "\nEnter Employee ID to search: ";
    cin >> id_rsp;

    Employee* result_rsp = searchEmployee_rsp(hashTable_rsp, size_rsp, id_rsp);
    if (result_rsp != nullptr) {
        cout << "\nEmployee record found:\n";
        cout << "Employee ID : " << result_rsp->empID << endl;
        cout << "Name        : " << result_rsp->name << endl;
        cout << "Department  : " << result_rsp->department << endl;
    } else {
        cout << "\nEmployee with ID " << id_rsp << " not found.\n";
    }

    return 0;
}
```

## Sample Output

Enter size of hash table: 7  
Enter number of employees: 3  

Enter Employee ID: 101  
Enter Name: ABC  
Enter Department: HR  

Enter Employee ID: 201  
Enter Name: XYZ  
Enter Department: IT  

Enter Employee ID: 301  
Enter Name: PQR  
Enter Department: IT  

Hash Table:
| Index | EmployeeID | Name | Department |
|-------|-------------|------|-------------|
| 0 | -1 | - | - |
| 1 | -1 | - | - |
| 2 | -1 | - | - |
| 3 | 301 | PQR | IT |
| 4 | 101 | ABC | HR |
| 5 | 201 | XYZ | IT |
| 6 | -1 | - | - |

Enter Employee ID to search: 201  

Employee Record Found:
Employee ID : 201  
Name        : XYZ  
Department  : IT
