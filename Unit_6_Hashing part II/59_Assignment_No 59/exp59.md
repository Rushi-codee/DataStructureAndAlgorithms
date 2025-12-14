# Assignment 59: Simulation of Student Database using Hash Table

---

## Title 
Simulation of Student Database using Hash Table

---

## Aim 
To write a C++ program that simulates a student database management system using hashing techniques to perform efficient insertion, search, and deletion operations on student records.

---

## Theory  
A hash table is a data structure that allows fast insertion, deletion, and search operations.  
It uses a hash function to map keys (in this case, student roll numbers) to specific indices in an array.  

If two keys hash to the same index (known as a collision), techniques like linear probing or chaining are used to resolve it.  
In a student database, each record can contain a roll number, name, and marks, which are stored in the hash table for quick access.  

Hash tables are widely used in databases, compilers, and caching due to their average-case constant-time complexity for insert, delete, and search operations.

---

## Algorithm  

1. Start 
2. Initialize the hash table with empty slots.  
3. Insertion:  
   - Accept roll number, name, and marks.  
   - Compute hash index using `index = rollNo % size`.  
   - If the index is empty, insert the record.  
   - Otherwise, resolve collision using linear probing.  
4. Search:  
   - Accept roll number to search.  
   - Compute index using the same hash function.  
   - Check if record exists; if not, probe further.  
5. Deletion:  
   - Accept roll number to delete.  
   - Locate the record using hash function and mark it deleted.  
6. Display all records.  
7. Stop

---

## Code
```cpp
#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    float marks;
};

class HashTable {
    static const int tableSize = 10;
    list<Student> table[tableSize];

    int hashFunction_rsp(int key_rsp) {
        return key_rsp % tableSize;
    }

public:
    void insertStudent_rsp(int rollNo_rsp, string name_rsp, float marks_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        Student newStudent_rsp = {rollNo_rsp, name_rsp, marks_rsp};
        table[index_rsp].push_back(newStudent_rsp);
        cout << "Student inserted successfully!\n";
    }

    void searchStudent_rsp(int rollNo_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        for (auto &student_rsp : table[index_rsp]) {
            if (student_rsp.rollNo == rollNo_rsp) {
                cout << "Student Found:\n";
                cout << "Roll No: " << student_rsp.rollNo << "\n";
                cout << "Name: " << student_rsp.name << "\n";
                cout << "Marks: " << student_rsp.marks << "\n";
                return;
            }
        }
        cout << "Student not found.\n";
    }

    void deleteStudent_rsp(int rollNo_rsp) {
        int index_rsp = hashFunction_rsp(rollNo_rsp);
        for (auto it_rsp = table[index_rsp].begin(); it_rsp != table[index_rsp].end(); ++it_rsp) {
            if (it_rsp->rollNo == rollNo_rsp) {
                table[index_rsp].erase(it_rsp);
                cout << "Student deleted successfully!\n";
                return;
            }
        }
        cout << "Student not found.\n";
    }

    void displayTable_rsp() {
        for (int i_rsp = 0; i_rsp < tableSize; ++i_rsp) {
            cout << "Index " << i_rsp << ": ";
            for (auto &student_rsp : table[i_rsp]) {
                cout << " -> [Roll: " << student_rsp.rollNo 
                     << ", Name: " << student_rsp.name 
                     << ", Marks: " << student_rsp.marks << "]";
            }
            cout << "\n";
        }
    }
};

int main() {
    HashTable ht_rsp;
    int choice_rsp, rollNo_rsp;
    string name_rsp;
    float marks_rsp;

    while (true) {
        cout << "\n=== Student Database Menu ===\n";
        cout << "1. Insert Student\n2. Search Student\n3. Delete Student\n4. Display Table\n5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo_rsp;
                cout << "Enter Name: ";
                cin >> name_rsp;
                cout << "Enter Marks: ";
                cin >> marks_rsp;
                ht_rsp.insertStudent_rsp(rollNo_rsp, name_rsp, marks_rsp);
                break;
            case 2:
                cout << "Enter Roll No to Search: ";
                cin >> rollNo_rsp;
                ht_rsp.searchStudent_rsp(rollNo_rsp);
                break;
            case 3:
                cout << "Enter Roll No to Delete: ";
                cin >> rollNo_rsp;
                ht_rsp.deleteStudent_rsp(rollNo_rsp);
                break;
            case 4:
                ht_rsp.displayTable_rsp();
                break;
            case 5:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
}
```
## Sample Output 

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 1
Enter Roll No: 31
Enter Name: ABC
Enter Marks: 95
Student inserted successfully!

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 1
Enter Roll No: 20
Enter Name: XYZ
Enter Marks: 78
Student inserted successfully!

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 1
Enter Roll No: 33
Enter Name: PQR
Enter Marks: 88
Student inserted successfully!

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 4
Index 0:  -> [Roll: 20, Name: XYZ, Marks: 78]
Index 1:  -> [Roll: 31, Name: ABC, Marks: 95]
Index 2:
Index 3:  -> [Roll: 33, Name: PQR, Marks: 88]
Index 4:
Index 5:
Index 6:
Index 7:
Index 8:
Index 9:

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 2
Enter Roll No to Search: 20
Student Found:
Roll No: 20
Name: XYZ
Marks: 78

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 3
Enter Roll No to Delete: 31
Student deleted successfully!

=== Student Database Menu ===
1. Insert Student
2. Search Student
3. Delete Student
4. Display Table
5. Exit
Enter your choice: 5
Exiting...


## Observation

The program successfully simulates a student database using hashing.
It allows efficient insertion, search, and deletion operations by mapping roll numbers to specific hash table indices, minimizing search time and collisions through chaining.