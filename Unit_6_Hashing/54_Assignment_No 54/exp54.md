# Assignment 54: Store and Retrieve Student Records Using Roll Numbers with Hash Table

---

## Title  
Implementation of Student Record Storage and Retrieval Using Roll Numbers with Hash Table

---

## Aim  
To create a system that stores student records (roll number, name, and marks) in a hash table and retrieves them efficiently using roll numbers.

---

## Theory  
A hash table provides constant-time average complexity for insertion and searching. By using roll numbers as keys, we can store student records in a table and resolve collisions using chaining (linked lists).  
- Each hash table index stores a linked list of students whose roll numbers hash to that index.  
- Searching for a student by roll number involves computing the hash index and traversing the linked list.  
- Chaining ensures multiple students hashing to the same index are stored safely.  

This method is efficient and scalable for large student datasets.

---

## Algorithm  

1. Start the program.  
2. Define a `Student` struct with roll number, name, and marks, and a `Node` struct for chaining.  
3. Input the size of the hash table.  
4. Initialize hash table (array of `Node*`).  
5. For each student:  
   - Input roll number, name, and marks.  
   - Compute hash index and insert into linked list at that index.  
6. Ask the user for a roll number to retrieve.  
7. Compute hash index and traverse linked list to find the student.  
8. If found, display the student’s details; otherwise, display "Not found".  
9. Stop the program.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

struct Student {
    int rollNumber;
    string name;
    float marks;
};

struct Node {
    Student data;
    Node* next;
};


void insertStudent_rsp(Node* hashTable[], int size_rsp, Student student_rsp) {
    int index_rsp = student_rsp.rollNumber % size_rsp;
    Node* newNode_rsp = new Node;
    newNode_rsp->data = student_rsp;
    newNode_rsp->next = hashTable[index_rsp];
    hashTable[index_rsp] = newNode_rsp;
}

Student* searchStudent_rsp(Node* hashTable[], int size_rsp, int roll_rsp) {
    int index_rsp = roll_rsp % size_rsp;
    Node* temp_rsp = hashTable[index_rsp];
    while (temp_rsp != nullptr) {
        if (temp_rsp->data.rollNumber == roll_rsp)
            return &temp_rsp->data;
        temp_rsp = temp_rsp->next;
    }
    return nullptr; 
}

void displayStudent_rsp(Student* student_rsp) {
    cout << "Roll Number: " << student_rsp->rollNumber << endl;
    cout << "Name       : " << student_rsp->name << endl;
    cout << "Marks      : " << student_rsp->marks << endl;
}

int main() {
    int size_rsp, n_rsp;
    cout << "Enter size of hash table: ";
    cin >> size_rsp;

    Node* hashTable[size_rsp];
    for (int i_rsp = 0; i_rsp < size_rsp; i_rsp++)
        hashTable[i_rsp] = nullptr;

    cout << "Enter number of students: ";
    cin >> n_rsp;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        Student student_rsp;
        cout << "\nEnter roll number for student " << i_rsp + 1 << ": ";
        cin >> student_rsp.rollNumber;
        cin.ignore();
        cout << "Enter name for student " << i_rsp + 1 << ": ";
        getline(cin, student_rsp.name);
        cout << "Enter marks for student " << i_rsp + 1 << ": ";
        cin >> student_rsp.marks;

        insertStudent_rsp(hashTable, size_rsp, student_rsp);
    }

    int roll_rsp;
    cout << "\nEnter roll number to search: ";
    cin >> roll_rsp;

    Student* result_rsp = searchStudent_rsp(hashTable, size_rsp, roll_rsp);
    if (result_rsp != nullptr) {
        cout << "\nStudent record found:\n";
        displayStudent_rsp(result_rsp);
    } else {
        cout << "\nStudent with roll number " << roll_rsp << " not found.\n";
    }

    return 0;
}
```
## Sample Output

Enter size of hash table: 7  
Enter number of students: 3  

Enter roll number for student 1: 31  
Enter name for student 1: ABC  
Enter marks for student 1: 85  

Enter roll number for student 2: 20  
Enter name for student 2: XYZ  
Enter marks for student 2: 66  

Enter roll number for student 3: 11  
Enter name for student 3: PQR  
Enter marks for student 3: 77  

Enter roll number to search: 20  

Student Record Found:
Roll Number: 20  
Name       : XYZ  
Marks      : 66

## Observation

Using a hash table with chaining, student records can be inserted and retrieved efficiently. Searching by roll number is fast and handles collisions safely, making it suitable for large datasets.